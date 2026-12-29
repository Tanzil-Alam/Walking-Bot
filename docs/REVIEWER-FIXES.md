# Fixes after review

Reviewer asked for:

1. BOM links for every part + Print Legion cost per kg
   -> Done in `BOM.csv`. Print Legion is $50/kg, Otto set is about
      100 g, so about $5 + shipping.
2. Schematic, maybe .epro
   -> `docs/schematic.svg` + `docs/wiring.md`. No EasyEDA project exists
      yet, so no .epro. Steps to make one are in wiring.md.
3. Do not AI-generate README and firmware
   -> README rewritten short and simple. Still needs my own edits.
      Firmware: see `firmware/README.md`. I must comment it myself.
4. 3D source files (.f3d / Onshape)
   -> Body is Otto DIY from Printables. Source `.f3z` is on the files
      page, see `CAD/README.md`. Download it into `CAD/SOURCE/`.
5. Organise repo with CAD/STL/STEP folders
   -> `CAD/STL/`, `CAD/STEP/`, `CAD/SOURCE/`, `firmware/`, `docs/`.
      Move the STL/STEP files as listed in `CAD/README.md`.

Still to confirm before shipping again:

- [ ] Buzzer type in BOM matches my build
- [ ] Battery type in BOM matches my build
- [ ] Nano shield: used or not? Fix BOM row + total
- [ ] Downloaded OttoDIY v129 .f3z into CAD/SOURCE/
- [ ] Moved STL/STEP files, deleted print_files.zip and old root files
- [ ] Renamed sketch to firmware/WalkingBot/WalkingBot.ino
- [ ] Edited README + code comments in my own words
- [ ] Tested robot again after upload
