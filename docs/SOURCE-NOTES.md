# Source notes and reproduction status

**Source:** IE3034 Group 04 PID Controlled Self-Balancing Robot assignment report (79 pages) and original physical robot photograph and demonstration video supplied separately.

## Evidence interpretation
- The physical robot was constructed with two wheels, a frame, battery, controller and motors.
- The report describes ESP32, MPU6050, TB6612FNG and two DC geared motors.
- PID / LQR settling times and overshoot figures in the report are from MATLAB/Simulink **simulation**.
- A photograph or demonstration video does not independently establish quantitative real-world closed-loop performance.
- The user-provided ESP32 Arduino sketch has now been published under `firmware/SelfBalancingRobot/SelfBalancingRobot.ino`. Editable MATLAB/Simulink projects have not been provided.
- The standalone dashboard HTML is included in `dashboard/`, but the current firmware does not support Wi-Fi or the HTTP endpoints expected by that dashboard.
- The report's parameters and scales should not be treated as verified hardware firmware gains.
- Original full academic report is intentionally not publicly posted due to student identifiers and multi-author content.
- The photograph is intended for the README hero **once only**, not duplicated in later sections.

## Pending media
`media/robot-prototype.webp` and `media/robot-demonstration.mp4` are now uploaded, along with report-derived diagrams in `assets/` and plots in `simulation/`.

## Credit
J. A. P. D. Dahan, U. S. T. Perera, N. K. B. A. G. A. I. Narasinghe and S. K. T. H. Thilakarathne — IE3034 Group 04.
