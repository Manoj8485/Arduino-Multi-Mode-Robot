# Arduino-Based Multi-Mode Robot

An Arduino UNO-based robotic vehicle featuring three operating modes: Manual Control, Obstacle Avoidance and Object Following.

## Project Overview

This project demonstrates a multi-mode robotic vehicle developed using Arduino UNO, an ultrasonic distance sensor, an IR remote receiver, a servo motor and an L298N motor driver.

The robot can be controlled manually using an IR remote, navigate around obstacles autonomously and follow an object based on measured distance.

## Operating Modes

### 1. Manual Control Mode
- Controls the robot using an IR remote.
- Supports forward, backward, left, right and stop commands.
- Uses an IR receiver to receive remote signals.

### 2. Obstacle Avoidance Mode
- Detects obstacles using an ultrasonic sensor.
- Stops when an obstacle is detected within the configured distance.
- Uses a servo motor to scan different directions.
- Compares measured distances to select a direction.

### 3. Object Following Mode
- Measures the distance between the robot and an object using an ultrasonic sensor.
- Moves forward when the object is within the configured following range.
- Stops or moves backward when the object gets too close.
- Stops when no object is detected within the supported range.

## Hardware Components

- Arduino UNO (ATmega328P)
- L298N Motor Driver
- HC-SR04 Ultrasonic Sensor
- IR Remote Control
- IR Receiver Module
- Servo Motor
- Four DC Gear Motors
- Robot Chassis
- Battery and connecting wires

## Software and Libraries

- Arduino IDE
- C/C++ (Arduino Programming)
- IRremote Library (legacy API compatible version)
- Servo Library

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| Ultrasonic Echo | A0 |
| Ultrasonic Trigger | A1 |
| Motor Driver ENA | 6 |
| Motor Driver ENB | 5 |
| Motor Driver IN1 | 7 |
| Motor Driver IN2 | 8 |
| Motor Driver IN3 | 9 |
| Motor Driver IN4 | 10 |
| IR Receiver | 13 |
| Servo Motor | 12 |

## How to Run

1. Install Arduino IDE.
2. Install a compatible IRremote library version and the Servo library.
3. Connect the components according to the pin configuration.
4. Open `Multi_Mode_Robot.ino` in Arduino IDE.
5. Select Arduino UNO as the board.
6. Select the correct COM port.
7. Upload the program to Arduino UNO.
8. Use the IR remote to select and operate the different modes.

## IR Remote Controls

| Button | Function |
|---|---|
| 2 | Forward |
| 4 | Left |
| 6 | Right |
| 8 | Backward |
| 5 | Stop |
| CH1 | Manual Control Mode |
| CH2 | Obstacle Avoidance Mode |
| CH3 | Object Following Mode |

## Key Learning Outcomes

- Arduino-based embedded programming
- Sensor interfacing and distance measurement
- IR remote communication
- Servo motor control
- DC motor control using L298N
- Autonomous robotic movement
- Hardware assembly and integration
- Hardware and software debugging

## Author

**Manoj Antram Mane**

Electronics & Telecommunication Engineering Graduate

GitHub: https://github.com/Manoj8485

LinkedIn: https://linkedin.com/in/manojmane84
