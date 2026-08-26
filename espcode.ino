// ESP32 Code
// IoT-Based Real-Time Intravenous Fluid Monitoring & Flow Control System

#define RXp2 16
#define TXp2 17

// Replace these with your own Blynk credentials.
// NEVER upload real credentials to a public GitHub repository.
#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_BLYNK_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

Servo regulatorServo;

int servoPin = 13;
int blueLED = 2;

BlynkTimer timer;

int sensorType = 0; // 0: LDR, 1: Temp, 2: Pulse

// === Send Sensor Data to Blynk ===
void sendToBlynk(int value) {
  switch (sensorType) {

    case 0:
      Blynk.virtualWrite(V2, value); // LDR data
      break;

    case 1:
      Blynk.virtualWrite(V3, value); // Temperature data
      break;

    case 2:
      Blynk.virtualWrite(V4, value); // Pulse data
      break;
  }

  sensorType = (sensorType + 1) % 3;
}

// === Blynk Virtual Button Control for Servo (V1) ===
BLYNK_WRITE(V1) {
  int pos = param.asInt();

  regulatorServo.write(pos);

  Serial.print("Servo set to: ");
  Serial.println(pos);
}

// === Blynk Virtual Button Control for LED (V0) ===
BLYNK_WRITE(V0) {
  int state = param.asInt();

  digitalWrite(blueLED, state);

  Serial.println(state ? "LED ON" : "LED OFF");
}

// === Setup ===
void setup() {
  Serial.begin(115200);

  // Start serial communication with Arduino
  Serial2.begin(9600, SERIAL_8N1, RXp2, TXp2);

  pinMode(blueLED, OUTPUT);

  // Attach servo
  regulatorServo.attach(servoPin);

  // Connect to Blynk server
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// === Main Loop ===
void loop() {
  Blynk.run();
  timer.run();

  // Check whether data is available from Arduino
  if (Serial2.available()) {

    String received = Serial2.readStringUntil('\n');

    if (received.length()) {

      int value = received.toInt();

      Serial.print("Received: ");
      Serial.println(value);

      sendToBlynk(value);
    }
  }
}
