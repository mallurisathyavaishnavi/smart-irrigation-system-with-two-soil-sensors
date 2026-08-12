# Smart Irrigation System with Two Soil Sensors

Arduino-based smart irrigation system using two soil moisture sensors and rain detection for automatic pump control.

## Overview

This project automates irrigation based on soil moisture and rainfall conditions.

Two soil moisture sensors are placed at the starting and ending points of the irrigation area. The system monitors the moisture level and automatically controls the water pump.

## How It Works

1. The starting soil moisture sensor measures the moisture level.
2. If the soil is dry and there is no rain, the water pump is turned ON.
3. The second soil moisture sensor monitors the moisture at the endpoint.
4. When the endpoint reaches the required moisture level, the pump is turned OFF.
5. If rain is detected, the pump is switched OFF.
6. The LCD displays the moisture percentage and rain status.
7. A buzzer provides an indication when the pump state changes.

## Components Used

- Arduino
- 2 × Soil Moisture Sensors
- Rain Sensor
- Relay Module
- Water Pump
- 20×4 I2C LCD
- Buzzer

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| Start Soil Moisture Sensor | A0 |
| End Soil Moisture Sensor | A1 |
| Rain Sensor | D7 |
| Relay Module | D6 |
| Buzzer | D9 |
| I2C LCD | 0x27 |

## Technologies

- Arduino
- Embedded C/C++
- Soil Moisture Sensing
- Rain Detection
- Automatic Pump Control
- I2C LCD

## Source Code

[View the Arduino source code](code/smart_irrigation.ino)
