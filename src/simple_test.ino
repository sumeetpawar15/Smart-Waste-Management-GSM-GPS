#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Define pins for Ultrasonic Sensor
const int trigPin = 5;
const int echoPin = 18;

// Define UART2 pins for SIM900A
#define SIM900_TX 17  // Connect to SIM900A RX
#define SIM900_RX 16  // Connect to SIM900A TX

// Define threshold for dustbin full (adjust as needed)
const int binFullThreshold = 10;

// Initialize LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Use Serial2 for GSM (ESP32 supports multiple hardware serial ports)
HardwareSerial sim900a(2);

void setup() {
  Serial.begin(115200);  // Serial Monitor
  sim900.begin(9600, SERIAL_8N1, SIM900_RX, SIM900_TX);  // GSM Module

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(" Smart Dustbin");
  delay(2000);
  lcd.clear();

  // Set pin modes for Ultrasonic Sensor
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Initialize GSM Module
  sendSMS("Smart Dustbin System Initialized.");
}

void loop() {
  // Measure distance
  int distance = getDistance();

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print(" Smart Dustbin");
  lcd.setCursor(0, 1);
  lcd.print("Distance: ");
  lcd.print(distance);
  lcd.print(" cm ");

  // Print to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // If bin is full, send SMS alert
  if (distance < binFullThreshold) {
    sendSMS("Alert: The dustbin is full! Please empty it.");
    delay(60000); // Wait 1 minute before sending another alert
  }

  delay(1000); // Wait before next reading
}

// Function to measure distance using Ultrasonic Sensor
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;
  return distance;
}

// Function to send SMS using GSM SIM900A
void sendSMS(String message) {
  Serial.println("Sending SMS...");
  sim900.println("AT+CMGF=1");  // Set SMS mode to text
  delay(1000);
  sim900.println("AT+CMGS=\"+917841984474\""); // Replace with your phone number
  delay(1000);
  sim900.println(message); // Message content
  delay(1000);
  sim900.write(26); // ASCII code for CTRL+Z to send SMS
  delay(5000);
  Serial.println("SMS Sent.");
}
