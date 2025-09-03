### Project Title
# **DETECTION OF LPG LEAKAGE AND MONITORING THE LEVEL OF THE CYLINDER USING ESP32**

This project develops a smart, IoT-based system to enhance the safety and convenience of using Liquefied Petroleum Gas (LPG) in households and industries. The system not only detects gas leaks but also continuously monitors the gas level in a cylinder, providing real-time alerts and enabling automated actions.

---

### Key Features 🚨
* **Leakage Detection**: Uses an MQ-2 gas sensor to detect LPG leaks.
* **Gas Level Monitoring**: A 5kg load cell and an HX711 amplifier module continuously measure the gas level.
* **Automated Safety**: A 9g servo motor automatically shuts off the gas supply in case of a major leak.
* **Real-time Alerts**: A buzzer provides audible warnings, and real-time data is transmitted to the Blynk mobile application.
* **Remote Monitoring & Booking**: Users can monitor gas levels and manually book a new cylinder via the Blynk app. The system also automatically updates consumer and booking details to a ThingSpeak cloud channel when levels are low.

---

### Components Used
* **Microcontroller**: ESP32
* **Sensors**: MQ-2 Gas Sensor, 5kg Load Cell, HX711 Amplifier Module
* **Actuators**: 9g Servo Motor, Buzzer
* **Prototyping**: Breadboard, Jumper Wires
* **Software/Platforms**: Arduino IDE, Blynk, ThingSpeak

---

### How the System Works 🔄

The **ESP32** microcontroller acts as the brain of the system, processing data from the sensors and controlling the actuators.

1.  The **MQ-2 sensor** detects LPG in the air, sending an analog signal to the ESP32.
2.  The **load cell** measures the cylinder's weight, which is amplified by the **HX711** and sent to the ESP32 to calculate the gas level.
3.  The ESP32 processes these readings and performs the following actions:
    * If an LPG leak is detected, it triggers the **buzzer** and uses the **servo motor** to turn off the gas regulator.
    * It sends real-time gas level and leakage status data to the **Blynk app** for remote monitoring.
    * When the gas level drops below a threshold, it can automatically initiate a booking or allow the user to do so manually through the Blynk app, updating **ThingSpeak** with the booking status.

---

### Authors
* **Pakthapriyan S** - 225058031
* **Sairam Nikesh M** - 225058035
* **Sanjay M P** - 225058036