# CAD

The body is Otto DIY, not my own design.

- Original model: https://www.printables.com/model/31955-otto-diy-build-your-own-robot
- Files page: https://www.printables.com/model/31955-otto-diy-build-your-own-robot/files
- Licence: CC BY-SA. Credit HP Robots Otto / Otto DIY makers and keep
  the same licence when sharing the CAD files.

On the Printables files page there is `OttoDIY v129 f3z`, the Fusion 360
source file, and `Otto DIY CAD STEP`. Download the `.f3z` from there and
put it in `CAD/SOURCE/` before shipping, so reviewers get the real source.
I cannot include a `.f3d`/`.f3z` I did not download from the source page.

## Put the existing repo files here

Move these files already in the repo (do not rename them):

- `OttoDIYBodyV11_Booster square switch.stl` -> `CAD/STL/`
- `OttoDIYFootLV13.stl` -> `CAD/STL/`
- `OttoDIYFootRV13.stl` -> `CAD/STL/`
- `OttoDIYHeadV13_NanoSHIELD.stl` -> `CAD/STL/`
- `OttoDIYLegV13.stl` -> `CAD/STL/` (print 2 legs)
- `Otto DIY CAD STEP.step` -> `CAD/STEP/`
- `otto-diy-build-your-own-robot-print_files.zip` -> delete it, the STL
  files are already in `CAD/STL/`, a zip inside the repo only confuses.

Print note: Otto says the full set uses about 100 g PLA, 0.2 mm layer
height. Print Legion cost is in `BOM.csv`.
