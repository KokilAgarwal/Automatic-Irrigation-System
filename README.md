# Automatic Irrigation System using ESP32 and IoT

## Overview
This project presents an Automatic Irrigation System designed to monitor soil moisture levels and control a water pump accordingly. The system uses the ESP32 microcontroller for processing and integrates IoT platforms for real-time monitoring and remote control.
The solution aims to optimize water usage, reduce manual intervention, and provide an efficient irrigation mechanism suitable for agriculture and home gardening.

## Features
* Real-time soil moisture monitoring
* Automatic pump control based on threshold values
* Remote monitoring and control via IoT platforms
* Manual override functionality
* Efficient power regulation using a buck converter
* Real-time data transmission over WiFi

## Technologies Used
1. ESP32 Microcontroller – Handles data processing and WiFi communication
2. WiFi Communication – Enables connectivity between device and cloud
3. Blynk IoT Platform – Provides mobile-based monitoring and control
4. ThingSpeak – Used for cloud data logging and visualization
5. Flutter – Can be used to develop a custom mobile application interface
6. Soil Moisture Sensor – Measures water content in soil
7. Relay Module – Controls high-power devices like the pump
8. Water Pump – Performs irrigation
9. Buck Converter – Steps down voltage for safe operation
10. Arduino IDE / Embedded C++ – Used for programming and deployment

## Working Principle
The soil moisture sensor continuously measures the moisture level of the soil and sends analog data to the ESP32. The microcontroller processes this data and converts it into a percentage value.
Based on predefined threshold values:
* If moisture falls below 40%, the pump is turned ON
* If moisture rises above 75%, the pump is turned OFF
The system also transmits data to IoT platforms, allowing users to monitor values and control the pump remotely.


## IoT Platform Integration

### Blynk IoT
* Used for real-time monitoring and control
* Datastreams:
  * V0: Soil moisture percentage
  * V1: Raw sensor value
  * V2: Pump control
* Dashboard includes gauge, value display, and switch widgets
* Auth token ensures secure communication between device and cloud

### ThingSpeak
* Used for data logging and analysis
* Stores historical moisture data
* Provides graphical visualization for trends and monitoring

### Flutter 
* Can be used to develop a custom mobile application
* Provides enhanced UI/UX beyond default IoT dashboards
* Allows integration of analytics and additional controls

## Hardware Connections
| Component            | ESP32 Pin |
| -------------------- | --------- |
| Soil Moisture Sensor | GPIO 34   |
| Relay Module         | GPIO 26   |
| Power Supply         | 5V / 3.3V |

## Setup Instructions
1. Install Arduino IDE and required libraries (WiFi, Blynk)
2. Configure WiFi credentials and Blynk Auth Token in the code
3. Upload the program to ESP32
4. Set up Blynk dashboard with required datastreams
5. Ensure the WiFi network is 2.4 GHz
6. Power the system and monitor via app

## Output
* Displays soil moisture percentage in real time
* Automatically controls irrigation system
* Enables remote monitoring and control
* Stores data for analysis (ThingSpeak integration)

## Future Scope
* Integration with weather forecasting systems
* Solar-powered implementation
* Automated notifications and alerts
* AI-based irrigation optimization


## Author
Kokil Agarwal
