#include <Servo.h>

#define LEFT_MOTOR_FORWARD 6
#define LEFT_MOTOR_BACKWARD 7
#define LEFT_MOTOR_ENABLE 5
#define RIGHT_MOTOR_FORWARD 12
#define RIGHT_MOTOR_BACKWARD 13
#define RIGHT_MOTOR_ENABLE 11
#define ULTRASONIC_SENSOR_TRIG 9
#define ULTRASONIC_SENSOR_ECHO 10
#define SERVO_MOTOR 8

Servo myServo;

long duration;
float distanceCm;

void setup() {
  // put your setup code here, to run once:
  pinMode(LEFT_MOTOR_FORWARD, OUTPUT);
  pinMode(LEFT_MOTOR_BACKWARD, OUTPUT);
  pinMode(LEFT_MOTOR_ENABLE, OUTPUT);
  pinMode(RIGHT_MOTOR_FORWARD, OUTPUT);
  pinMode(RIGHT_MOTOR_BACKWARD, OUTPUT);
  pinMode(RIGHT_MOTOR_ENABLE, OUTPUT);
  pinMode(ULTRASONIC_SENSOR_TRIG, OUTPUT);
  pinMode(ULTRASONIC_SENSOR_ECHO, INPUT);
  myServo.attach(SERVO_MOTOR);
}

void loop() {
  // put your main code here, to run repeatedly:
  float leftDistance;
  float rightDistance;
  float d = checkDistance();
  myServo.write(90);
  if (d == 0 || d > 20) {moveForward();}
  else{
    stopMotors();
    moveBackward();
    delay(1000);
    stopMotors();
    lookLeft();
    leftDistance = checkDistance();
    lookRight();
    rightDistance = checkDistance();
    myServo.write(90);
    delay(500);
    if (leftDistance == 0) {leftDistance = 400;} 
    if (rightDistance == 0) {rightDistance = 400;} 
    if (leftDistance < rightDistance) {
      moveRight();
      delay(1000);
      stopMotors();
    }
    else {
      moveLeft();
      delay(1000);
      stopMotors();
    }
  }
}

float checkDistance() {
  digitalWrite(ULTRASONIC_SENSOR_TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(ULTRASONIC_SENSOR_TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(ULTRASONIC_SENSOR_TRIG, LOW);

  duration = pulseIn(ULTRASONIC_SENSOR_ECHO, HIGH, 30000);
  delay(30);

  distanceCm = (duration * 0.0343) / 2.0;
  return distanceCm;
}

void moveForward() {
  digitalWrite(LEFT_MOTOR_FORWARD, HIGH);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  analogWrite(LEFT_MOTOR_ENABLE, 150);
  digitalWrite(RIGHT_MOTOR_FORWARD, HIGH);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
  analogWrite(RIGHT_MOTOR_ENABLE, 150);
}

void moveBackward() {
  digitalWrite(LEFT_MOTOR_FORWARD, LOW);
  digitalWrite(LEFT_MOTOR_BACKWARD, HIGH);
  analogWrite(LEFT_MOTOR_ENABLE, 150);
  digitalWrite(RIGHT_MOTOR_FORWARD, LOW);
  digitalWrite(RIGHT_MOTOR_BACKWARD, HIGH);
  analogWrite(RIGHT_MOTOR_ENABLE, 150);
}

void moveLeft() {
  digitalWrite(LEFT_MOTOR_FORWARD, LOW);
  digitalWrite(LEFT_MOTOR_BACKWARD, HIGH);
  analogWrite(LEFT_MOTOR_ENABLE, 150);
  digitalWrite(RIGHT_MOTOR_FORWARD, HIGH);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
  analogWrite(RIGHT_MOTOR_ENABLE, 150);
}

void moveRight() {
  digitalWrite(LEFT_MOTOR_FORWARD, HIGH);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  analogWrite(LEFT_MOTOR_ENABLE, 150);
  digitalWrite(RIGHT_MOTOR_FORWARD, LOW);
  digitalWrite(RIGHT_MOTOR_BACKWARD, HIGH);
  analogWrite(RIGHT_MOTOR_ENABLE, 150);
}

void stopMotors() {
  digitalWrite(LEFT_MOTOR_FORWARD, LOW);
  digitalWrite(LEFT_MOTOR_BACKWARD, LOW);
  analogWrite(LEFT_MOTOR_ENABLE, 0);
  digitalWrite(RIGHT_MOTOR_FORWARD, LOW);
  digitalWrite(RIGHT_MOTOR_BACKWARD, LOW);
  analogWrite(RIGHT_MOTOR_ENABLE, 0);
}

void lookLeft() {
  myServo.write(180);
  delay(500);
}

void lookRight() {
  myServo.write(0);
  delay(500);
}

