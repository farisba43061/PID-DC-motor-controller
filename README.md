# PID DC Motor Controller

**Arduino-based closed-loop angular position control using a DC geared motor, an L298N motor driver, and a quadrature encoder.**

This project explores how to turn an ordinary DC motor into a **servo-like positioning system**. Instead of commanding the motor to run for a fixed time, the Arduino reads the encoder, calculates the output-shaft position, and adjusts the motor drive toward a requested angle.

> **Project status:** Working experimental prototype. Encoder feedback and angular commands are implemented, but smoothness, repeatability, and physical angle accuracy are still being validated.

## Project demonstration

**🎥 Demo video:** Coming soon. Replace this sentence with a link to your project demonstration.

> **Replace the URL above** with your YouTube, Google Drive, or other shareable video link. If you want a clickable video thumbnail later, upload an image to the repository and replace this section with:
>
> ```md
> [![Watch the demo](assets/demo-thumbnail.jpg)](https://your-video-link-here)
> ```

<!-- Optional: add a photo of the completed setup here after uploading it. -->
<!-- ![Completed project](assets/project-photo.jpg) -->

## Objectives

- Move the output shaft to a user-selected angle using **encoder feedback**.
- Compare the requested and measured positions in a **closed-loop controller**.
- Calibrate the encoder, motor speed, and braking behavior experimentally.
- Test **proportional (P), integral (I), and derivative (D)** control.
- Study the trade-off among positioning accuracy, response time, and smoothness.

## Hardware

| Component | Role |
|---|---|
| Arduino UNO | Reads encoder signals and executes calibration and control code |
| DC geared motor with quadrature encoder | Rotational actuator and motion feedback |
| L298N motor driver | Controls the motor's drive direction and PWM |
| External **12 V, 2 A** DC supply | Supplies power to the motor driver |
| USB cable | Programs and powers the Arduino UNO |
| Jumper wires and common ground | Electrical connections |
| Electronics housing / mounting components | Physical support and cable organization |
| SolidWorks angle reference | Helps visually compare the shaft's physical angle with its reported position |

## Wiring diagram

![Arduino UNO, L298N, DC motor and quadrature encoder wiring](Electronics_Wiring_Diagram.svg)

> The SVG is an editable file stored separately as `Electronics_Wiring_Diagram.svg`. Keep it in the **same folder as this README** for the image to render on GitHub.

### Pin connections

| From | To |
|---|---|
| Arduino **D9 (PWM)** | L298N **ENA** |
| Arduino **D7** | L298N **IN1** |
| Arduino **D8** | L298N **IN2** |
| Arduino **D2** | Encoder **A** |
| Arduino **D3** | Encoder **B** |
| Arduino **5 V** | Encoder **VCC**, *only if the encoder is compatible with 5 V* |
| Arduino **GND** | Encoder GND and L298N GND (common ground) |
| L298N **OUT1 / OUT2** | Two motor terminals |
| External supply **+12 V / GND** | L298N motor power input / GND |

**Important:** Remove the L298N **ENA jumper** when using Arduino PWM on D9. Do not connect 12 V to the Arduino's 5 V pin. Confirm the actual encoder voltage requirements and L298N power-terminal labels before wiring. With this setup, the UNO is powered by USB and the motor by the external supply.

## How the system works

1. The Arduino receives a requested angle through the Serial Monitor.
2. The encoder produces two digital signals, **A** and **B**, as the motor rotates.
3. By observing the order of their transitions, the Arduino tracks **direction** and **signed position counts**.
4. The controller compares actual position with target position and changes the L298N motor drive.
5. The motor brakes near the target. The program reports the final measured position and any remaining error.

This is **closed-loop position control** because the motor's measured position is continuously fed back to the Arduino.

## Encoder calibration

The encoder is read using **4× quadrature decoding**: both rising and falling edges on both A and B are counted. A complete A/B electrical cycle can contribute four counts.

For a measured output-shaft CPR:

$$
\text{Degrees per count} = \frac{360^\circ}{\mathrm{CPR}}
$$

