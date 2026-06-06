#include <Servo.h>

// Left Wheel
#define ENA 11
#define IN1 4
#define IN2 5

// Right Wheel
#define ENB 10
#define IN3 6
#define IN4 7

#define IR_SENSOR 9
#define TRIG 2
#define ECHO 3

#define SERVO_PIN 8

// ===== NEW: BUZZER + REAR ULTRASONIC =====
#define BUZZER_PIN 12
#define TRIG_BACK A0
#define ECHO_BACK A1

Servo myservo;

const int MOTOR_SPEED = 255;
const int obstacleDistance = 20;
const int EDGE_VALUE = 1;

// ===== NEW =====
const int backSafeDistance = 15;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(IR_SENSOR, INPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // ===== NEW =====
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(TRIG_BACK, OUTPUT);
  pinMode(ECHO_BACK, INPUT);
  // ===== END =====

  myservo.attach(SERVO_PIN);
  myservo.write(90);

  Serial.begin(9600);
}

void loop() {

  bool edge = edgeDetected();
  int distance = getStableDistance();

  // ===== NEW: FRONT + BACK BUZZER LOGIC (NON-BLOCKING) =====
  int backDistance = getBackDistance();

  if (distance <= obstacleDistance || backDistance <= backSafeDistance) {
    smartBuzzer();   // NEW (non-blocking)
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
  // ===== END =====

  if (edge) {
    stopRobot();
    delay(100);

    safeBackward();   // NEW

    for(int i = 0; i < 50; i++) { 
      if(edgeDetected()) { stopRobot(); return; }

      // ===== NEW: CONTINUOUS BACK SAFETY =====
      if (getBackDistance() <= backSafeDistance) {
        stopRobot();
        return;
      }
      // ===== END =====

      delay(10); 
    }

    stopRobot();
    delay(100);

    turnRight();
    for(int i = 0; i < 70; i++) { 
      if(edgeDetected()) { stopRobot(); return; }
      delay(10); 
    }

    stopRobot();
    delay(100);
    return;
  }

  if (distance <= obstacleDistance) {
    stopRobot();
    delay(100);

    safeBackward();   // NEW

    for(int i = 0; i < 50; i++) { 
      if(edgeDetected()) { stopRobot(); return; }

      // ===== NEW: CONTINUOUS BACK SAFETY =====
      if (getBackDistance() <= backSafeDistance) {
        stopRobot();
        return;
      }
      // ===== END =====

      delay(10); 
    }

    stopRobot();
    delay(100);

    myservo.write(150);
    delay(300);
    int leftDistance = getStableDistance();

    myservo.write(30);
    delay(300);
    int rightDistance = getStableDistance();

    myservo.write(90);
    delay(300);

    if (leftDistance > rightDistance) {
      turnLeft();
    } else {
      turnRight();
    }

    for (int i = 0; i < 70; i++) {
      if (edgeDetected()) {
        stopRobot();
        return;
      }
      delay(10);
    }

    stopRobot();
    delay(100);
  }

  else {
    if (distance <= 35) {
      slowForward();
    } else {
      forward();
    }
  }
}

// ===== NEW: NON-BLOCKING BUZZER =====
void smartBuzzer() {
  static unsigned long lastToggle = 0;
  static bool state = false;

  if (millis() - lastToggle >= 100) {
    lastToggle = millis();
    state = !state;
    digitalWrite(BUZZER_PIN, state);
  }
}
// ===== END =====


// ===== NEW: BACK ULTRASONIC =====
int getBackDistance() {

  digitalWrite(TRIG_BACK, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_BACK, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_BACK, LOW);

  long duration = pulseIn(ECHO_BACK, HIGH, 25000);

  if (duration == 0) {
    return 250;
  }

  return duration * 0.034 / 2;
}
// ===== END =====


// ===== NEW: SAFE BACKWARD =====
void safeBackward() {

  int backDist = getBackDistance();

  if (backDist <= backSafeDistance) {
    stopRobot();
    return;
  }

  backward();  // existing function used
}
// ===== END =====


// ===== ORIGINAL CODE (UNCHANGED) =====

bool edgeDetected() {
  int count = 0;
  for (int i = 0; i < 5; i++) {
    if (digitalRead(IR_SENSOR) == EDGE_VALUE) {
      count++;
    }
    delay(2);
  }
  return (count >= 3);
}

int getStableDistance() {

  int valid = 0;
  int total = 0;

  for (int i = 0; i < 5; i++) {
    int d = getDistance();
    if (d > 0 && d < 250) {
      total += d;
      valid++;
    }
    delay(5);
  }

  if (valid == 0)
    return 250;

  return total / valid;
}

int getDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 25000);

  if (duration == 0) {
    return 250;
  }

  return duration * 0.034 / 2;
}

// MOTOR FUNCTIONS

void forward() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void slowForward() {
  analogWrite(ENA, 200);
  analogWrite(ENB, 200);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopRobot() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}