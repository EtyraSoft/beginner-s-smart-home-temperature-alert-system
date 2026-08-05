/*
  Project: Beginner's Smart Home Temperature Alert System
  Description: This project uses a DHT22 temperature and humidity sensor to monitor temperature changes and provides visual alerts using an RGB LED module.
  The RGB LED changes color based on temperature thresholds: 
  - Blue for cold temperatures
  - Green for normal temperatures
  - Red for hot temperatures
  
  Components:
  - Arduino Uno R3
  - DHT22 Temperature & Humidity Sensor
  - RGB LED Module (Keyes)
  - 400 Tie-Points Breadboard (Half Size)
  - Dupont Jumper Wires (Male-to-Male)

  Author: Your Name
  Date: Today's Date
*/

#include <DHT.h>  // Include the DHT library for sensor communication

// Pin Definitions
#define DHT_PIN 2          // Pin connected to the DHT22 data pin
#define DHT_TYPE DHT22     // Define the type of DHT sensor
#define RED_PIN 9          // Pin connected to the red LED pin of the RGB module
#define GREEN_PIN 10       // Pin connected to the green LED pin of the RGB module
#define BLUE_PIN 11        // Pin connected to the blue LED pin of the RGB module

// Temperature Thresholds (in Celsius)
#define COLD_THRESHOLD 18  // Temperature below which the LED turns blue
#define HOT_THRESHOLD 26   // Temperature above which the LED turns red

DHT dht(DHT_PIN, DHT_TYPE);  // Initialize the DHT sensor

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println("Smart Home Temperature Alert System");

  // Initialize the DHT sensor
  dht.begin();

  // Set RGB LED pins as outputs
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BLUE_PIN, OUTPUT);

  // Turn off all LEDs initially
  turnOffLED();
}

void loop() {
  // Read temperature from the DHT22 sensor
  float temperature = dht.readTemperature();

  // Check if the reading was successful
  if (isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;  // Exit the loop if reading fails
  }

  // Print the temperature value to the serial monitor
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  // Determine LED color based on temperature thresholds
  if (temperature < COLD_THRESHOLD) {
    setLEDColor(0, 0, 255);  // Blue for cold
  } else if (temperature > HOT_THRESHOLD) {
    setLEDColor(255, 0, 0);  // Red for hot
  } else {
    setLEDColor(0, 255, 0);  // Green for normal
  }

  // Delay to allow time for the sensor to stabilize
  delay(2000);
}

// Function to set the RGB LED color
void setLEDColor(int redValue, int greenValue, int blueValue) {
  analogWrite(RED_PIN, redValue);
  analogWrite(GREEN_PIN, greenValue);
  analogWrite(BLUE_PIN, blueValue);
}

// Function to turn off all LEDs
void turnOffLED() {
  setLEDColor(0, 0, 0);
}