An initial measurement of approximately **1,040 counts for one output-shaft revolution** suggests:

$$
\frac{360^\circ}{1040} \approx 0.346^\circ \text{ per count}
$$

This **1,040 CPR value is provisional**. One calibration showed `Count 4X = 1040`, `Count 1X = 253`, and `Invalid transitions = 0`. Since 253 × 4 differs from 1,040, repeat the calibration over multiple precisely marked output-shaft turns and check for missed edges or measurement differences. Do not treat the calculated resolution as proven physical positioning accuracy.

The PID sketch currently uses a **90° reference position**. After setting the stationary shaft to that reference and sending `z`:

$$
\theta_{\text{actual}} = 90^\circ + \frac{N}{\mathrm{CPR}}\,360^\circ
$$

where **N** is the signed encoder count since the reference was set. Because this is an *incremental* encoder, it does not remember absolute position when the system is powered off.

### Calibration program

File: [`Motor_Calibration.ino`](Motor_Calibration.ino)

The calibration sketch has **no PID**. It allows direct measurement of:

- 4× and 1× encoder counts and invalid transitions;
- output-shaft counts per revolution;
- motor response to short PWM pulses in each direction;
- average encoder speed in counts per second;
- net movement after electrical braking begins.

Calibration Serial Monitor settings: **115200 baud**, **New Line**.

| Command | Function |
|---|---|
| `z` | Reset encoder counts |
| `p` | Display encoder readings |
| `c 1` | Calculate CPR after one measured output-shaft revolution |
| `c 3` | Calculate CPR after three measured output-shaft revolutions |
| `v 130` | Set PWM to 130 (range: 100–150) |
| `f 40` | Run forward for up to 40 ms |
| `b 40` | Run backward for up to 40 ms |
| `s` | Stop / brake |

**Example test procedure:** Mark the gearbox output shaft, reset counts using `z`, turn it exactly three complete revolutions in one direction, and send `c 3`. If the gear train cannot be turned by hand, don't force it; use carefully controlled powered pulses in an unobstructed setup.

## PID position controller

File: [`PID_DC_Motor_Controller.ino`](PID_DC_Motor_Controller.ino)

The Arduino implements a discrete position controller using encoder counts and an estimate of encoder velocity. Its control calculation is:

$$
 u = K_p e + K_i\!\int e\,dt - K_d v
$$

where:

- **e** = target count − measured count;
- **v** = measured encoder velocity (counts/s);
- **Kp** reacts to the present position error;
- **Ki** accumulates a persistent error over time;
- **Kd** damps movement based on measured velocity.

The controller also implements PWM limits, braking conditions, a target-count tolerance, and timeout / position safety checks. It is an experimental controller, not a guarantee of smooth or precise servo performance.

### Current starting settings

| Parameter | Value | Notes |
|---|---:|---|
| Encoder CPR | **1,040** | Provisional, subject to recalibration |
| Kp | **0.25** | Experimental starting value |
| Ki | **0.000** | Disabled until P and D are adequately tuned |
| Kd | **0.075** | Experimental starting value |
| Minimum drive PWM | **120** | 8-bit PWM value (0–255 overall range) |
| Maximum drive PWM | **130** | Conservative test upper limit |
| Position tolerance | **±2 counts** | About ±0.69° at 1,040 CPR, based on encoder counts |
| Control interval | **5 ms** | Nominal loop update interval |

The gains are **not universal motor constants**. They were selected through experimental tuning, and the measured encoder CPR affects their numerical scale.

### Serial Monitor commands

PID Serial Monitor settings: **115200 baud**, **New Line**.

| Command | Function |
|---|---|
| `z` | Set current stationary output position to **90°** |
| `120`, `180`, `270`, etc. | Request an angle between 0° and 360° |
| `p` | Print position, error, speed, PWM, and PID settings |
| `kp 0.25` | Change proportional gain |
| `ki 0.005` | Experiment with a small integral gain |
| `kd 0.075` | Change derivative gain |
| `min 120` | Change minimum drive PWM |
| `max 130` | Change maximum drive PWM |
| `s` | Stop / clear a fault after motion has stopped |
| `help` | Show available commands |

