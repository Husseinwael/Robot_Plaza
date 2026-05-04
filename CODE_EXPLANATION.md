# Robot Plaza — Code Explanation

This document explains the structure and logic of the Robot Plaza Arduino firmware. It is written for anyone reviewing, maintaining, or extending the project.

---

## Project Overview

Robot Plaza is an Arduino Mega 2560 ground robot with two main control modes:

1. **Manual Mode** using Bluetooth commands.
2. **Autonomous Mode** using ultrasonic sensors and MPU6050 gyro-based turns.

The robot also includes a lifting arm driven by two mirrored servo motors and a gripper mechanism driven by an N20 DC motor.

The firmware was refactored from one merged `.ino` file into separate modules without changing the tested robot behavior.

---

## Final File Structure

All files are kept in the same Arduino sketch folder beside `Robot_Plaza.ino`.

```text
Robot_Plaza/
├── Robot_Plaza.ino
├── config.h
├── motor_control.h
├── motor_control.cpp
├── arm_control.h
├── arm_control.cpp
├── sensors.h
├── sensors.cpp
├── gyro.h
├── gyro.cpp
├── manual_mode.h
├── manual_mode.cpp
├── autonomous_mode.h
├── autonomous_mode.cpp
├── README.md
└── CODE_EXPLANATION.md
```

---

## Main Control Flow

```text
setup()
├── Start Bluetooth and Serial communication
├── Configure motor, arm, and ultrasonic pins
├── Stop all motors
├── Initialize the arm servos
├── Initialize the I2C bus
├── Configure the MPU6050
├── Calibrate gyro offset
└── Take initial ultrasonic sensor readings

loop()
├── Read Bluetooth command if available
│   ├── Q: switch to manual mode and stop motors
│   ├── Z: switch to autonomous mode and reset auto state
│   └── Other commands: handled only in manual mode
└── If autonomous mode is active
    ├── Read one ultrasonic sensor according to scheduler
    └── Run autonomous navigation state machine
```

---

## `Robot_Plaza.ino`

This is the main Arduino entry point. It contains only the high-level program flow:

- Communication startup
- Pin configuration
- Module initialization
- Bluetooth mode switching
- Continuous manual/autonomous dispatch

The variable `autoMode` stays in this file because it controls which high-level mode is currently active.

The startup debug messages are kept as comments:

```cpp
// Serial.println("Calibrating...");
// Serial.println("Ready!");
```

They can be enabled again during debugging if needed.

---

## `config.h`

This file contains all project constants:

- Motor pins
- Servo pins
- Arm motor pins
- Ultrasonic sensor pins
- Autonomous speed values
- Obstacle thresholds
- Sensor timing values
- Servo limits
- MPU6050 I2C address
- Autonomous state identifiers

Important values preserved from the original tested code include:

| Constant | Value | Purpose |
|---|---:|---|
| `AUTO_SPEED` | 135 | Autonomous movement speed |
| `AUTO_SPEED_R_L` | 200 | Autonomous turn speed |
| `STOP_DISTANCE` | 15.50 | Obstacle stop threshold |
| `SIDE_ADV_MARGIN` | 7.0 | Side clearance comparison margin |
| `PULSE_TIMEOUT_US` | 30000UL | Ultrasonic timeout |
| `SENSOR_INTERVAL` | 30 | Sensor scheduler interval |
| `TARGET_ANGLE` | 73 | Empirical gyro turn calibration |
| `SERVO_MIN_ANGLE` | 32 | Minimum arm servo angle |
| `SERVO_MAX_ANGLE` | 115 | Maximum arm servo angle |
| `SERVO_START_ANGLE` | 115 | Startup arm position |

---

## Manual Mode Logic

Manual mode is selected by sending `Q` over Bluetooth.

When manual mode is active, the main loop reads a command character from the HC-05 Bluetooth module and passes it to:

```cpp
Handle_Manual_Command(cmd);
```

This function maps commands to the correct movement or arm function.

| Command | Function |
|---|---|
| `F` | `Move_Forward()` |
| `B` | `Move_Backward()` |
| `R` | `Move_Right()` |
| `L` | `Move_Left()` |
| `S` | `Move_Stop()` |
| `U` | `ARM_Servo_Up()` |
| `D` | `ARM_Servo_Down()` |
| `O` | `ARM_Motor_Open()` |
| `C` | `ARM_Motor_Close()` |
| `T` | `ARM_Motor_Stop()` |

In manual operation, the user can rotate the robot 180 degrees and drive it with the front side leading.

---

## Autonomous Mode Logic

Autonomous mode is selected by sending `Z` over Bluetooth.

