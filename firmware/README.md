# Firmware

Move your existing sketch here and rename it:

`Esp-Pro-Code.ino` -> `firmware/WalkingBot/WalkingBot.ino`

It is Arduino Nano code, not ESP code, so the old name confuses reviewers.

Before shipping again, open the sketch and:

1. Delete comments you did not write or do not understand.
2. Write short comments in your own words for: pin numbers, why only one
   servo moves at a time, trim values, and `INVERT_WALK_DIR`.
3. Keep the values you tested on your robot (amps, wait time, trims).
4. Upload it once more and test `W`, `S`, `STOP`, `H`, `D` on the robot.
5. In the main README, say honestly what AI helped with.

Do not ship code you cannot explain. The reviewer asked for this directly.
