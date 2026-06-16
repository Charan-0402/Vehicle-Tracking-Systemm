#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>

// ========= LCD =========
LiquidCrystal_I2C lcd(0x27, 16, 2);   // use 0x3F if 0x27 doesn't work

// ========= GPS (NEO-6M) =========
// GPS TX -> D9  (RX of Arduino SoftwareSerial)
// GPS RX -> D10 (TX of Arduino SoftwareSerial, optional)
SoftwareSerial gpsSerial(9, 10);
TinyGPSPlus gps;

// ========= SIM800L =========
// SIM TX -> D8  (RX of Arduino)
// SIM RX -> D7  (TX of Arduino via level shifter)
SoftwareSerial sim800(7, 8);

// CHANGE THIS TO YOUR PHONE NUMBER:
const char PHONE_NUMBER[] = "+916305032186";  // <-- your own mobile number

unsigned long lastSmsCheck = 0;
const unsigned long SMS_CHECK_INTERVAL = 5000; // check every 5 seconds

void setup() {
  Serial.begin(9600);

  gpsSerial.begin(9600);     // GPS baud (confirmed working)
  sim800.begin(9600);        // SIM800L baud

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Vehicle Tracker");
  lcd.setCursor(0, 1);
  lcd.print("Init modules...");
  delay(2000);

  lcd.clear();
  lcd.print("Waiting GPS...");

  // Basic SIM800 init
  sim800.listen();
  sim800.println("AT");
  delay(1000);
  sim800.println("AT+CMGF=1");        // SMS text mode
  delay(1000);
  // We'll poll SMS manually, so no CNMI setup needed
  gpsSerial.listen();                 // back to GPS

  Serial.println("System started. Send 'LOC' SMS to module.");
}

void loop() {
  // ---- 1. Read GPS continuously ----
  gpsSerial.listen();
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  // Update LCD every 1 second
  static unsigned long lastLcd = 0;
  if (millis() - lastLcd >= 1000) {
    lastLcd = millis();
    bool valid = gps.location.isValid();
    double lat = gps.location.lat();
    double lng = gps.location.lng();

    lcd.clear();
    if (!valid) {
      lcd.setCursor(0, 0);
      lcd.print("No GPS fix yet");
      lcd.setCursor(0, 1);
      lcd.print("Go outside...");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Lat:");
      lcd.print(lat, 4);
      lcd.setCursor(0, 1);
      lcd.print("Lon:");
      lcd.print(lng, 4);
    }

    Serial.print("Lat: "); Serial.print(lat, 6);
    Serial.print(" Lon: "); Serial.print(lng, 6);
    Serial.print(" Valid: ");
    Serial.println(valid ? "YES" : "NO");
  }

  // ---- 2. Every few seconds, check for SMS commands ----
  if (millis() - lastSmsCheck >= SMS_CHECK_INTERVAL) {
    lastSmsCheck = millis();
    checkForSmsCommand();
  }
}

// ======================= FUNCTIONS =======================

// Poll SIM800L for unread SMS, look for "LOC" command
void checkForSmsCommand() {
  sim800.listen();

  // Ensure text mode
  sim800.println("AT+CMGF=1");
  delay(500);

  // List unread messages
  sim800.println("AT+CMGL=\"REC UNREAD\"");
  delay(2000);

  String resp = "";
  while (sim800.available()) {
    char c = sim800.read();
    resp += c;
  }

  if (resp.length() > 0) {
    Serial.println("SMS response:");
    Serial.println(resp);

    String upper = resp;
    upper.toUpperCase();

    // If any unread SMS contains LOC / LOCATION / SENDLOCATION
    if (upper.indexOf("LOC") >= 0 || upper.indexOf("SENDLOCATION") >= 0 ||
        upper.indexOf("LOCATION") >= 0) {

      if (gps.location.isValid()) {
        double lat = gps.location.lat();
        double lng = gps.location.lng();
        sendLocationSMS(lat, lng);     // reply to your phone
      } else {
        sendNoFixSMS();
      }
    }

    // Delete all SMS from SIM to avoid memory full
    sim800.println("AT+CMGDA=\"DEL ALL\"");
    delay(1000);
  }

  gpsSerial.listen();   // go back to listening GPS
}

// Send SMS with current location & Google Maps link
void sendLocationSMS(double lat, double lng) {
  sim800.listen();

  String link = "https://www.google.com/maps/?q=";
  link += String(lat, 6);
  link += ",";
  link += String(lng, 6);

  Serial.println("Sending location SMS...");

  sim800.println("AT+CMGF=1");
  delay(500);

  sim800.print("AT+CMGS=\"");
  sim800.print(PHONE_NUMBER);
  sim800.println("\"");
  delay(1000);  // wait for '>'

  sim800.print("Vehicle Location:\n");
  sim800.print("Lat: ");
  sim800.println(lat, 6);
  sim800.print("Lon: ");
  sim800.println(lng, 6);
  sim800.print("Map: ");
  sim800.println(link);

  sim800.write(26);     // CTRL+Z
  delay(5000);

  Serial.println("Location SMS sent.");
  gpsSerial.listen();
}

// Send SMS saying GPS has no fix yet
void sendNoFixSMS() {
  sim800.listen();

  Serial.println("Sending 'No GPS fix' SMS...");

  sim800.println("AT+CMGF=1");
  delay(500);

  sim800.print("AT+CMGS=\"");
  sim800.print(PHONE_NUMBER);
  sim800.println("\"");
  delay(1000);

  sim800.println("Vehicle tracker: No GPS fix yet. Try again in open area.");

  sim800.write(26);
  delay(5000);

  gpsSerial.listen();
}
