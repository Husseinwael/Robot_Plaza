#include "manual_mode.h"
#include "motor_control.h"
#include "arm_control.h"

void Handle_Manual_Command(char cmd) {
  switch (cmd) {
    case 'F': Move_Forward();    break;
    case 'B': Move_Backward();   break;
    case 'R': Move_Right();      break;
    case 'L': Move_Left();       break;
    case 'S': Move_Stop();       break;
    case 'U': ARM_Servo_Up();    break;
    case 'D': ARM_Servo_Down();  break;
    case 'O': ARM_Motor_Open();  break;
    case 'C': ARM_Motor_Close(); break;
    case 'T': ARM_Motor_Stop();  break;
  }
}
