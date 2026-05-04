#include "autonomous_mode.h"
#include "motor_control.h"
#include "sensors.h"
#include "gyro.h"

int autoState   = MOVING_FORWARD;
int lastTurnDir = TURNING_LEFT;

void Auto_Drive() {
  switch (autoState) {
    case MOVING_FORWARD:
      if (dist_Back > STOP_DISTANCE) {
        Move_Forward_Auto();
      } else {
        Move_Stop();
        delay(100);

        float distRight = Read_Distance_Avg(Trig_Left,  Echo_Left);
        float distLeft  = Read_Distance_Avg(Trig_Right, Echo_Right);

        if (distRight >= 250.0) distRight = 0;
        if (distLeft  >= 250.0) distLeft  = 0;

        if (distLeft > distRight + SIDE_ADV_MARGIN + 2) {
          autoState   = TURNING_LEFT;
          lastTurnDir = TURNING_LEFT;
        }
        else if (distRight > distLeft + SIDE_ADV_MARGIN + 5) {
          autoState   = TURNING_RIGHT;
          lastTurnDir = TURNING_RIGHT;
        }
        else {
          autoState = lastTurnDir;
        }
      }
      break;

    case TURNING_LEFT:
      Turn_Left_90();
      autoState = MOVING_FORWARD;
      delay(200);
      break;

    case TURNING_RIGHT:
      Turn_Right_90();
      autoState = MOVING_FORWARD;
      delay(200);
      break;
  }
}

// Empirical turn calibration: TARGET_ANGLE = 73 produces an approximate
// 90-degree physical turn on the tested robot. Do not change it to 90.
void Turn_Right_90() {
  float angle            = 0;
  unsigned long prevTime = micros();

  Move_Right_Auto();

  while (abs(angle) < TARGET_ANGLE) {
    unsigned long currentTime = micros();
    float dt = (currentTime - prevTime) / 1000000.0;
    prevTime = currentTime;

    float gyroZ = Read_GyroZ() - gyroZ_offset;

    if (abs(gyroZ) > 1.0) {
      angle += abs(gyroZ * dt);
    }
  }

  Move_Stop();
  delay(100);
}

void Turn_Left_90() {
  float angle            = 0;
  unsigned long prevTime = micros();

  Move_Left_Auto();

  while (abs(angle) < TARGET_ANGLE) {
    unsigned long currentTime = micros();
    float dt = (currentTime - prevTime) / 1000000.0;
    prevTime = currentTime;

    float gyroZ = Read_GyroZ() - gyroZ_offset;

    if (abs(gyroZ) > 1.0) {
      angle += abs(gyroZ * dt);
    }
  }

  Move_Stop();
  delay(50);
}
