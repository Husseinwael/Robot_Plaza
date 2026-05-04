#include "sensors.h"

float dist_Back  = 100.0;
float dist_Right = 100.0;
float dist_Left  = 100.0;

static unsigned long lastSensorTime = 0;
static int           sensorStep     = 0;

void Sensors_Init() {
  dist_Back  = Read_Distance(Trig_Back,  Echo_Back);
  dist_Right = Read_Distance(Trig_Right, Echo_Right);
  dist_Left  = Read_Distance(Trig_Left,  Echo_Left);
  lastSensorTime = millis();
}

// Returns distance in cm. Returns 300.0 if no echo is received within PULSE_TIMEOUT_US.
float Read_Distance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, PULSE_TIMEOUT_US);
  if (duration == 0) return 300.0;

  return duration * 0.0343 / 2.0;
}

// Returns the average of 3 readings with 10 ms between each sample.
float Read_Distance_Avg(int trigPin, int echoPin) {
  float total = 0;
  for (int i = 0; i < 3; i++) {
    total += Read_Distance(trigPin, echoPin);
    delay(10);
  }
  return total / 3.0;
}

// Reads one ultrasonic sensor per call to keep the main loop responsive.
void Read_All_Sensors() {
  if (millis() - lastSensorTime < SENSOR_INTERVAL) return;
  lastSensorTime = millis();

  switch (sensorStep) {
    case 0:
      dist_Back = Read_Distance(Trig_Back, Echo_Back);
      sensorStep = 1;
      break;

    case 1:
      dist_Right = Read_Distance(Trig_Right, Echo_Right);
      sensorStep = 2;
      break;

    default:
      dist_Left = Read_Distance(Trig_Left, Echo_Left);
      sensorStep = 0;
      break;
  }
}
