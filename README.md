# Bluetooth-Controlled RC Car (Arduino UNO + HC-05)

A four-wheel RC car driven from a smartphone over Bluetooth. An **HC-05** module receives single-character commands from a phone app; an **Arduino UNO** decodes them and drives four DC motors through an **L293D motor driver shield**.

![Arduino](https://img.shields.io/badge/Arduino_UNO-00878F?style=flat&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=cplusplus&logoColor=white)
![Bluetooth](https://img.shields.io/badge/Bluetooth_HC--05-0082FC?style=flat&logo=bluetooth&logoColor=white)

Circuit diagram: [RC car via bluetooth control Diagram.pdf](RC%20car%20via%20bluetooth%20control%20Diagram.pdf)

## How it works

```
Phone app ──Bluetooth──> HC-05 ──UART 9600──> Arduino UNO (pins 10/11, SoftwareSerial) ──> L293D shield ──> 4 DC motors
```

## Hardware

| Part | Detail |
|---|---|
| Controller | Arduino UNO |
| Motor driver | L293D motor driver shield (Adafruit Motor Shield v1 compatible, `AFMotor` library) |
| Bluetooth | HC-05, 9600 baud |
| Motors | 4 x DC gear motor on shield ports M1-M4 |
| Power | 6-9 V battery pack with an on/off switch |

### Wiring

| HC-05 | Arduino UNO | Note |
|---|---|---|
| VCC | 5V | |
| GND | GND | |
| TXD | pin 10 (SoftwareSerial RX) | |
| RXD | pin 11 (SoftwareSerial TX) | HC-05 RX is 3.3 V logic: use a 1 k / 2 k divider |

Motors: M1, M2 on one side and M3, M4 on the other (see the turn logic below).

## Commands

Any Bluetooth serial controller app that sends single characters works.

| Character | Action |
|---|---|
| `F` | forward (all four motors forward) |
| `B` | backward (all four motors backward) |
| `L` | left (M1, M2 forward; M3, M4 coast) |
| `R` | right (M3, M4 forward; M1, M2 coast) |
| `S` | stop |
| anything else | stop (safe default) |

All motors run at full speed (`setSpeed(255)`). Each received character is echoed on the USB serial monitor (9600 baud) for debugging.

## Build and upload

1. Install the **Adafruit Motor Shield library (v1, `AFMotor`)** from the Arduino Library Manager. `SoftwareSerial` is built in.
2. Open [`bluetooth_rc_car.ino`](bluetooth_rc_car.ino), select **Arduino UNO**, upload.
3. Pair the phone with the HC-05 (default PIN usually `1234`), connect from the app and send the commands.

## Known limitation

On the L293D shield, **pin 11 is also the PWM pin of motor M1**. The sketch uses pin 11 as SoftwareSerial TX. It works because the sketch never transmits to the HC-05 and all motors run at full speed, but speed control on M1 or sending data back to the phone would conflict. For a cleaner design, move the HC-05 to free pins such as A0/A1.

## Possible extensions

PWM speed control (after freeing pin 11), obstacle avoidance with an ultrasonic sensor, a camera, or Wi-Fi control with an ESP32.

## License

[MIT](LICENSE) (c) 2026 Pawan Singh.
