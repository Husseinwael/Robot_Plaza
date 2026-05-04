#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include "config.h"

extern float dist_Back;
extern float dist_Right;
extern float dist_Left;

void Sensors_Init();

float Read_Distance(int trigPin, int echoPin);
float Read_Distance_Avg(int trigPin, int echoPin);
void  Read_All_Sensors();

#endif
