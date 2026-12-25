# Ni Lab Needle Actuator

This snapshot generates a sinusoidal electrical command for an L298N-driven speaker actuator. Two potentiometers set frequency and command amplitude; a 16×2 parallel LCD and Serial output show the settings.

## Hardware and dependencies

- ESP32-compatible board with the GPIOs below; exact board model and package version remain to be confirmed.
- Arduino ESP32 board package with the pin-based `ledcAttach` / `ledcWrite` APIs used by the sketch.
- LiquidCrystal library, parallel 16×2 LCD, L298N driver, speaker actuator, and two control potentiometers.

| Connection | GPIO |
| --- | --- |
| Frequency potentiometer | 33 |
| Amplitude potentiometer | 25 |
| L298N IN1 / IN2 / ENA | 19 / 5 / 21 |
| LCD RS / E / D4 / D5 / D6 / D7 | 15 / 13 / 23 / 16 / 17 / 4 |

## Behavior and limits

- Configured frequency command: 0.10–10 Hz; amplitude command: 0–100%, with a small zero deadband.
- PWM carrier: 20 kHz, 8-bit resolution. Serial baud rate: 115200.
- The amplitude percentage is an electrical command, not a calibrated needle displacement.
- This snapshot has no displacement feedback or current/temperature measurement. Hardware performance depends on the assembled mechanism and driver.

## Open the sketch

Open `Ni_Lab_Linear_Actuator_Code.ino` in Arduino IDE. If prompted, allow the IDE to move it into a matching `Ni_Lab_Linear_Actuator_Code/` sketch folder. Select the actual connected board and port, install the listed libraries, and verify the GPIO map and attached electronics before uploading.

The `.ino` file is preserved byte-for-byte from David John's supplied sketch. It has been read and statically reviewed for this repository, but this snapshot has not been compiled or hardware-tested during repository preparation. Exact board and dependency versions are not pinned because they were not supplied.

## Project resources

- [CAD in Onshape](https://cad.onshape.com/documents/db2e0505a74b4150d30fb831/w/9158d8cc4774d4ccb530a550/e/1f45d9d46bb27528f181d85b)
- [Engineering portfolio repository](https://github.com/ReallyBigShoe/engineering-portfolio)

## License

No license has been selected for this snapshot. Public visibility does not itself grant a reuse license.
