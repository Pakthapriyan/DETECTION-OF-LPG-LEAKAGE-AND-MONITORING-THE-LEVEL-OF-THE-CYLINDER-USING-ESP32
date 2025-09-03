// Blynk Configuration
#define BLYNK_TEMPLATE_ID "TMPL3w1ePwJ9A"
#define BLYNK_TEMPLATE_NAME "IOT Gas Detection"
#define BLYNK_AUTH_TOKEN "cNMamJ6qAYsJjF0cvWo7-1ueqUuwZaN1"

#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include "HX711.h"

// Pin Configuration
#define MQ2_PIN 34        // Analog pin for MQ2
#define SERVO_PIN 32      // Pin for Servo
#define BUZZER_PIN 14     // Pin for Buzzer
#define DT_PIN 33         // HX711 DT pin
#define SCK_PIN 25        // HX711 SCK pin

// Blynk Credentials
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Sanjay MP";
char pass[] = "sanjay1328";

// Objects
Servo myServo;
HX711 scale;

// Parameters
float calibration_factor = -7050.0;  // Adjust after calibration
float emptyWeight = 0.1;             // Empty bottle weight in kg
float fullWeight = 1.1;              // Full bottle weight in kg
float regulatorOffThreshold = 5.0;   // Turn off regulator if gas below 5%
int gasThreshold = 800;              // MQ2 gas leakage threshold
bool manualControl = false;          // Manual control flag

void setup() {
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);

  // Servo Setup
  myServo.attach(SERVO_PIN);
  myServo.write(0);  // Start with regulator ON
  Serial.println("Servo Ready...");

  // Buzzer Setup
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("Buzzer Ready...");

  // Load Cell Setup
  scale.begin(DT_PIN, SCK_PIN);
  scale.set_scale(calibration_factor);
  scale.tare();  // Reset scale to 0
  Serial.println("Load Cell Ready...");

  // Gas Sensor Setup
  Serial.println("Gas monitoring started...");
}

// Blynk button to manually control the servo
BLYNK_WRITE(V0) {
  int switchState = param.asInt();
  if (switchState == 1) {
    myServo.write(90);  // Regulator OFF
    Serial.println("Manual: Regulator OFF");
    manualControl = true;
  } else {
    myServo.write(0);   // Regulator ON
    Serial.println("Manual: Regulator ON");
    manualControl = false;
  }
}

void loop() {
  Blynk.run();

  // Read gas concentration
  int gasValue = analogRead(MQ2_PIN);
  Serial.print("Gas Level: ");
  Serial.println(gasValue);

  // Read weight in kg
  float weight = scale.get_units(10) / 1000.0;  // Convert grams to kg
  Serial.print("Weight: ");
  Serial.print(weight, 3);
  Serial.println(" kg");

  // Estimate gas percentage left
  float gasRemaining = map(weight, emptyWeight, fullWeight, 0, 100);
  gasRemaining = constrain(gasRemaining, 0, 100);
  Serial.print("Gas Remaining: ");
  Serial.print(gasRemaining);
  Serial.println("%");

  // Send gas level to Blynk Gauge (V1)
  Blynk.virtualWrite(V1, gasRemaining);

  // Determine gas level status and update gauge
  if (gasRemaining < 30) {
    Serial.println("Gas Level: LOW ⚠️");
    Blynk.virtualWrite(V1, "LOW ⚠️");
  } else if (gasRemaining >= 30 && gasRemaining <= 70) {
    Serial.println("Gas Level: MEDIUM 🔄");
    Blynk.virtualWrite(V1, "MEDIUM 🔄");
  } else {
    Serial.println("Gas Level: HIGH ✅");
    Blynk.virtualWrite(V1, "HIGH ✅");
  }

  // Check for gas leakage and turn off regulator if detected
  if (gasValue > gasThreshold) {
    Serial.println("Gas leak detected! Turning off regulator...");
    myServo.write(90);  // Turn off regulator
    triggerBuzzer();    // Sound buzzer for leakage
    Blynk.virtualWrite(V2, 1);  // Notify/trigger alert
    delay(5000);
  }
  // Check if gas level is too low
  else if (gasRemaining <= regulatorOffThreshold && !manualControl) {
    Serial.println("Low gas detected! Turning off regulator...");
    myServo.write(90);  // Turn off regulator
    triggerBuzzer();    // Sound buzzer for low gas
    Blynk.virtualWrite(V2, 1);  // Notify/trigger alert
    delay(5000);
  } else {
    myServo.write(0);  // Keep regulator ON if safe
    digitalWrite(BUZZER_PIN, LOW);  // Buzzer OFF
    Blynk.virtualWrite(V2, 0);  // Reset alarm
  }

  delay(1000);  // Delay for stability
}

// Trigger buzzer for alert
void triggerBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(2000);
  digitalWrite(BUZZER_PIN, LOW);
  delay(1000);
}
