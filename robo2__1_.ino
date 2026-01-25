#include <ESP32Servo.h> // Use ESP32-specific servo library

// Define pins for the ultrasonic sensor
#define TRIG_PIN 13
#define ECHO_PIN 14

// Motor control pins for L293D
#define MOTOR1_IN1 16
#define MOTOR1_IN2 17
#define MOTOR2_IN3 18
#define MOTOR2_IN4 19

// Define servo pin and threshold distance (in cm)
#define SERVO_PIN 12
#define THRESHOLD 20 // Distance threshold to trigger turning

// Servo object for SG90
Servo servo;

void setup() {
  Serial.begin(115200);

  // Motor driver pins
  pinMode(MOTOR1_IN1, OUTPUT);
  pinMode(MOTOR1_IN2, OUTPUT);
  pinMode(MOTOR2_IN3, OUTPUT);
  pinMode(MOTOR2_IN4, OUTPUT);

  // Ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Attach servo motor to designated pin
  servo.attach(SERVO_PIN);
  servo.write(90); // Start with servo facing forward
}

void loop() {
  int distanceFront = getDistance(); // Check front distance
  if (distanceFront > THRESHOLD) {
    moveForward();
  } else {
    stopMotors();
    checkSurroundingsAndTurn(); // Check left and right before turning
  }
}

// Function to move car forward
void moveForward() {
  digitalWrite(MOTOR1_IN1, HIGH);
  digitalWrite(MOTOR1_IN2, LOW);
  digitalWrite(MOTOR2_IN3, HIGH);
  digitalWrite(MOTOR2_IN4, LOW);
}

// Function to turn left
void turnLeft() {
  digitalWrite(MOTOR1_IN1, LOW);
  digitalWrite(MOTOR1_IN2, HIGH);
  digitalWrite(MOTOR2_IN3, HIGH);
  digitalWrite(MOTOR2_IN4, LOW);
  delay(500); // Delay for turning
}

// Function to turn right
void turnRight() {
  digitalWrite(MOTOR1_IN1, HIGH);
  digitalWrite(MOTOR1_IN2, LOW);
  digitalWrite(MOTOR2_IN3, LOW);
  digitalWrite(MOTOR2_IN4, HIGH);
  delay(500); // Delay for turning
}

// Function to stop both motors
void stopMotors() {
  digitalWrite(MOTOR1_IN1, LOW);
  digitalWrite(MOTOR1_IN2, LOW);
  digitalWrite(MOTOR2_IN3, LOW);
  digitalWrite(MOTOR2_IN4, LOW);
}

// Function to check distances on left and right
void checkSurroundingsAndTurn() {
  // Check left
  servo.write(0); 
  delay(500); 
  int distanceLeft = getDistance();
  
  // Check right
  servo.write(180); 
  delay(500); 
  int distanceRight = getDistance();
  
  // Return servo to center
  servo.write(90);

  // Decide turn direction based on distances
  if (distanceLeft > distanceRight) {
    turnLeft();
  } else {
    turnRight();
  }
}

// Function to calculate distance from ultrasonic sensor
int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read pulse duration and calculate distance
  long duration = pulseIn(ECHO_PIN, HIGH);
  int distance = duration * 0.034 / 2;
  return distance;
}