<img width="1400" height="790" alt="Electronics_Wiring_Diagram" src="https://github.com/user-attachments/assets/993819ed-8a14-43a1-a188-bd44543db357" /># PID DC Motor Controller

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
![Uploading Ele<svg xmlns="http://www.w3.org/2000/svg" width="1400" height="790" viewBox="0 0 1400 790" role="img" aria-labelledby="title desc">
 <title id="title">Arduino UNO, L298N, DC motor and quadrature encoder wiring</title>
 <desc id="desc">Arduino D9 connects to L298N ENA, D7 to IN1, D8 to IN2; encoder A to D2, encoder B to D3, encoder VCC to Arduino 5V. All grounds shared. External 12V supply powers the L298N; L298N OUT1 and OUT2 connect to DC motor.</desc>
 <defs>
  <style>
   .bg{fill:#0b1220}.heading{font:700 31px Arial,sans-serif;fill:#f8fafc}.sub{font:17px Arial,sans-serif;fill:#cbd5e1}
   .panel{fill:#172235;stroke:#547192;stroke-width:2;rx:15}.panel-title{font:700 23px Arial,sans-serif;fill:#f8fafc}.detail{font:15px Arial,sans-serif;fill:#9db4cb}
   .pin{font:600 16px Consolas,monospace;fill:#e5e7eb}.right-pin{text-anchor:end}.wire{stroke-width:4;fill:none;stroke-linejoin:round;stroke-linecap:round}
   .signal{stroke:#4ade80}.encoder-wire{stroke:#38bdf8}.positive{stroke:#fb7185}.ground{stroke:#fbbf24}.motor-wire{stroke:#c084fc}
   .dot{fill:#fbbf24}.note-box{fill:#1c2b3c;stroke:#34485a;rx:9}.note{font:16px Arial,sans-serif;fill:#cbd5e1}.chip{font:14px Arial,sans-serif;fill:#e2e8f0}
  </style>
 </defs>
 <rect class="bg" width="1400" height="790"/>
 <text class="heading" x="65" y="55">DC Motor Position Controller — Wiring Diagram</text>
 <text class="sub" x="65" y="87">Arduino UNO · L298N · DC geared motor with quadrature encoder · 12 V external supply</text>

 <!-- Boards -->
 <rect class="panel" x="65" y="125" width="325" height="510"/>
 <text class="panel-title" x="94" y="167">Arduino UNO</text>
 <text class="detail" x="94" y="192">USB-powered controller</text>
 <g class="pin">
 <text x="345" y="255" class="right-pin">D9 (PWM)</text>
 <text x="345" y="300" class="right-pin">D7</text>
 <text x="345" y="345" class="right-pin">D8</text>
 <text x="345" y="432" class="right-pin">D2</text>
 <text x="345" y="477" class="right-pin">D3</text>
 <text x="345" y="522" class="right-pin">5V</text>
 <text x="345" y="583" class="right-pin">GND</text>
 </g>
 <g class="detail" text-anchor="start">
  <text x="95" y="255">PWM output</text><text x="95" y="300">Motor direction</text><text x="95" y="345">Motor direction</text>
  <text x="95" y="432">Encoder A input</text><text x="95" y="477">Encoder B input</text>
  <text x="95" y="522">Encoder supply*</text><text x="95" y="583">Common ground</text>
 </g>

 <rect class="panel" x="610" y="140" width="310" height="235"/>
 <text class="panel-title" x="634" y="180">L298N motor driver</text>
 <g class="pin"><text x="635" y="255">ENA</text><text x="635" y="300">IN1</text><text x="635" y="345">IN2</text>
 <text x="898" y="255" text-anchor="end">OUT1</text><text x="898" y="300" text-anchor="end">OUT2</text></g>
 <text class="chip" x="770" y="345">12 V / GND below</text>

 <rect class="panel" x="610" y="410" width="310" height="225"/>
 <text class="panel-title" x="634" y="450">Quadrature encoder</text>
 <text class="detail" x="634" y="472">Mechanically coupled to motor</text>
 <g class="pin"><text x="635" y="515">A</text><text x="635" y="552">B</text><text x="635" y="589">VCC</text><text x="635" y="625">GND</text></g>

 <rect class="panel" x="1090" y="165" width="255" height="160"/>
 <text class="panel-title" x="1121" y="204">DC geared motor</text>
 <text class="detail" x="1121" y="230">Motor terminals</text>
 <g class="pin"><text x="1121" y="263">M+</text><text x="1121" y="308">M−</text></g>

 <rect class="panel" x="1090" y="460" width="255" height="165"/>
 <text class="panel-title" x="1121" y="500">12 V DC adapter</text>
 <text class="detail" x="1121" y="524">Motor power supply</text>
 <g class="pin"><text x="1121" y="558">+12 V</text><text x="1121" y="604">GND (−)</text></g>

 <!-- Control wires (same y levels at Arduino and L298N) -->
 <path class="wire signal" d="M390 249 H610"/>
 <path class="wire signal" d="M390 294 H610"/>
 <path class="wire signal" d="M390 339 H610"/>
 <!-- Encoder A, B & VCC: route in between boxes, left port at desired row -->
 <path class="wire encoder-wire" d="M390 426 H498 V509 H610"/>
 <path class="wire encoder-wire" d="M390 471 H520 V546 H610"/>
 <path class="wire positive" d="M390 516 H540 V583 H610"/>
 <!-- motor -->
 <path class="wire motor-wire" d="M920 249 H1090"/>
 <path class="wire motor-wire" d="M920 294 H1090"/>

 <!-- Ground bus: Arduino, encoder, driver, adapter -->
 <path class="wire ground" d="M390 577 H455 V680 H1003 V597 H1090"/>
 <path class="wire ground" d="M610 619 H570 V680"/>
 <path class="wire ground" d="M780 375 V398 H990 V680"/>
 <circle class="dot" cx="570" cy="680" r="6"/><circle class="dot" cx="990" cy="680" r="6"/>
 <!-- Driver power via separate 12V wire: routed to top of module to avoid overlap -->
 <path class="wire positive" d="M1090 552 H1030 V119 H850 V140"/>
 <text class="chip" x="858" y="133" text-anchor="middle">+12 V</text>
 <text class="chip" x="794" y="394">GND</text>

 <!-- Notes -->
 <rect class="note-box" x="65" y="710" width="1280" height="58"/>
 <text class="note" x="83" y="734">* Encoder VCC → Arduino 5V only if encoder is 5V-compatible. Remove L298N ENA jumper for D9 PWM control.</text>
 <text class="note" x="83" y="755">Arduino GND, encoder GND, driver GND, and adapter negative share ground. Never connect +12 V to Arduino 5V.</text>
</svg>
ctronics_Wiring_Diagram.svg…]()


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


https://github.com/user-attachments/assets/ac5f4d0e-a4c5-481b-90b0-4559d25b360f



https://github.com/user-attachments/assets/59a3ecb1-079d-4bf5-988e-5c51e071056c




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
