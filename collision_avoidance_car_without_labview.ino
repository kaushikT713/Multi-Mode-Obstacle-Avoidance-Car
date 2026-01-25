#include <NewPing.h>
#include <Servo.h>

Servo myservo;

// Ultrasonic Sensor Pins
#define TRIG_PIN A4
#define ECHO_PIN A3
#define MAX_DISTANCE 200 // Max distance to measure (cm)

// L293D Motor Pins (ENA/ENB jumpered)
const int IN1 = 2;  // Left Motor Forward
const int IN2 = 3;  // Left Motor Backward
const int IN3 = 4;  // Right Motor Forward
const int IN4 = 5;  // Right Motor Backward

// Servo Pin
const int SERVO_PIN = 6;

// Distances
int rightDistance, leftDistance, frontDistance;

NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);

void setup() {
  Serial.begin(9600);
  myservo.attach(SERVO_PIN);
  
  // Set motor control pins as OUTPUT
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Start with motors stopped
  moveStop();
  delay(2000); // Initial delay
}

void loop() {
  avoidObstacle();
}

//----- Motor Control Functions -----//
void moveStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("Moving Forward");
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("Moving Backward");
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("Turning Right");
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("Turning Left");
}

//----- Servo Functions -----//
void lookRight() {
  myservo.write(0);    // 0° = Right
  delay(500);
}

void lookLeft() {
  myservo.write(180);  // 180° = Left
  delay(500);
}

void lookFront() {
  myservo.write(90);   // 90° = Front
  delay(500);
}

//----- Sensor Function -----//
int getDistance() {
  delay(50); // Short delay for stability
  int cm = sonar.ping_cm();
  if (cm == 0) cm = MAX_DISTANCE; // Handle out-of-range
  return cm;
}

//----- Obstacle Avoidance Logic -----//
void avoidObstacle() {
  lookFront();
  frontDistance = getDistance();
  Serial.print("Front: "); Serial.print(frontDistance); Serial.println(" cm");
  
  if (frontDistance < 30) {
    // Obstacle detected - scan surroundings
    moveStop();
    Serial.println("Obstacle Detected!");
    
    lookRight();
    rightDistance = getDistance();
    Serial.print("Right: "); Serial.print(rightDistance); Serial.println(" cm");
    
    lookLeft();
    leftDistance = getDistance();
    Serial.print("Left: "); Serial.print(leftDistance); Serial.println(" cm");
    
    lookFront(); // Return servo to center
    
    // Decision making
    if (rightDistance > leftDistance && rightDistance > 30) {
      // More space on right - turn right
      moveBackward();
      delay(300);
      turnRight();
      delay(500);
    } 
    else if (leftDistance > rightDistance && leftDistance > 30) {
      // More space on left - turn left
      moveBackward();
      delay(300);
      turnLeft();
      delay(500);
    } 
    else {
      // No clear path - reverse
      moveBackward();
      delay(1000);
      turnRight(); // Random turn
      delay(800);
    }
  } 
  else {
    // No obstacle - move forward
    moveForward();
  }
}