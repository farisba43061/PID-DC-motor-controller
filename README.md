# PID DC Motor Controller

An Arduino-based project that uses **PID control and a quadrature encoder** to turn a regular DC motor into a position-controlled motor, similar to a servo motor.

## Project Overview

The goal of this project is to control the **angular position of a DC motor**.

Instead of simply rotating forward or backward, the motor can move to a specific angle, such as 90°, 180°, or 270°.

The Arduino uses an encoder to measure the motor's position and a PID controller to reduce positioning errors.

## Hardware Components

- Arduino UNO
- L298N Motor Driver
- DC Geared Motor with Quadrature Encoder
- 12V Power Supply
- Jumper Wires
- 3D-Printed Electronics Housing

## Electronics Connection

![Electronics Wiring Diagram](Electronics_Wiring_Diagram.svg)

**Arduino connections:**

| Component | Arduino Pin |
|---|---|
| L298N ENA | D9 (PWM) |
| L298N IN1 | D7 |
| L298N IN2 | D8 |
| Encoder A | D2 |
| Encoder B | D3 |
| Encoder VCC | 5V (if compatible) |
| Ground | Common GND |

The motor is powered through the L298N using an external 12V supply.

## How It Works

1. The user enters a target angle through the Arduino Serial Monitor.
2. The encoder measures the motor's current position.
3. The Arduino calculates the difference between the target and actual angles.
4. The PID controller adjusts motor power and direction.
5. The motor moves toward the target while the encoder continuously provides feedback.

**PID Control:**

- **Kp:** Responds to the current position error.
- **Ki:** Corrects errors that remain over time.
- **Kd:** Helps reduce overshooting by responding to motor speed.

## Calibration and Results

The encoder uses **4× quadrature decoding**, meaning the Arduino counts rising and falling edges from both encoder channels.

A calibration test recorded approximately **1,040 counts per output-shaft revolution**, corresponding to about **0.346° per count**, assuming exactly one full revolution.

Example PID settings tested:

| Parameter | Value |
|---|---|
| Kp | 0.25 |
| Ki | 0 |
| Kd | 0.075 |
| PWM Range | 120–130 |

**Best recorded positioning result:**

| Target | Actual | Error |
|---|---|---|
| 270° | 270.34° | 0.34° |

This result was obtained using an earlier 1,048 CPR setting. It represents encoder-reported accuracy, not independently verified physical accuracy.

## Project Demonstration

🎥 **[Watch the Project Video](VIDEO_URL_HERE)**

*Replace VIDEO_URL_HERE with the demonstration video link.*

## Project Files

- `Motor_Calibration.ino` — Measures encoder counts, motor speed, and braking behavior.
- `PID_DC_Motor_Controller.ino` — Controls the motor's angular position using PID.
- `electronics housing/` — Electronics housing design files.
- `Electronics_Wiring_Diagram.svg` — Wiring diagram.

## How to Use

1. Connect the components according to the wiring diagram.
2. Upload the PID code using Arduino IDE.
3. Open Serial Monitor at **115200 baud**.
4. Set the stationary shaft at 90° and enter `z` to establish the reference.
5. Enter an angle between 0° and 360° to control the motor.

## Future Improvements

- Improve movement smoothness and positioning accuracy.
- Further optimize PID parameters.
- Improve motor braking and speed control.
- Test the system under different mechanical loads.

## Author

**Faris Bahussain**  
Mechanical Engineering Student  
King Abdulaziz University