**Suggested first test:** With the motor unloaded and the shaft aligned to the 90° reference, enter `z`, then request `120`. Check `Target`, `Actual`, `Error`, and `State` before testing larger moves.

## Experimental observations

These are **recorded observations from different versions of the code**, not a single repeated accuracy study.

| Test / configuration | Measurement | Interpretation |
|---|---|---|
| Earlier 4× PID test, **CPR = 1,048** | Target 270°, reported actual **270.34°** | **0.34° encoder-reported error** in that trial |
| Earlier PID trial | Target 180°, reported actual **179.31°** | **0.69° encoder-reported error** in that trial |
| Earlier PID trial | Target 360°, reported actual **362.06°** | **2.06° encoder-reported error** in that trial |
| Motor pulse test, PWM **130** | 40 ms drive, **16 counts** during drive | Average approximately **400 counts/s** |
| Same PWM 130 pulse test | **19 additional net counts** after braking began | Approx. **6.58°** using provisional 1,040 CPR |
| Later PID/braking experiment | Target 270°, reported actual **295.27°** | Large overshoot; controller entered **FAULT** |

The best recorded *single* encoder-reported error was small, but accuracy has **not** yet been independently measured against a physical angle instrument or established across repeated trials. Some controller revisions exhibited significant overshoot. Therefore, further validation is required before quoting a guaranteed angular accuracy.

## Challenges and lessons learned

- **Speed versus precision:** At high motor speed, the shaft can travel several encoder counts before braking takes effect.
- **Friction and gearbox backlash:** Low PWM may not start the motor, while higher PWM can cause overshoot.
- **Smoothness versus correction:** Step-and-correct positioning may be accurate but visibly jerky; continuous drive is smoother but requires better speed and stopping control.
- **Encoder calibration:** The true counts per *gearbox output-shaft* revolution must be checked carefully.
- **USB communication:** An Arduino UNO clone with CH340 required a compatible Windows driver to fix `cannot set com-state` upload errors.

## CAD and mechanical design

The project includes an electronics-housing folder and a SolidWorks angle reference used to inspect the motor's position visually.

- `electronics housing/` — electronics housing / mechanical files already in the repository.
- `Motor_Angle_Reference.SLDPRT` — proposed filename for the SolidWorks angular reference part (add when ready).

<!-- Add photos of the assembled hardware or SolidWorks screenshots here. -->
<!-- ![Mechanical assembly](assets/mechanical-assembly.jpg) -->

## Project files

```text
PID-DC-motor-controller/
├── Motor_Calibration.ino
├── PID_DC_Motor_Controller.ino
├── Electronics_Wiring_Diagram.svg
├── electronics housing/
│   └── (existing CAD files)
└── README.md
```

The file tree above shows the intended arrangement after uploading this README and the SVG wiring diagram. The angle reference CAD file and demo media can be added later.

## Planned improvements

- Verify CPR over several full output-shaft revolutions and both directions.
- Repeat position tests from consistent starting angles to evaluate **repeatability**.
- Quantify overshoot, stopping distance, and settling time across PWM values and loads.
- Tune PID systematically and compare it with the non-PID step-and-correct method.
- Improve mechanical mounting, wiring organization, and speed control if required.
- Add a video demonstration and physical-angle validation results.

## Safety notes

- Disconnect the external motor supply when changing wiring or uploading sketches.
- Perform early tests **unloaded and clear of mechanical stops**.
- Keep Arduino, encoder, and L298N grounds common; do not connect the motor's +12 V supply to Arduino 5 V.
- The L298N can become hot during operation or frequent electrical braking. Allow cooling and check its electrical limits.
- Software limits and `s` commands do not replace a physical power disconnect or suitable hardware safeguards.

## Author

**Faris Bahussain**  
Mechanical Engineering Student  
King Abdulaziz University

---

*Documentation and firmware are experimental and may be updated as calibration and control testing continue.*
