#include "arm_control.h"
#include <Servo.h>
#include "config.h"

static Servo ARM_Servo_1;
static Servo ARM_Servo_2;
static int servoAngle = SERVO_START_ANGLE;

void ARM_Init() {
  ARM_Servo_1.attach(servo_pin_1);
  ARM_Servo_2.attach(servo_pin_2);

  servoAngle = SERVO_START_ANGLE;
  ARM_Servo_1.write(servoAngle);
  ARM_Servo_2.write(180 - servoAngle);
}

void ARM_Motor_Open() {
  analogWrite (motor_ARM_Open,  150);
  digitalWrite(motor_ARM_close, LOW);
}

void ARM_Motor_Close() {
  digitalWrite(motor_ARM_Open,  LOW);
  analogWrite (motor_ARM_close, 150);
}

void ARM_Motor_Stop() {
  digitalWrite(motor_ARM_Open,  LOW);
  digitalWrite(motor_ARM_close, LOW);
}

void ARM_Servo_Up() {
  if (servoAngle < SERVO_MAX_ANGLE) {
    servoAngle += 3;
  }

  ARM_Servo_1.write(servoAngle);
  ARM_Servo_2.write(180 - servoAngle);

  BT.print("Servo: ");
  BT.println(servoAngle);
}

void ARM_Servo_Down() {
  if (servoAngle > SERVO_MIN_ANGLE) {
    servoAngle -= 3;
  }

  ARM_Servo_1.write(servoAngle);
  ARM_Servo_2.write(180 - servoAngle);

  BT.print("Servo: ");
  BT.println(servoAngle);
}
