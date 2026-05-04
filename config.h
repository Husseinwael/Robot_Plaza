#ifndef CONFIG_H
#define CONFIG_H

#define BT Serial1

#define Motor_Forward_Right  3
#define Motor_Forward_Left   2
#define Motor_Backward_Right 4
#define Motor_Backward_Left  5

#define servo_pin_1  8
#define servo_pin_2  9

#define SERVO_MIN_ANGLE    32
#define SERVO_MAX_ANGLE    115
#define SERVO_START_ANGLE  115

#define motor_ARM_Open   6
#define motor_ARM_close  7

#define Trig_Back  25
#define Echo_Back  24
#define Trig_Right 33
#define Echo_Right 32
#define Trig_Left  42
#define Echo_Left  43

#define AUTO_SPEED       135
#define AUTO_SPEED_R_L   200
#define STOP_DISTANCE    15.50
#define SIDE_ADV_MARGIN  7.0
#define PULSE_TIMEOUT_US 30000UL
#define SENSOR_INTERVAL  30

// Empirical calibration: 73 produces an approximate 90-degree physical turn on the tested robot.
#define TARGET_ANGLE    73

#define MOVING_FORWARD 1
#define TURNING_RIGHT  2
#define TURNING_LEFT   3

#define MPU 0x68

#endif
