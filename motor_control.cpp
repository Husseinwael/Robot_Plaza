#include "motor_control.h"

void Move_Forward() {
  digitalWrite(Motor_Forward_Right,  HIGH);
  digitalWrite(Motor_Forward_Left,   LOW);
  digitalWrite(Motor_Backward_Right, HIGH);
  digitalWrite(Motor_Backward_Left,  LOW);
}

void Move_Backward() {
  digitalWrite(Motor_Forward_Right,  LOW);
  digitalWrite(Motor_Forward_Left,   HIGH);
  digitalWrite(Motor_Backward_Right, LOW);
  digitalWrite(Motor_Backward_Left,  HIGH);
}

void Move_Left() {
  digitalWrite(Motor_Forward_Right,  LOW);
  digitalWrite(Motor_Forward_Left,   HIGH);
  digitalWrite(Motor_Backward_Right, HIGH);
  digitalWrite(Motor_Backward_Left,  LOW);
}

void Move_Right() {
  digitalWrite(Motor_Forward_Right,  HIGH);
  digitalWrite(Motor_Forward_Left,   LOW);
  digitalWrite(Motor_Backward_Right, LOW);
  digitalWrite(Motor_Backward_Left,  HIGH);
}

void Move_Stop() {
  digitalWrite(Motor_Forward_Right,  LOW);
  digitalWrite(Motor_Forward_Left,   LOW);
  digitalWrite(Motor_Backward_Right, LOW);
  digitalWrite(Motor_Backward_Left,  LOW);
}

void Move_Forward_Auto() {
  digitalWrite(Motor_Forward_Right,  LOW);
  analogWrite (Motor_Forward_Left,   AUTO_SPEED);
  digitalWrite(Motor_Backward_Right, LOW);
  analogWrite (Motor_Backward_Left,  AUTO_SPEED);
}

void Move_Left_Auto() {
  analogWrite (Motor_Forward_Right,  AUTO_SPEED_R_L);
  digitalWrite(Motor_Forward_Left,   LOW);
  digitalWrite(Motor_Backward_Right, LOW);
  analogWrite (Motor_Backward_Left,  AUTO_SPEED_R_L);
}

void Move_Right_Auto() {
  digitalWrite(Motor_Forward_Right,  LOW);
  analogWrite (Motor_Forward_Left,   AUTO_SPEED_R_L);
  analogWrite (Motor_Backward_Right, AUTO_SPEED_R_L);
  digitalWrite(Motor_Backward_Left,  LOW);
}
