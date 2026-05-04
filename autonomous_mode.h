#ifndef AUTONOMOUS_MODE_H
#define AUTONOMOUS_MODE_H

#include <Arduino.h>
#include "config.h"

extern int autoState;
extern int lastTurnDir;

void Auto_Drive();
void Turn_Right_90();
void Turn_Left_90();

#endif
