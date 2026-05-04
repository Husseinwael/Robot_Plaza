#ifndef ARM_CONTROL_H
#define ARM_CONTROL_H

#include <Arduino.h>

void ARM_Init();

void ARM_Motor_Open();
void ARM_Motor_Close();
void ARM_Motor_Stop();

void ARM_Servo_Up();
void ARM_Servo_Down();

#endif
