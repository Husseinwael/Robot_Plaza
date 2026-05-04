#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>
#include "config.h"

void Move_Forward();
void Move_Backward();
void Move_Left();
void Move_Right();
void Move_Stop();

void Move_Forward_Auto();
void Move_Left_Auto();
void Move_Right_Auto();

#endif
