# IoT Smart Greenhouse System (ESP32 + Blynk + ThingSpeak) #

## Project Overview

This project presents an **IoT-based Smart Greenhouse Monitoring and Control System** developed using an **ESP32 microcontroller**. The system monitors **temperature, humidity, and soil moisture** in real time and enables **remote monitoring and control** through the **Blynk IoT platform**. Environmental data is also logged to **ThingSpeak** for cloud-based visualization and analysis.

To support intelligent decision-making on a resource-constrained device, a **trained Decision Tree Machine Learning model** is converted into **if–else rule-based logic** and executed directly on the ESP32 as an **edge AI solution**.

---

## Key Features

* **Real-time temperature and humidity monitoring**
* **Analog and digital soil moisture sensing**
* **Edge-based machine learning inference**
* **Remote monitoring via Blynk mobile application**
* **Cloud data logging using ThingSpeak**
* **Automatic fan control based on temperature threshold**
* **Manual control of fan and lighting**
* **Low-latency and resource-efficient design**

---

## Hardware Components

* **ESP32 Development Board**
* **DHT11 Temperature and Humidity Sensor**
* **Capacitive Soil Moisture Sensor (Analog)**
* **Digital Soil Moisture Sensor**
* **DC Fan**
* **Light / Relay Module**
* **WiFi Network**

---

## Software and Libraries

* **Arduino IDE**
* **Blynk IoT Platform**
* **ThingSpeak Cloud Platform**

### Required Libraries

* `WiFi.h`
* `HTTPClient.h`
* `BlynkSimpleEsp32.h`
* `DHT.h`

---

## Pin Configuration

| Component               | ESP32 Pin |
| ----------------------- | --------- |
| DHT11 Sensor            | GPIO 4    |
| Soil Moisture (Analog)  | GPIO 34   |
| Soil Moisture (Digital) | GPIO 5    |
| Fan                     | GPIO 26   |
| Light                   | GPIO 27   |

---

## Sensor Parameters

* **Temperature (°C)**
* **Humidity (%)**
* **Soil Moisture Percentage**
* **Digital Soil Moisture State**

---

## Machine Learning Model (Edge AI)

### Model Type

**Decision Tree Classifier**

### Input Features

* **Soil Moisture Percentage**
* **Temperature**
* **Humidity**

### Output Classes

* **Critical: Dry and Heat Stress**
* **Warning: Needs Water**
* **Warning: Overwatered**
* **Risk: Root Rot (Cold and Wet)**
* **Risk: Fungal Growth Likely**
* **Optimal Soil Condition**

***Note:***
Due to ESP32 memory and processing limitations, the trained model is **exported as nested if–else conditions**, enabling efficient real-time inference directly on the microcontroller without external computation.

---

## Blynk Virtual Pin Mapping

| Virtual Pin | Function                  |
| ----------- | ------------------------- |
| V0          | Temperature Display       |
| V1          | Humidity Display          |
| V2          | Soil Moisture Percentage  |
| V3          | Fan Control               |
| V4          | Light Control             |
| V5          | Soil Digital Status       |
| V7          | ML Soil Health Prediction |

---

## ThingSpeak Field Mapping

| Field   | Data Logged        |
| ------- | ------------------ |
| Field 1 | Temperature        |
| Field 2 | Humidity           |
| Field 3 | Soil Moisture      |
| Field 4 | Soil Digital State |

***Note:***
ThingSpeak supports numerical data only; therefore, textual ML predictions are not directly uploaded.

---

## System Workflow

1. Sensor data is read periodically by the ESP32
2. The edge ML model evaluates soil health conditions
3. Automatic fan control is triggered based on temperature threshold
4. Sensor data and predictions are sent to the Blynk dashboard
5. Environmental data is uploaded to ThingSpeak at fixed intervals
6. Users can manually override fan and lighting using the Blynk app

---

## Setup Instructions

1. Install all required libraries in Arduino IDE
2. Configure WiFi credentials in the source code
3. Set Blynk Template ID and Authentication Token
4. Create a ThingSpeak channel with required fields
5. Upload the code to the ESP32
6. Monitor and control the greenhouse via Blynk

---

## Future Enhancements

* **Automated irrigation control**
* **Fertilizer recommendation system**
* **Advanced machine learning models**
* **Alert system using email or SMS**
* **Solar-powered system integration**

---


