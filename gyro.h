#ifndef GYRO_H
#define GYRO_H

#include <Arduino.h>
#include <Wire.h>
#include "config.h"

extern float gyroZ_offset;

void  Gyro_Init();
void  Calibrate_Gyro();
float Read_GyroZ();

#endif
