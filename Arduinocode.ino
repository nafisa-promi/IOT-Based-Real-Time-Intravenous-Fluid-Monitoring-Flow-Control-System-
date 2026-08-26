// Arduino Uno Code
// IoT-Based Real-Time Intravenous Fluid Monitoring & Flow Control System

// === Pin Definitions ===
#define LDR_PIN A1
#define TEMP_PIN A0
#define PULSE_PIN A2
#define LASER_PIN 7
#define LED_PIN 13

// === Pulse Sensor Constants ===
int threshold = 550;
bool pulseDetected = false;
const int numSamples = 10;
int samples[numSamples];
int sampleIndex = 0;
const int offset = 60;

// === Timing Variables ===
unsigned long lastSensorTime = 0;
int currentSensor = 0; // 0: LDR, 1: Temp, 2: Pulse
bool laserOn = false;

// === Setup ===
void setup() {
  Serial.begin(9600);

  pinMode(LDR_PIN, INPUT);
  pinMode(TEMP_PIN, INPUT);
  pinMode(PULSE_PIN, INPUT);
  pinMode(LASER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  // === Laser ON ===
  digitalWrite(LASER_PIN, LOW);
  digitalWrite(LASER_PIN, HIGH);
  laserOn = true;

  Serial.println("Laser ON. Monitoring begins...");
}

// === Main Loop ===
void loop() {
  if (laserOn && millis() - lastSensorTime >= 1000) {
    lastSensorTime = millis();

    switch (currentSensor) {
      case 0:
        sendLDR();
        break;

      case 1:
        sendTemp();
        break;

      case 2:
        sendPulse();
        break;
    }

    currentSensor = (currentSensor + 1) % 3;
  }
}

// === LDR ===
void sendLDR() {
  int light_val = analogRead(LDR_PIN);
  Serial.println(light_val); // Sent to ESP32
  delay(2000);
}

// === Temperature ===
void sendTemp() {
  int raw = analogRead(TEMP_PIN);
  float voltage = (raw / 1024.0) * 1100.0;
  float tempC = voltage / 10.0;

  Serial.println((int)tempC); // Sent to ESP32
  delay(2000);
}

// === Pulse Sensor ===
void sendPulse() {
  int raw = analogRead(PULSE_PIN);

  samples[sampleIndex] = raw;
  sampleIndex = (sampleIndex + 1) % numSamples;

  long sum = 0;
  for (int i = 0; i < numSamples; i++) {
    sum += samples[i];
  }

  int avg = sum / numSamples;
  float bpm = 0.067 * avg + offset;

  if (avg > threshold && !pulseDetected) {
    pulseDetected = true;
    digitalWrite(LED_PIN, HIGH);
  }

  if (avg < threshold) {
    pulseDetected = false;
    digitalWrite(LED_PIN, LOW);
  }

  Serial.println((int)bpm); // Sent to ESP32
  delay(2000);
}
