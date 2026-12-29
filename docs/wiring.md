# Wiring

![Schematic](schematic.svg)

| From | To |
|---|---|
| Left leg servo signal (orange/yellow) | Nano D2 |
| Right leg servo signal | Nano D3 |
| Left foot servo signal | Nano D4 |
| Right foot servo signal | Nano D5 |
| All servo red wires | Battery pack + |
| All servo brown/black wires | Battery pack - and Nano GND |
| HC-SR04 VCC | Nano 5V |
| HC-SR04 TRIG | Nano D8 |
| HC-SR04 ECHO | Nano D9 |
| HC-SR04 GND | GND |
| Buzzer + | Nano D13 |
| Buzzer - | GND |

Notes from my build:

- USB alone is not enough for 4 servos. My board restarted.
- That is why the code moves one servo at a time.
- If you use a Nano I/O shield, signal/V/G rows make plugging easier,
  but servo power should still come from the battery pack, not USB.
- Check servo wire colours on your servos before plugging in.

## About the .epro file

I do not have an EasyEDA project for this build, so there is no `.epro`
file yet. This SVG + table is the schematic for now.

To make a real `.epro`: open EasyEDA, place Arduino Nano, 4 servos,
HC-SR04, buzzer and battery, connect them exactly as the table above,
then export the project and put it in this `docs/` folder.
Do not upload an empty or fake `.epro` file.
