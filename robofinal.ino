#define BLYNK_TEMPLATE_ID "TMPL3X3RmhEQa"
#define BLYNK_TEMPLATE_NAME "obstacle avoiding car"
#define BLYNK_AUTH_TOKEN "mmAyZntwO9etILWl_BFPzULJ6FGEd22l"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

// WiFi credentials
char ssid[] = ".";
char pass[] = "123456789";

// Motor and Sensor Pins
#define TRIG_PIN 13
#define ECHO_PIN 14
#define MOTOR1_IN1 16
#define MOTOR1_IN2 17
#define MOTOR2_IN3 18
#define MOTOR2_IN4 19
#define SERVO_PIN 12
#define THRESHOLD 20 // Distance threshold

Servo servo;
BlynkTimer timer;

bool manualMode = false;  // Default: Automatic Mode

void setup() {
  Serial.begin(115200);
  
  pinMode(MOTOR1_IN1, OUTPUT);
  pinMode(MOTOR1_IN2, OUTPUT);
  pinMode(MOTOR2_IN3, OUTPUT);
  pinMode(MOTOR2_IN4, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  servo.attach(SERVO_PIN);
  servo.write(90);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(500L, checkObstacle);
}

// **Blynk Auto/Manual Mode (V5)**
BLYNK_WRITE(V5) {
  manualMode = param.asInt();
  if (manualMode) {
    stopMotors();
    Serial.println("Manual Mode Activated");
  } else {
    Serial.println("Automatic Mode Activated");
  }
}

// **Manual Control Buttons**
BLYNK_WRITE(V1) { if (manualMode) moveForward(); }
BLYNK_WRITE(V2) { if (manualMode) turnLeft(); }
BLYNK_WRITE(V3) { if (manualMode) turnRight(); }
BLYNK_WRITE(V4) { if (manualMode) stopMotors(); }

void loop() {
  Blynk.run();
  timer.run();
  if (!manualMode) checkObstacle();
}

// **Obstacle Avoidance Logic**
void checkObstacle() {
  int distanceFront = getDistance();
  if (distanceFront > THRESHOLD) {
    moveForward();
  } else {
    stopMotors();
    checkSurroundingsAndTurn();
  }
}

// **Motor Control Functions**
void moveForward() {
  digitalWrite(MOTOR1_IN1, HIGH);
  digitalWrite(MOTOR1_IN2, LOW);
  digitalWrite(MOTOR2_IN3, HIGH);
  digitalWrite(MOTOR2_IN4, LOW);
}

void turnLeft() {
  digitalWrite(MOTOR1_IN1, LOW);
  digitalWrite(MOTOR1_IN2, HIGH);
  digitalWrite(MOTOR2_IN3, HIGH);
  digitalWrite(MOTOR2_IN4, LOW);
  delay(500);
}

void turnRight() {
  digitalWrite(MOTOR1_IN1, HIGH);
  digitalWrite(MOTOR1_IN2, LOW);
  digitalWrite(MOTOR2_IN3, LOW);
  digitalWrite(MOTOR2_IN4, HIGH);
  delay(500);
}

void stopMotors() {
  digitalWrite(MOTOR1_IN1, LOW);
  digitalWrite(MOTOR1_IN2, LOW);
  digitalWrite(MOTOR2_IN3, LOW);
  digitalWrite(MOTOR2_IN4, LOW);
}

// **Ultrasonic Sensor**
int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  return duration * 0.034 / 2;
}

// **Check Left & Right Before Turning**
void checkSurroundingsAndTurn() {
  servo.write(0);
  delay(500);
  int distanceLeft = getDistance();
  
  servo.write(180);
  delay(500);
  int distanceRight = getDistance();
  
  servo.write(90);
  
  if (distanceLeft > distanceRight) {
    turnLeft();
  } else {
    turnRight();
  }
}
