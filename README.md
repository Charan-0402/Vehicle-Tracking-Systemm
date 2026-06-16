# Vehicle Tracking System using GPS/GSM Module and Arduino Uno

## Overview

This project is a real-time vehicle tracking system developed using Arduino Uno, NEO-6M GPS and SIM800L GSM Module. The system acquires the vehicle's current location and sends the coordinates as a Google Maps link through SMS to a predefined mobile number, allowing location tracking without internet connectivity.

## Features

* Real-time vehicle location tracking
* GPS coordinate acquisition using NEO-6M GPS Module
* SMS-based location sharing using SIM800L GSM Module
* Google Maps link generation for easy navigation
* 16×2 LCD display for live coordinate monitoring
* Works without internet connectivity
* GPS accuracy of approximately 3–5 meters

## Components Used

* Arduino Uno
* NEO-6M GPS Module
* SIM800L GSM Module
* 16×2 LCD Display
* Jumper Wires
* Power Supply/Battery

## Working Principle

1. The GPS module receives satellite signals and determines the vehicle's latitude and longitude.
2. Arduino Uno processes the GPS data.
3. The coordinates are displayed on the 16×2 LCD.
4. A Google Maps link is generated from the coordinates.
5. The GSM module sends the location link via SMS to a predefined mobile number.
6. The user can open the link to view the vehicle's live location on Google Maps.

## Example SMS Output

Vehicle Location:

https://maps.google.com/?q=17.3850,78.4867

## Software Used

* Arduino IDE
* Embedded C/C++

## Applications

* Vehicle Tracking
* Fleet Management
* Anti-Theft Systems
* Logistics and Delivery Monitoring
* School Bus Tracking

## Results

* GPS Accuracy: 3–5 meters
* SMS Delivery Time: 3–10 seconds
* Reliable location tracking without internet access

## Future Enhancements

* Mobile App Integration
* Cloud-Based Tracking
* Geofencing Alerts
* Real-Time Web Dashboard
* Emergency SOS Feature

## Circuit Diagram

![Circuit Diagram](images/Circuit_Diagram.png)

## Final Prototype

![Prototype](images/Prototype.jpg)
