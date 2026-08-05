![Project Image](https://res.cloudinary.com/dhmxvivgg/image/upload/v1785954291/etyra_seo/projects/project_2555dd7f-ee38-4712-a3b5-2ca6668e2f8d.jpg)

[English](README.md) | [Romanian](README-ro.md)

---

# Beginner's Smart Home Temperature Alert System 🚀

Welcome to the "Beginner's Smart Home Temperature Alert System" guide! This project is designed to help electronics enthusiasts and engineering students create a simple yet effective temperature alert system using a [DHT22 Temperature & Humidity Sensor [EN Market]](https://electronicmarket.ro/en-gb/digital-temperature-humidity-sensor-module-dht22-am2302) and an [RGB LED Module (Keyes) [EN Market]](https://electronicmarket.ro/product/ky-016-modul-senzor-led-rgb). The system provides visual alerts with color changes based on temperature thresholds.

## Overview 💡

In this project, you will learn how to set up a temperature monitoring system that changes the color of an RGB LED to indicate the current temperature range. This project is perfect for those new to the world of Arduino and embedded systems.

### Key Components

- [Arduino Uno R3](https://electronicmarket.ro/product/arduino-uno-r3-smd-board-with-usb-cable)
- [DHT22 Temperature & Humidity Sensor [EN Market]](https://electronicmarket.ro/en-gb/digital-temperature-humidity-sensor-module-dht22-am2302)
- [400 Tie-Points Breadboard (Half Size) [EN Market]](https://electronicmarket.ro/product/400-puncte-fara-lipire-breadboard)
- [RGB LED Module (Keyes) [EN Market]](https://electronicmarket.ro/product/ky-016-modul-senzor-led-rgb)
- [Dupont Jumper Wires (Male-to-Male) [EN Market]](https://electronicmarket.ro/product/cabluri-jumper-de-20-cm-cu-40-de-pini-de-la-tata-la-tata)

## Theory of Operation 🔧

The system utilizes a DHT22 sensor to measure the ambient temperature. Based on predefined thresholds, the RGB LED changes color to visually represent the temperature range:

- **Blue**: Temperature is below the comfortable range.
- **Green**: Temperature is within the comfortable range.
- **Red**: Temperature is above the comfortable range.

## Hardware Setup 🔌

### Components Table

| Component | Pin on Component      | Pin on [Arduino Uno R3](https://electronicmarket.ro/product/arduino-uno-r3-smd-board-with-usb-cable) |
|-----------|-----------------------|--------------------------------------|
| DHT22 Sensor | Data Pin             | Digital Pin 2                        |
| RGB LED Module | RED, GREEN, BLUE Pins | Digital Pins 9, 10, 11               |
| RGB LED Module | Common Cathode Pin | Ground                              |

### Wiring Description

1. **DHT22 Sensor**:
   - Connect the data pin to Digital Pin 2 on the Arduino.
   - Connect power and ground pins to 5V and GND respectively.

2. **RGB LED Module**:
   - Connect the RED, GREEN, and BLUE pins to Digital Pins 9, 10, and 11.
   - Connect the common cathode to GND.

> **Wiring Diagram Description**: Arrange the components on the [400 Tie-Points Breadboard (Half Size) [EN Market]](https://electronicmarket.ro/product/400-puncte-fara-lipire-breadboard) with the DHT22 sensor and RGB LED module on opposite sides. Use [Dupont Jumper Wires (Male-to-Male) [EN Market]](https://electronicmarket.ro/product/cabluri-jumper-de-20-cm-cu-40-de-pini-de-la-tata-la-tata) to connect the components to the Arduino.

## Software Implementation 🛠️

### Arduino Sketch

```cpp
#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22

#define RED_PIN 9
#define GREEN_PIN 10
#define BLUE_PIN 11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);
}

void loop() {
  float temperature = dht.readTemperature();
  
  if (isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }
  
  Serial.print("Temperature: ");
  Serial.println(temperature);

  if (temperature < 20) {
    setLEDColor(0, 0, 255); // Blue
  } else if (temperature >= 20 && temperature <= 25) {
    setLEDColor(0, 255, 0); // Green
  } else {
    setLEDColor(255, 0, 0); // Red
  }
  
  delay(2000);
}

void setLEDColor(int red, int green, int blue) {
  analogWrite(RED_PIN, red);
  analogWrite(GREEN_PIN, green);
  analogWrite(BLUE_PIN, blue);
}
```

## Testing & Calibration ⚙️

1. **Upload the Sketch**: Connect your [Arduino Uno R3](https://electronicmarket.ro/product/arduino-uno-r3-smd-board-with-usb-cable) to your computer and upload the sketch.
2. **Open Serial Monitor**: Check the temperature readings and ensure the RGB LED color changes as expected.
3. **Calibrate Thresholds**: Adjust the temperature thresholds in the code to match your desired settings.

### Example Serial Monitor Output

```
Temperature: 18.50
Temperature: 22.30
Temperature: 26.00
```

## Common Issues ⚠️

1. **DHT22 Sensor Not Reading**: Ensure the data pin is correctly connected and the sensor library is installed.
2. **RGB LED Not Lighting Up**: Check the connections and ensure the correct pins are used.
3. **Incorrect Color Display**: Verify the PWM connections and ensure the code logic matches the desired temperature ranges.

## Next Steps 🔭

1. **Add Humidity Alerts**: Expand the system to monitor humidity and provide alerts via an additional LED or buzzer.
2. **Wi-Fi Integration**: Implement a Wi-Fi module to send temperature alerts to a smartphone app.
3. **Data Logging**: Use an SD card module to log temperature data over time for analysis.
