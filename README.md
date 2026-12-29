# Robotic Arm for Industrial Applications

[![DOI](https://img.shields.io/badge/DOI-10.55248%2Fgengpi.6.0525.1769-blue)](https://doi.org/10.55248/gengpi.6.0525.1769) [![License: MIT](https://img.shields.io/badge/License-MIT-green)](LICENSE)

B.Tech final year project (ECE), Babu Banarasi Das Institute of Technology and Management, Lucknow.

A 5-DOF robotic arm with gripper, controlled from a Processing GUI through an Arduino Mega 2560, with potentiometer and force-sensor feedback.

## Repository layout
- `firmware/arm_dc_motor/`: DC gear motors with L298 drivers
- `firmware/arm_servo/`: servo motors
- `gui/arm_gui/`: Processing control panel
- `docs/`: wiring, project report, research paper

> The code here is a reference implementation written after the project from its report. It has not yet been tested on the hardware.

## Run it
1. Wire as in [docs/wiring.md](docs/wiring.md).
2. Upload one firmware sketch with Arduino IDE (board: Mega 2560).
3. Close the Serial Monitor, open `arm_gui.pde` in Processing, set `PORT_INDEX`, and run.

## Serial protocol
`J0+` ... `J5-` moves a joint, `S` stops. The board sends `D,<6 positions>,<force>` every 200 ms.

## Future work
Mobile base, obstacle avoidance, computer vision, inverse kinematics.

## Team
Mukesh Sharma, Nikhil Kumar Yadav, Shiwangi Yadav, Abhay Pratap Singh. Guide: Diwakar Singh, Assistant Professor.

## Publication
M. Sharma et al., "Robotic Arm for Industrial Applications", IJRPR, Vol. 6, Issue 5, pp. 5814-5816, May 2025. DOI: [10.55248/gengpi.6.0525.1769](https://doi.org/10.55248/gengpi.6.0525.1769)

## License
The code is released under the [MIT License](LICENSE). The license does not cover the report or the research paper in `docs/`.
