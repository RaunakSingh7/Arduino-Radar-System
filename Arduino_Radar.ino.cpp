#include <Servo.h>

// Define Pins
const int trigPin = 10;
const int echoPin = 11;
const int servoPin = 9;

// Variables
long duration;
int distance;
Servo myServo;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
  myServo.attach(servoPin);
}

void loop() {
  // Sweep from 15 to 165 degrees
  for(int i = 15; i <= 165; i++) {
    myServo.write(i);
    delay(30);
    distance = calculateDistance();
    
    // Send data to PC via Serial (Format: Angle,Distance.)
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print("."); 
  }
  
  // Sweep back from 165 to 15 degrees
  for(int i = 165; i >= 15; i--) {
    myServo.write(i);
    delay(30);
    distance = calculateDistance();
    
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}

// Function to calculate distance using C logic
int calculateDistance() {
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // Speed of sound wave
  
  // Cap distance at 40cm for clean UI display
  if(distance > 40) { distance = 40; }
  return distance;
}