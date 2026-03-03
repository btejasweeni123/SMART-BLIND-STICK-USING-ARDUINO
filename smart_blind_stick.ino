#include <SoftwareSerial.h>

// Ultrasonic Sensor Pins
const int trigPin = 9;
const int echoPin = 10;

// Buzzer Pin
const int buzzer = 8;

// GPS Module Pins (TX, RX)
SoftwareSerial gps(4, 3);  // RX, TX

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  
  Serial.begin(9600);
  gps.begin(9600);
}

void loop() {

  // Ultrasonic Sensor Trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read Echo
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  // Obstacle Detection
  if (distance > 0 && distance < 50) {   // 50 cm range
    digitalWrite(buzzer, HIGH);
  } else {
    digitalWrite(buzzer, LOW);
  }

  // GPS Data Reading
  while (gps.available()) {
    Serial.write(gps.read());
  }

  delay(500);
}