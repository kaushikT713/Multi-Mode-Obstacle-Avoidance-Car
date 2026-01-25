#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>

// RF Module Setup
RF24 radio(9, 10); // CE, CSN
const byte address[6] = "00001";
char command;

// Motor Pins
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 A0

// Obstacle Avoidance
#define SWITCH_PIN A1
#define TRIG_PIN A2
#define ECHO_PIN A3
#define SERVO_PIN 5

Servo scanner;

bool obstacleMode = false;
long duration;
int distance;

void setup() {
  Serial.begin(9600);

  // Radio Setup
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();

  // Motor Setup
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Obstacle Setup
  pinMode(SWITCH_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Servo Setup
  scanner.attach(SERVO_PIN);
  scanner.write(90); // Forward

  stopMotors();
  Serial.println("System Ready");
}

void loop() {
  obstacleMode = digitalRead(SWITCH_PIN);

  if (obstacleMode) {
    // Obstacle avoidance mode
    obstacleAvoidance();
  } else {
    // Normal RF mode
    if (radio.available()) {
      radio.read(&command, sizeof(command));

      Serial.print("Received Command: ");
      Serial.println(command);

      switch (command) {
        case 'F': forward(); Serial.println("Moving Forward"); break;
        case 'B': backward(); Serial.println("Moving Backward"); break;
        case 'L': turnLeftSmooth(); Serial.println("Turning Left"); break;
        case 'R': turnRightSmooth(); Serial.println("Turning Right"); break;
        default: stopMotors(); Serial.println("Stopped"); break;
      }
    }
  }
}

// ---------- Movement ----------
void forward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

void turnLeftSmooth() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void turnRightSmooth() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}

// ---------- Obstacle Avoidance ----------
void obstacleAvoidance() {
  scanner.write(90); // Face forward
  delay(300);
  distance = readDistance();

  if (distance < 30) {
    stopMotors();
    delay(300);

    scanner.write(20); // Scan left
    delay(500);
    int leftDist = readDistance();

    scanner.write(160); // Scan right
    delay(500);
    int rightDist = readDistance();

    scanner.write(90); // Reset center
    delay(300);

    if (leftDist < 30 && rightDist < 30) {
      // Both blocked — back up and turn right
      Serial.println("Obstacle on both sides — backing and turning right");
      backward();
      delay(400);
      turnRightSmooth();
      delay(400);
      stopMotors();
      delay(300);
      
      // Re-run avoidance logic
      obstacleAvoidance();
    } 
    else if (leftDist > rightDist) {
      turnLeftSmooth();
      delay(400);
    } else {
      turnRightSmooth();
      delay(400);
    }
  } else {
    forward();
  }
}

// ---------- Distance Measurement ----------
int readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.034 / 2;
}