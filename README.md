# PID-Controlled Self-Balancing Robot

**ESP32 · MPU6050 · TB6612FNG · PID Control · MATLAB/Simulink**  
**IE3034 — Control Systems Engineering | SLIIT | Year 3, Semester 1**

A two-wheeled inverted-pendulum robot developed to investigate **feedback stabilization** using inertial measurements, embedded motor control, and dynamic-system modelling. The project combines a physical ESP32-based prototype with MATLAB and Simulink analyses.

> **Evidence note:** The graphs and performance numbers cited here come from **simulation**, not calibrated measurements from the physical robot. The original ESP32 firmware is now included; editable MATLAB/Simulink source files have not been supplied.

## Original robot prototype

![Original assembled ESP32 two-wheel self-balancing robot](https://raw.githubusercontent.com/dulwandahan/PID-Controlled-Self-Balancing-Robot/main/media/robot-prototype.webp)

*Actual two-wheel robot with acrylic frame, electronics and geared motors.*

## System overview

![Original balance-control signal-flow diagram](https://raw.githubusercontent.com/dulwandahan/PID-Controlled-Self-Balancing-Robot/main/assets/control-architecture.svg)

The robot uses the **MPU6050** to measure acceleration and angular velocity. The **ESP32** processes these measurements, estimates body tilt and computes corrective motor commands. The **TB6612FNG** dual H-bridge drives two geared DC motors to respond to disturbances.

| Component | Purpose |
| --- | --- |
| ESP32 | Sensor acquisition, controller logic, PWM generation and monitoring |
| MPU6050 | Gyroscope/accelerometer measurements for tilt estimation |
| TB6612FNG | Dual-motor direction and PWM control |
| Two geared DC motors | Corrective wheel movement |
| Two-wheel chassis | Physical inverted-pendulum platform |
| MATLAB / Simulink | System modelling, response analysis and controller comparisons |

## Original physical prototype

The project includes a real assembled two-wheel robot with an acrylic frame, mounted electronics, battery and geared motors.

**[▶ Watch the original robot demonstration video](media/robot-demonstration.mp4)**

The uploaded media are documentation of the physical build. A static photograph alone is not proof of a particular stability metric.

## Source code and dashboard

- **[ESP32 balancing firmware (Arduino sketch)](firmware/SelfBalancingRobot/SelfBalancingRobot.ino)** — automatic startup, MPU6050 Gyro Y processing, PID, TB6612FNG PWM and fall shutdown. Targets ESP32 Arduino Core 3.x.
- **[Standalone HTML monitoring dashboard](dashboard/SelfBalancingRobot_Dashboard_Updated.html)** — UI for telemetry graphs and tuning in a separate Wi-Fi/API-capable firmware variant.

**Important compatibility note:** The included `.ino` sketch explicitly uses **no Wi-Fi or HTTP server**. It does **not** implement the dashboard's `/data`, `/start`, `/stop`, `/calibrate`, `/zero`, `/toggleDirection` or `/settings` endpoints. Accordingly, the dashboard is preserved as a separate interface artifact; it **cannot control or monitor this sketch as supplied**. Do not infer that the pair is an integrated working Wi-Fi system.

The gyro-only angle estimate accumulates drift, and `gyroScale = 0.50` modifies the physical angle estimate. The controller should be tested with the wheels raised initially and a reliable power disconnect available.

## Control theory

The tilt-control error is defined as:

```text
error = target_tilt - measured_tilt
PID  = Kp * error + Ki * integral(error) + Kd * derivative(error)
```

The report investigates a two-wheel inverted-pendulum representation, including linear state-space and nonlinear modelling. It discusses open-loop instability, PID feedback response, derivative-gain sensitivity and LQR comparison in simulation.

### Simulation results (not hardware benchmarks)

The original IE3034 report documents a simulated open-loop response from a 5° initial tilt and closed-loop PID/LQR comparisons. The selected **model/simulation** PID gains are **Kp = 12**, **Ki = 1.5**, and **Kd = 0.6** in the report's own scaling.

| Metric | PID simulation | LQR simulation |
| --- | ---: | ---: |
| Rise time | 0.151 s | 0.142 s |
| Settling time | 0.193 s | 0.827 s |
| Overshoot | 0.012° | 0.956° |
| Steady-state tilt error | 0.005° | 0.193° |
| Position drift at 3 s | 0.122 m | 0.003 m |

These figures **must not be interpreted as verified physical robot performance**. The simulation figures are included directly in this repository.

## Report-documented connections

| Signal | ESP32 GPIO |
| --- | --- |
| MPU6050 SDA / SCL | 21 / 22 |
| TB6612FNG STBY | 13 |
| Motor A AIN1 / AIN2 / PWMA | 32 / 33 / 14 |
| Motor B BIN1 / BIN2 / PWMB | 26 / 27 / 25 |

Actual wiring, axis orientation, PWM scale and motor direction must be checked against the original firmware before reproducing the build.

## Engineering challenges

- Suppressing sensor noise and gyro drift during tilt estimation.
- Tuning the PID controller to limit oscillation and overshoot.
- Overcoming motor deadband and mismatched motor responses.
- Managing startup and excessive-tilt conditions.
- Understanding discrepancies between mathematical simulation and practical hardware behaviour.

## Project evidence and available sources

The report-derived control diagrams and MATLAB/Simulink figures have been uploaded alongside the original project photo and video. Each illustration is shown only once in this README. The links below are to actual repository files.

### Mechanical model

![Inverted-pendulum physical model](https://raw.githubusercontent.com/dulwandahan/PID-Controlled-Self-Balancing-Robot/main/assets/inverted-pendulum-model.png)

### Simulation: open-loop instability

![Open-loop tilt response](https://raw.githubusercontent.com/dulwandahan/PID-Controlled-Self-Balancing-Robot/main/simulation/open-loop-response.png)

### Simulation: closed-loop PID vs LQR

![Closed-loop response](https://raw.githubusercontent.com/dulwandahan/PID-Controlled-Self-Balancing-Robot/main/simulation/closed-loop-pid-lqr.png)

### Simulation: derivative-gain tuning

![Derivative-gain comparison](https://raw.githubusercontent.com/dulwandahan/PID-Controlled-Self-Balancing-Robot/main/simulation/derivative-gain-comparison.png)

### Embedded control flow

![Balancing firmware control flowchart](https://raw.githubusercontent.com/dulwandahan/PID-Controlled-Self-Balancing-Robot/main/assets/control-algorithm-flowchart.png)

The original Arduino/ESP32 firmware is now available in `firmware/`. MATLAB `.m` scripts and Simulink `.slx` models have not been supplied; those should only be added when authentic source files become available.

See [project source and verification notes](docs/SOURCE-NOTES.md).

## Contributors

**IE3034 Group 04 · Sri Lanka Institute of Information Technology**

- J. A. P. D. Dahan
- U. S. T. Perera
- N. K. B. A. G. A. I. Narasinghe
- S. K. T. H. Thilakarathne

Group credit is shared; exact individual contributions have not been independently established.

## Topics

`Embedded Systems` · `PID Control` · `Inverted Pendulum` · `ESP32` · `MPU6050` · `Motor Control` · `MATLAB` · `Simulink` · `Robotics`
