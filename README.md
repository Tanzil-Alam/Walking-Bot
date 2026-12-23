# Otto Low-Power Walker - Details

Otto Low-Power Walker is a standalone Arduino bipedal robot firmware built for constrained power supplies without external Otto libraries. It drives four servos sequentially under a strict single-motor attach-and-detach schedule, prints ultrasonic distances over Serial, beeps on proximity, and accepts live calibration commands.

## Get the 3D Model

https://www.printables.com/model/31955-otto-diy-build-your-own-robot

## Features

1. Zero external library dependencies—uses only the built-in `Servo.h` library.
2. Strict one-servo-at-a-time attach/detach scheduler to prevent simultaneous current spikes and brownouts.
3. Auto-start forward walking (`W`) on boot after homing and a startup buzzer tone.
4. Bidirectional walking (`W` forward, `S` backward) with `INVERT_WALK_DIR` and per-servo polarity flags.
5. Per-joint trim offsets (`trimLeftLeg`, `trimRightLeg`, `trimLeftFoot`, `trimRightFoot`) for physical alignment.
6. Live Serial Monitor motor angle control (`L`, `R`, `LF`, `RF`, `ALL <0-180>`).
7. One-command homing (`H`), stop-and-home (`STOP`), and full detach (`OFF`).
8. Continuous HC-SR04 distance reporting with toggleable auto-print (`A`) and single-shot read (`D`).
9. Configurable hand/obstacle proximity beep with cooldown (`OBSTACLE_CM`, `BEEP_COOLDOWN_MS`).
10. Optional `AUTO_STOP_ON_OBSTACLE` toggle so power issues can be isolated from sensor stops.
11. Adjustable stride amplitudes (`LEG_AMP`, `FOOT_AMP`) and travel wait timing (`MOVE_WAIT_MS`).

## Components

- Microcontroller board (Arduino Nano or compatible 5V AVR board)
- 4x micro servos (SG90 or MG90S) for Left Leg, Right Leg, Left Foot, and Right Foot
- 1x HC-SR04 ultrasonic distance sensor
- 1x active or passive buzzer
- Battery pack with common ground (plus USB cable for flashing and Serial Monitor)
- Jumper wires / Otto shield or custom breakout

## Connections

| Component Pin | Board Pin | Notes |
| :--- | :--- | :--- |
| Left Leg Servo Signal | D2 | Attach/detach managed in firmware |
| Right Leg Servo Signal | D3 | Attach/detach managed in firmware |
| Left Foot Servo Signal | D4 | Attach/detach managed in firmware |
| Right Foot Servo Signal | D5 | Attach/detach managed in firmware |
| Ultrasonic TRIG | D8 | 10 us trigger pulse |
| Ultrasonic ECHO | D9 | Echo pulse measured via `pulseIn` |
| Buzzer (+) | D13 | Buzzer (-) to GND |
| Servo VCC / GND | Battery + / GND | Share GND with board; avoid USB-only walking |
| HC-SR04 VCC / GND | 5V / GND | Use 3.3V-safe sensor/divider on 3.3V boards |

## Setup

### Download
1. Clone or download this repository to your local machine.
2. Open the `.ino` sketch in Arduino IDE (with the built-in `Servo` library available).
3. Connect your board over USB, select the proper board and COM port, and upload.
4. Open Serial Monitor at `9600` baud with `Newline` or `Both NL & CR` line endings to verify `DIST:` readings and test `H`, `L`, `R`, `LF`, `RF`, and `OFF`.

### Update
1. Pull the latest changes (`git pull`) or replace the local `.ino` file with the updated release.
2. Re-apply your custom `trim*`, `dir*`, and `INVERT_WALK_DIR` constants if you did not isolate them in a separate header.
3. Re-compile and upload to the board.

## My Idea

The idea started from wanting a working Otto bipedal walk on a tight power budget without getting blocked by library installation issues. By forcing one motor at a time and exposing raw servo angles plus distance logs over Serial, the firmware doubles as both a calibration bench and a low-power walker.

## AI Usage

AI was used to draft and iterate the standalone `Servo.h` gait logic, the single-motor attach/detach manager, Serial command parsing, direction-inversion toggles, and this documentation. All pin mappings, trim values, polarity flips, and hardware power behavior were verified against the physical build.

## Struggles

The hardest part was balancing speed against current limits and servo polarity. Early staggered/detached loops either moved way too slowly because of per-step delays or walked backward due to mirrored horn mounting, requiring careful tuning of `MOVE_WAIT_MS`, stride amplitudes, and per-servo direction signs.

## Demo

youtube.com/shorts/OopO36XcfXs?feature=share
## Image

<img width="715" height="1600" alt="WhatsApp Image 2026-12-22 at 2 49 32 PM" src="https://github.com/user-attachments/assets/7d248fa0-24b2-42a8-9443-5bdff1def587" />

## Thank you

Thanks for reviewing this project—bye, and happy building!
