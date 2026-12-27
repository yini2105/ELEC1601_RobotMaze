
#include <Servo.h>

// IR sensor pins (right, middle, left)
const int irLedPin_2 = 6, irReceiverPin_2 = 7;  // Middle sensor
const int irLedPin_1 = 10, irReceiverPin_1 = 11; // Right sensor
const int irLedPin_3 = 2, irReceiverPin_3 = 3;   // Left sensor

// Red LED pins (right, middle, left)
const int redLedPin_2 = A1;  // Middle LED
const int redLedPin_1 = A2;  // Right LED
const int redLedPin_3 = A0;  // Left LED

Servo servoLeft;
Servo servoRight;

// Threshold for IR detection (adjust this value to make the sensors less sensitive)
const int detectionThreshold = 200; // Higher value means less sensitivity

void setup() {
  pinMode(irReceiverPin_1, INPUT); 
  pinMode(irLedPin_1, OUTPUT); 
  pinMode(irReceiverPin_2, INPUT); 
  pinMode(irLedPin_2, OUTPUT); 
  pinMode(irReceiverPin_3, INPUT); 
  pinMode(irLedPin_3, OUTPUT); 
  
  pinMode(redLedPin_1, OUTPUT);
  pinMode(redLedPin_2, OUTPUT);
  pinMode(redLedPin_3, OUTPUT);

  servoLeft.attach(13);                
  servoRight.attach(12);

  Serial.begin(9600);
}  

void loop() {
  int irVal_1 = irDetect_1(38000);  // Right sensor
  int irVal_2 = irDetect_2(38000);  // Middle sensor
  int irVal_3 = irDetect_3(38000);  // Left sensor

  // Move forward when both left and right sensors detect walls
  if (irVal_1 < detectionThreshold && irVal_3 < detectionThreshold) {
    Serial.println("Moving FORWARD");
    moveForward();
    resetValues(irVal_1, irVal_2, irVal_3);
  }
  // Turn right if middle and left are detecting, but right is not
  else if (irVal_2 < detectionThreshold && irVal_3 < detectionThreshold && irVal_1 >= detectionThreshold) {
    Serial.println("Turning RIGHT");
    turnRight();
    resetValues(irVal_1, irVal_2, irVal_3);
  }
  // Turn left if middle and right are detecting, but left is not
  else if (irVal_2 < detectionThreshold && irVal_1 < detectionThreshold && irVal_3 >= detectionThreshold) {
    Serial.println("Turning LEFT");
    turnLeft();
    resetValues(irVal_1, irVal_2, irVal_3);
  }
}

// Function to detect IR object for sensor 1 (right)
int irDetect_1(long frequency) {
  tone(irLedPin_1, frequency);
  delay(1);
  noTone(irLedPin_1);
  int ir = analogRead(irReceiverPin_1);  // Changed to analogRead to work with thresholds
  return ir;
}

// Function to detect IR object for sensor 2 (middle)
int irDetect_2(long frequency) {
  tone(irLedPin_2, frequency);
  delay(1);
  noTone(irLedPin_2);
  int ir = analogRead(irReceiverPin_2);  // Changed to analogRead to work with thresholds
  return ir;
}

// Function to detect IR object for sensor 3 (left)
int irDetect_3(long frequency) {
  tone(irLedPin_3, frequency);
  delay(1);
  noTone(irLedPin_3);
  int ir = analogRead(irReceiverPin_3);  // Changed to analogRead to work with thresholds
  return ir;
}

// Move forward function
void moveForward() {
  digitalWrite(redLedPin_1, HIGH);
  digitalWrite(redLedPin_3, HIGH);
  servoLeft.write(1600);   // Adjust this to control forward speed
  servoRight.write(1400);  // Adjust this to control forward speed
  delay(400);              // Move forward for some time
  digitalWrite(redLedPin_1, LOW);
  digitalWrite(redLedPin_3, LOW);
}

// Turn right function
void turnRight() {
  digitalWrite(redLedPin_2, HIGH);
  digitalWrite(redLedPin_3, HIGH);
  servoLeft.write(1600);   // Left motor forward
  servoRight.write(1700);  // Right motor backward for turning
  delay(400);              // Turn for some time
  digitalWrite(redLedPin_2, LOW);
  digitalWrite(redLedPin_3, LOW);
}

// Turn left function
void turnLeft() {
  digitalWrite(redLedPin_2, HIGH);
  digitalWrite(redLedPin_1, HIGH);
  servoLeft.write(1700);   // Left motor backward for turning
  servoRight.write(1400);  // Right motor forward
  delay(400);              // Turn for some time
  digitalWrite(redLedPin_2, LOW);
  digitalWrite(redLedPin_1, LOW);
}

// Reset IR values after handling
void resetValues(int& ir1, int& ir2, int& ir3) {
  ir1 = 1024; // Reset to max possible value for analogRead (indicating no detection)
  ir2 = 1024;
  ir3 = 1024;
}


