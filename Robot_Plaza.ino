#include <Servo.h>
#include <Wire.h>

#include "config.h"
#include "motor_control.h"
#include "arm_control.h"
#include "sensors.h"
#include "gyro.h"
#include "manual_mode.h"
#include "autonomous_mode.h"

bool autoMode = false;

void setup() {
  BT.begin(9600);
  Serial.begin(9600);

  pinMode(Motor_Forward_Right,  OUTPUT);
  pinMode(Motor_Forward_Left,   OUTPUT);
  pinMode(Motor_Backward_Right, OUTPUT);
  pinMode(Motor_Backward_Left,  OUTPUT);

  pinMode(motor_ARM_Open,  OUTPUT);
  pinMode(motor_ARM_close, OUTPUT);

  pinMode(Trig_Back,  OUTPUT);
  pinMode(Trig_Right, OUTPUT);
  pinMode(Trig_Left,  OUTPUT);
  pinMode(Echo_Back,  INPUT);
  pinMode(Echo_Right, INPUT);
  pinMode(Echo_Left,  INPUT);

  Move_Stop();
  ARM_Motor_Stop();
  ARM_Init();

  Wire.begin();
  Gyro_Init();

  // Serial.println("Calibrating...");
  Calibrate_Gyro();
  // Serial.println("Ready!");

  Sensors_Init();
}

void loop() {
  if (BT.available()) {
    char cmd = BT.read();
    Serial.println(cmd);

    if (cmd == 'Q') {
      autoMode = false;
      Move_Stop();
      ARM_Motor_Stop();
      return;
    }

    if (cmd == 'Z') {
      autoMode = true;
      autoState = MOVING_FORWARD;
      return;
    }

    if (!autoMode) {
      Handle_Manual_Command(cmd);
    }
  }

  if (autoMode) {
    Read_All_Sensors();
    Auto_Drive();
  }
}
