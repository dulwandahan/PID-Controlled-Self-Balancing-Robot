# PID-Controlled Self-Balancing Robot

**ESP32 · MPU6050 · TB6612FNG · PID Control · MATLAB/Simulink**  
**IE3034 — Control Systems Engineering | SLIIT | Year 3, Semester 1**

A two-wheeled inverted-pendulum robot developed to investigate **feedback stabilization** using inertial measurements, embedded motor control, and dynamic-system modelling. The project combines a physical ESP32-based prototype with MATLAB and Simulink analyses.

> **Evidence note:** The graphs and performance numbers cited here come from **simulation**, not calibrated measurements from the physical robot. Original firmware and editable MATLAB/Simulink source files have not been supplied in this repository.

## System overview

![Original balance-control signal-flow diagram](assets/control-architecture.svg)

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

The project includes a real assembled two-wheel robot with an acrylic frame, mounted electronics, battery and geared motors. **The original photograph and demonstration video are preserved in the accompanying media upload package.** They will be shown here after they are added to the repository.

The uploaded media are documentation of the physical build. A static photograph alone is not proof of a particular stability metric.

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

These figures **must not be interpreted as verified physical robot performance**. The simulation image files are in the separate media package.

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

The project report contains original control diagrams, an inverted-pendulum free-body illustration, a control-algorithm flowchart and MATLAB/Simulink figures. The complete project photo and video, along with selected plots, are available in the prepared media upload package. Those files are **not yet hosted in this repository**; the README deliberately avoids broken image links.

The original Arduino/ESP32 firmware, MATLAB `.m` scripts and Simulink `.slx` models have not been supplied. They should be added only when the authentic source files become available.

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
