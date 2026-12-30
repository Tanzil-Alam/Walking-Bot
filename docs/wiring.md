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

## Schematic file

There is no EasyEDA project for this build. The SVG drawing and the table above are the schematic.
