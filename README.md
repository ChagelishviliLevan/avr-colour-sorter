# AVR Colour Sorter

An 8 MHz ATmega328PB reads a TCS230 colour sensor and controls two servos. The prototype firmware compares red and blue pulse widths to classify objects as red, pink, blue, or unknown. It reports the raw readings and classification over UART at 9600 baud.

## Demo videos

### Colour sorter in action

The prototype sends red, pink, and blue balls into separate bins.

https://github.com/user-attachments/assets/f563e82f-54d3-40b1-a6eb-6fdb0075ac0c

### Sensor bench test

The serial monitor shows how the readings change as the sensor is moved between coloured targets.

https://github.com/user-attachments/assets/5b35e22d-26e3-4a10-999e-54e96e4dce45

## Signal flow

```mermaid
flowchart LR
    Sensor["TCS230 colour sensor"] -->|Output pulse width| MCU["ATmega328PB"]
    MCU -->|Filter and scaling pins| Sensor
    MCU -->|50 Hz PWM| Servo1["Servo 1"]
    MCU -->|50 Hz PWM| Servo2["Servo 2"]
```

The firmware samples all three colour channels. It sets servo 1 to an angle based on the classification, then cycles servo 2 for a recognised colour.

| Signal | ATmega328PB pin |
| --- | --- |
| TCS230 scaling and filter select, S0–S3 | PD4–PD7 |
| TCS230 output | PB0 |
| Servo 1 PWM | PB1 / OC1A |
| Servo 2 PWM | PB2 / OC1B |
| UART transmit | PD1 / TXD0 |

## Build the sorter firmware

Open the `ColourSensor` solution in Microchip Studio 7. The project was configured for the ATmega328PB with `ATmega_DFP` version `1.7.374`. Build the `Debug` configuration and use a target clock of 8 MHz. [Studio solution](Code/ColourSensor/ColourSensor.atsln) · [C source](Code/ColourSensor/ColourSensor/main.c) · [Device-pack documentation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/ides/x/projects/packs/dfp-distribution/)

The classification thresholds are specific to the prototype. Take sample readings with the intended sensor placement and lighting before tuning them. A missing pulse currently returns zero and can affect the classification.

## Servo bench test

The included Proteus project uses a separate ATmega328P test firmware to drive a servo on PB2. The test alternates between 90° and 180° every two seconds. Open `servo_control.pdsprj` with its companion folder in place so Proteus can load the existing HEX image. [Proteus project](Servo/servo_control.pdsprj) · [Studio solution](Servo/servo_control/servo_control.atsln) · [Test source](Servo/servo_control/servo_control/main.c) · [Simulation HEX](Servo/servo_control/servo_control/Debug/servo_control.hex)

## References

- TAOS TCS230 programmable colour light-to-frequency converter. [Datasheet](https://www.mouser.com/datasheet/2/588/cs230-e33-1214740.pdf)
- Rui Santos's Arduino sketch for checking TCS230/TCS3200 readings on the bench. [Random Nerd Tutorials](https://randomnerdtutorials.com/arduino-color-sensor-tcs230-tcs3200/)
