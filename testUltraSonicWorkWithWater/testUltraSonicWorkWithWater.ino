#define TRIG_PIN 9
#define ECHO_PIN 10

const int tankHeight = 27;
const int lowLevel = 5;
const int highLevel = 25;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  long duration;
  float distance;

  // Trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo with timeout (2000 us)
  duration = pulseIn(ECHO_PIN, HIGH, 2000);

  if (duration == 0) {
    Serial.println("❌ No echo received. Check sensor placement!");
  } else {
    // Convert to cm
    distance = (duration * 0.0343) / 2;

    float waterLevel = tankHeight - distance;

    // Clamp values
    if (waterLevel < 0) waterLevel = 0;
    if (waterLevel > tankHeight) waterLevel = tankHeight;

    Serial.print("Distance from sensor (cm): ");
    Serial.println(distance);
    Serial.print("Water Level (cm): ");
    Serial.println(waterLevel);

    if (waterLevel <= lowLevel) Serial.println("⚠️ Warning: Water level LOW!");
    else if (waterLevel >= highLevel) Serial.println("🔔 Notice: Bottle Almost Full!");
    else Serial.println("Water level is OK.");
  }

  Serial.println("-----------------------");
  delay(1000);
}