In the tested physical setup, the robot moves with its rear side leading during autonomous mode. The ultrasonic sensor named `Trig_Back` / `Echo_Back` is mounted on the rear side and acts as the travel-direction sensor in this mode.

Autonomous navigation is handled by `Auto_Drive()` using three states:

```text
MOVING_FORWARD
TURNING_LEFT
TURNING_RIGHT
```

### Autonomous Flow

1. If `dist_Back > STOP_DISTANCE`, the robot continues moving using `Move_Forward_Auto()`.
2. If `dist_Back <= STOP_DISTANCE`, the robot stops.
3. It reads both side sensors using averaged ultrasonic readings.
4. It compares available clearance.
5. It chooses left or right turn based on margins.
6. If both sides are close, it repeats the previous turn direction.
7. After turning, the robot returns to `MOVING_FORWARD`.

The side-sensor mapping is intentionally preserved from the original working code:

```cpp
float distRight = Read_Distance_Avg(Trig_Left,  Echo_Left);
float distLeft  = Read_Distance_Avg(Trig_Right, Echo_Right);
```

This should not be swapped unless the physical robot wiring and orientation are intentionally changed and re-tested.

---

## Gyroscope Turn Calibration

The autonomous turn functions are:

```cpp
Turn_Right_90();
Turn_Left_90();
```

Both functions integrate the MPU6050 Z-axis angular velocity over time:

```text
angle += abs(gyroZ * dt)
```

The turn stops when `angle` reaches `TARGET_ANGLE`.

`TARGET_ANGLE` is set to:

```cpp
#define TARGET_ANGLE 73
```

This value is an empirical calibration value, not a direct geometric angle. During real-world testing, a code value of 73 produced an approximate 90-degree physical turn on the robot.

The difference between the code value and the real movement is caused by factors such as:

- Motor response time
- Surface friction
- Battery voltage
- Robot weight and weight distribution
- Mechanical tolerances
- Rotation speed and stopping coast

Changing this value to 90 would make the robot physically overshoot the intended 90-degree turn on the tested setup.

---

## Motor Control Logic

Motor control is split into two groups.

### Manual Movement

Manual functions use `digitalWrite()` only:

- `Move_Forward()`
- `Move_Backward()`
- `Move_Left()`
- `Move_Right()`
- `Move_Stop()`

These match the original direct Bluetooth control behavior.

### Autonomous Movement

Autonomous functions use PWM through `analogWrite()`:

- `Move_Forward_Auto()`
- `Move_Left_Auto()`
- `Move_Right_Auto()`

This keeps autonomous movement smoother and allows different speed values for driving and turning.

---

## Arm and Gripper Logic

The arm uses two servo motors mounted in mirrored directions.

The first servo receives:

```cpp
servoAngle
```

The second servo receives:

```cpp
180 - servoAngle
```

This keeps both sides of the lifting mechanism synchronized.

`ARM_Init()` attaches both servos and writes the startup position using `SERVO_START_ANGLE` and its mirrored value.

The gripper is controlled by an N20 DC motor:

- `ARM_Motor_Open()` opens the gripper.
- `ARM_Motor_Close()` closes the gripper.
- `ARM_Motor_Stop()` stops the gripper motor.

---

## Sensor Handling

The ultrasonic module contains:

- `Read_Distance()` for one distance reading.
- `Read_Distance_Avg()` for averaged readings.
- `Read_All_Sensors()` for scheduled sensor updates.

`Read_All_Sensors()` reads one sensor per call using a round-robin sequence. This avoids reading all sensors at once every loop iteration and helps keep the main loop responsive.

A timeout reading returns `300.0`, matching the original behavior.

---

## Gyro Handling

The gyro module contains:

- `Gyro_Init()`
- `Calibrate_Gyro()`
- `Read_GyroZ()`

`Calibrate_Gyro()` takes 500 readings while the robot is stationary and stores the average as `gyroZ_offset`.

`Read_GyroZ()` reads MPU6050 register `0x47` and applies the conversion factor preserved from the tested original firmware:

```cpp
return raw / 73.5;
```

This value was preserved to keep the refactored code behavior consistent with the original working robot.

---

## Refactoring Notes

The code was split into modules while preserving the original behavior.

Important behavior-preserving decisions:

- Pin numbers were not changed.
- Bluetooth commands were not changed.
- Motor direction logic was not changed.
- Servo limits were not changed.
- Timing values were not changed.
- `TARGET_ANGLE` remained `73`.
- The original side-sensor mapping in autonomous mode was preserved.
- The original local command behavior was preserved using `cmd` instead of the shadowed global `Data` variable.

The refactor improves readability and GitHub presentation without changing the robot's tested competition behavior.
