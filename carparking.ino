#include <Servo.h>

// Pin definitions
const int trigPin = D5; // HC-SR04 Trigger pin
const int echoPin = D6; // HC-SR04 Echo pin
Servo myServo;          // Servo object

// Variables
long duration;
int distance;

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

  // Configure pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // Attach servo to a GPIO pin
  myServo.attach(D4); // Connect servo to GPIO D4
  myServo.write(90);  // Set initial position to 90 degrees

  Serial.println("Setup complete. Measuring distance...");
}

void loop() {
  // Measure distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000); // Timeout after 30ms
  distance = duration * 0.034 / 2;         // Convert to cm

  // Print distance to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Control servo based on distance
  if (distance > 0 && distance <= 10) {
    myServo.write(0); // Turn servo to 0 degrees
    Serial.println("Servo at 0 degrees");
  } else if (distance > 10 && distance <= 30) {
    myServo.write(90); // Turn servo to 90 degrees
    Serial.println("Servo at 90 degrees");
  } else if (distance > 30) {
    myServo.write(180); // Turn servo to 180 degrees
    Serial.println("Servo at 180 degrees");
  } else {
    Serial.println("Out of range or invalid measurement");
  }

  delay(500); // Short delay before next measurement
}