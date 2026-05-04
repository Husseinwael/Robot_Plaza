# Robot Plaza

Robot Plaza is an Arduino Mega 2560 competition robot developed by **Hex Team** for the Plaza Competition. The robot combines Bluetooth manual control with an autonomous obstacle-avoidance mode, ultrasonic sensing, MPU6050 gyro-based turns, and a simple servo-driven arm with a DC gripper motor.

**Achievement:** 1st place in the Plaza Competition.

---

## Competition Report

The HEX Team Plaza Competition report is available here:

[View HEX Team Report](competition_data/HEX%20TEAM.pdf)

## Main Features

- Bluetooth manual control using single-character commands through `Serial1`
- Autonomous mode using ultrasonic sensors and MPU6050 gyro feedback
- Empirically calibrated 90-degree physical turns using `TARGET_ANGLE = 73`
- Rear-mounted ultrasonic sensor used as the travel-direction sensor in autonomous mode
- Two mirrored servo motors for arm lifting
- N20 DC motor for gripper open/close control
- L298N motor driver wiring based on the original tested robot setup
- Modular Arduino code split into clear `.h` and `.cpp` files

---

## Hardware Components

| Component | Quantity | Notes |
|---|---:|---|
| Arduino Mega 2560 | 1 | Main controller |
| L298N Motor Driver | 1 or more | Used for DC motor driving based on the project wiring |
| DC Drive Motors | 4 | Chassis movement |
| HC-05 Bluetooth Module | 1 | Connected to `Serial1` |
| HC-SR04 Ultrasonic Sensors | 3 | Back, Right, and Left distance sensing |
| MPU6050 | 1 | I2C gyroscope used for turn control |
| Servo Motors | 2 | Arm lifting; mounted in mirrored directions |
| N20 DC Motor | 1 | Gripper open/close mechanism |

---

## Important Physical Orientation Note

In autonomous mode, the robot moves with the rear side leading. The ultrasonic sensor named `Trig_Back` / `Echo_Back` is physically mounted on the rear side of the robot and acts as the forward/travel-direction sensor during autonomous movement.

In manual mode, the operator can rotate the robot 180 degrees and drive it with the front side leading.

This naming is preserved from the tested competition code to avoid changing behavior.

---

## Pin Assignment

| Function | Pin |
|---|---:|
| Motor Forward Right | 3 |
| Motor Forward Left | 2 |
| Motor Backward Right | 4 |
| Motor Backward Left | 5 |
| Arm Servo 1 | 8 |
| Arm Servo 2 | 9 |
| Arm Motor Open | 6 |
| Arm Motor Close | 7 |
| Ultrasonic Back Trig / Echo | 25 / 24 |
| Ultrasonic Right Trig / Echo | 33 / 32 |
| Ultrasonic Left Trig / Echo | 42 / 43 |
| HC-05 Bluetooth | `Serial1` |
| MPU6050 | I2C |

---

## Project Structure

All code files are placed in the same Arduino sketch folder for straightforward Arduino IDE compatibility.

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

## Software Architecture

| File | Responsibility |
|---|---|
| `Robot_Plaza.ino` | Main Arduino entry point, setup, loop, mode switching |
| `config.h` | Pin definitions, speed values, thresholds, servo limits, state constants |
| `motor_control.*` | Manual and autonomous motor movement functions |
| `arm_control.*` | Arm servo lifting and N20 gripper motor control |
| `sensors.*` | Ultrasonic distance reading and sensor scheduling |
| `gyro.*` | MPU6050 initialization, calibration, and Z-axis reading |
| `manual_mode.*` | Bluetooth command dispatch for manual mode |
| `autonomous_mode.*` | Autonomous navigation state machine and gyro turn routines |

---

## Control Modes

### Manual Mode

Manual mode is selected using the Bluetooth command `Q`. The robot receives single-character commands through the HC-05 module and maps each command to a movement or arm action.

### Autonomous Mode

Autonomous mode is selected using the Bluetooth command `Z`. In this mode, the robot moves with its rear side leading, uses the rear-mounted ultrasonic sensor as the travel-direction sensor, stops when an obstacle is detected within the configured distance, checks both side sensors, and turns based on available clearance.

The left/right side sensor mapping is preserved exactly from the original tested robot code.

---

## Bluetooth Commands

| Command | Action |
|---|---|
| `Q` | Switch to Manual Mode |
| `Z` | Switch to Autonomous Mode |
| `F` | Move Forward |
| `B` | Move Backward |
| `R` | Turn Right |
| `L` | Turn Left |
| `S` | Stop |
| `U` | Arm Servo Up |
| `D` | Arm Servo Down |
| `O` | Gripper Open |
| `C` | Gripper Close |
| `T` | Gripper Motor Stop |

---

## Gyroscope Turn Calibration

The autonomous turn routines use the MPU6050 Z-axis gyro reading to accumulate the robot rotation during a turn. The code stops the turn when the accumulated value reaches:

```cpp
#define TARGET_ANGLE 73
```

This value is not meant to represent a direct physical angle of 73 degrees. It is an empirical calibration value selected through testing. On the real robot, `TARGET_ANGLE = 73` produced an approximate 90-degree physical turn.

The difference between the code value and the physical movement comes from real-world factors such as:

- Motor response time
- Surface friction
- Battery voltage
- Robot weight and weight distribution
- Mechanical tolerances
- Rotation speed and coast after stopping

Do not change `TARGET_ANGLE` from `73` to `90` unless the robot is being re-calibrated for a different mechanical setup or surface.

---

## How to Open and Upload

1. Open the `Robot_Plaza` folder.
2. Open `Robot_Plaza.ino` using Arduino IDE.
3. Select **Arduino Mega 2560** from the board menu.
4. Select the correct COM port.
5. Upload the sketch.
6. Keep the robot stationary during startup while the MPU6050 gyro offset is calibrated.

Built-in Arduino libraries used:

- `Servo`
- `Wire`

No extra third-party libraries are required.

---

## Safety Notes

- Keep the robot lifted or clear of obstacles during first testing after upload.
- Keep the robot stationary during gyro calibration at startup.
- Keep hands away from the drive wheels and gripper motor.
- Verify the L298N wiring and motor power supply before enabling motion.
- Test manual mode before using autonomous mode.
- Battery voltage affects autonomous turning accuracy and may require re-calibration.

---

## Future Improvements

- Add PID control for gyro-based turns.
- Add battery voltage monitoring.
- Add a structured Bluetooth command protocol.
- Add front-side sensing if the robot is rebuilt to move front-first in autonomous mode.
- Add optional debug mode for Serial messages.

---

## Credits

Developed by **Hex Team** for the Plaza Competition.

The project achieved **1st place** in the competition.
