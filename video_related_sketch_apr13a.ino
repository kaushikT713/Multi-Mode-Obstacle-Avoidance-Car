#include <NewPing.h>
#include <Servo.h>

Servo myservo;

#define TRIG_PIN A4
#define ECHO_PIN A3
#define MAX_DISTANCE 200

const int IN1 = 2;
const int IN2 = 3;
const int IN3 = 4;
const int IN4 = 5;

const int SERVO_PIN = 6;

int rightDistance, leftDistance, frontDistance;

NewPing sonar(TRIG_PIN, ECHO_PIN, MAX_DISTANCE);

void setup() {
  Serial.begin(9600);
  myservo.attach(SERVO_PIN);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  moveStop();
  delay(2000);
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

void rotateBack() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("Rotating 180°");
  delay(1000); // Adjust for accurate 180° rotation
}

//----- Servo Functions -----//
void lookRight() {
  myservo.write(0);
  delay(500);
}

void lookLeft() {
  myservo.write(180);
  delay(500);
}

void lookFront() {
  myservo.write(90);
  delay(500);
}

//----- Sensor Function -----//
int getDistance() {
  delay(50);
  int cm = sonar.ping_cm();
  if (cm == 0) cm = MAX_DISTANCE;
  return cm;
}

//----- Obstacle Avoidance Logic -----//
void avoidObstacle() {
  lookFront();
  frontDistance = getDistance();
  Serial.print("Front: "); Serial.print(frontDistance); Serial.println(" cm");

  if (frontDistance < 30) {
    moveStop();
    Serial.println("Obstacle Detected!");

    // Scan surroundings
    lookRight();
    rightDistance = getDistance();
    Serial.print("Right: "); Serial.print(rightDistance); Serial.println(" cm");

    lookLeft();
    leftDistance = getDistance();
    Serial.print("Left: "); Serial.print(leftDistance); Serial.println(" cm");

    lookFront(); // Reset to center

    // ---- Decision Logic ---- //

    // Case 1: Right is blocked, Left is clear
    if (rightDistance < 30 && leftDistance >= 30) {
      Serial.println("Right Blocked. Turning Left.");
      turnLeft();
      delay(500);
      moveForward();
      delay(500); // Move ahead after turning
    }

    // Case 2: Left is blocked, Right is clear
    else if (leftDistance < 30 && rightDistance >= 30) {
      Serial.println("Left Blocked. Turning Right.");
      turnRight();
      delay(500);
      moveForward();
      delay(500);
    }

    // Case 3: Both sides blocked
    else if (leftDistance < 30 && rightDistance < 30) {
      Serial.println("Both Sides Blocked. Reversing Slightly.");

      moveBackward();
      delay(500); // Small retreat

      if (rightDistance > leftDistance + 5) {
        Serial.println("More space on Right. Turning Right.");
        turnRight();
        delay(600);
        moveForward();
        delay(500);
      }
      else if (leftDistance > rightDistance + 5) {
        Serial.println("More space on Left. Turning Left.");
        turnLeft();
        delay(600);
        moveForward();
        delay(500);
      }
      else {
        Serial.println("Equal Distance. Rotating 180°.");
        rotateBack();
        moveForward();
        delay(500);
      }
    }

    // Case 4: Both sides clear, just front blocked
    else {
      Serial.println("Front Blocked. Choosing Side With More Space.");
      if (rightDistance > leftDistance) {
        turnRight();
        delay(500);
        moveForward();
        delay(500);
      } else {
        turnLeft();
        delay(500);
        moveForward();
        delay(500);
      }
    }
  }
  else {
    moveForward();
  }
}

