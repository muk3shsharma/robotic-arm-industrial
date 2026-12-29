# Wiring (reference design: check against your hardware)

| Joint | DC: EN / IN1 / IN2 | DC: pot | Servo signal |
|---|---|---|---|
| Base | 2 / 22 / 23 | A0 | 8 |
| Shoulder | 3 / 24 / 25 | A1 | 9 |
| Elbow | 4 / 26 / 27 | A2 | 10 |
| Wrist pitch | 5 / 28 / 29 | A3 | 11 |
| Wrist roll | 6 / 30 / 31 | A4 | 12 |
| Gripper | 7 / 32 / 33 | A5 | 13 |

Force sensor (both versions): 5V -> FSR -> A6, and A6 -> 10 kOhm -> GND.

- Power motors or servos from a separate supply (12 V for DC motors; servos usually 5-6 V, check the datasheet).
- Connect all grounds together.
- DC version: remove the ENA/ENB jumpers on each L298 module.
- First test one joint at a time with the arm unloaded. In the DC version, if "+" lowers the pot reading, swap that motor's two wires, or the travel limit will not stop it.
