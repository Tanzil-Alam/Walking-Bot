# Walking-Bot

This is my small walking robot. It uses an Arduino Nano, 4 SG90 servos,
an HC-SR04 ultrasonic sensor and a buzzer.

The body is Otto DIY. I did not design the body myself. The model is here:
https://www.printables.com/model/31955-otto-diy-build-your-own-robot

Otto DIY is CC BY-SA. Credit goes to HP Robots Otto / the Otto DIY makers.

## Why I wrote the code like this

My robot was restarting when all servos moved together. The power was not
strong enough. So in my code I move only one servo at a time. I attach it,
move it, then detach it. This is slower, but my robot does not restart.

The robot starts walking when I turn it on. If something comes close to the
ultrasonic sensor, the buzzer beeps.

## Wiring

| Part | Pin |
|---|---|
| Left leg servo signal | D2 |
| Right leg servo signal | D3 |
| Left foot servo signal | D4 |
| Right foot servo signal | D5 |
| HC-SR04 TRIG | D8 |
| HC-SR04 ECHO | D9 |
| Buzzer + | D13 |
| Buzzer - | GND |
| Servo red wires | Battery + |
| Servo brown/black wires | Battery - and Nano GND |
| HC-SR04 VCC | Nano 5V |
| HC-SR04 GND | GND |

See `docs/schematic.svg` for the drawing and `docs/wiring.md` for notes.

Important: do not power 4 servos from USB only. Use the battery pack for
the servos. Battery GND and Nano GND must be connected together.

## Upload the code

1. Open `firmware/WalkingBot/WalkingBot.ino` in Arduino IDE.
2. Select Arduino Nano and the right COM port.
3. Upload.
4. Open Serial Monitor at 9600 baud.

Commands I use for testing:

- `W` walk forward
- `S` walk backward
- `STOP` stop and go to home position
- `H` home position
- `OFF` detach servo
- `D` read distance one time
- `A` turn auto distance print on/off
- `L 90`, `R 90`, `LF 90`, `RF 90` move one servo to an angle

If your robot walks backward when you press `W`, change `INVERT_WALK_DIR`
in the code. If one leg is not straight at 90, change its trim value.

## Parts and cost

See `BOM.csv`. I added a buy link for every part.

For the 3D print, Otto says all parts use about 100 g PLA. Print Legion
charges $50 per kg, so 100 g is about $5. Shipping is extra.
Print Legion page: https://printlegion.hackclub.com/docs/organizers

## Folders

- `firmware/` - Arduino code
- `CAD/STL/` - STL files for printing
- `CAD/STEP/` - STEP file
- `CAD/SOURCE/` - notes about the original CAD source
- `docs/` - schematic and wiring notes
- `BOM.csv` - parts list with links and prices

## Demo

https://youtube.com/shorts/OopO36XcfXs?feature=share

## AI use

I used AI help while fixing problems and writing parts of this project.
I tested the robot myself and changed the values for my build.
<!-- TODO before shipping: edit this section in your own words and say
exactly what AI helped with and what you wrote/tested yourself. -->
