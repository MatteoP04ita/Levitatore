# Hoverino: parts to print

These parts are drawn around the measures of the components in the [bill of materials](../bill-of-materials.md).

| File | Part | Size (mm) | How it prints |
|---|---|---|---|
| `hoverino_base.stl` | Base: plate, blower house with the socket of the tube, supports for the Arduino, the L298N and the panel | 178 × 76 × 104 | Standing, as it is used |
| `hoverino_tube_plug.stl` | Plug of the tube, which carries the distance sensor | 55 × 55 × 32.6 | Upside down, lid on the bed |
| `hoverino_paddle.stl` | Paddle that blinds the sensor | 26 × 94 × 4 | Flat, **in black PLA** |
| `hoverino_cable_clip.stl` | Clip that holds the sensor cable on the tube | 41 × 57 × 6 | Lying; print three or four |
| `hoverino_camera_stand.stl` | Camera stand (Hoverino Q only) | 80 × 100 × 374 | Standing, with a brim |
| `hoverino_camera_rod.stl` | Rod of the camera stand, first part | 181 long | Flat |
| `hoverino_camera_rod_extension.stl` | Rod of the camera stand, second part | 105 long | Flat |

## Printing

- **No supports.** The parts are drawn for a printer that bridges badly: every face that looks down is at least 50° from the horizontal, and holes and nut pockets have a pointed top.
- **One bridge.** The base has a single bridge, 29 mm long and 1.6 mm wide, inside the blower house. Nothing is under it but air, so it may sag a little.
- **Bed.** The base fits a round bed of 200 mm. The camera stand is 374 mm high.
- **Paddle in black.** The sensor works in the infrared, which goes through light plastics.

## Notes on the parts

- **Text.** The name is cut 0.6 mm into the parts, to be filled with paint by hand: «Hoverino Q» and «made by AI-CO @ DIAG» on the socket of the tube, «HOVERINO Q» down the front of the post of the camera stand. Fill the letters with acrylic paint and a fine brush, a few at a time, and wipe the surface at once with a barely damp cloth.
- **Base.** The base is the same for Hoverino and Hoverino Q, the version with the camera and the Arduino UNO Q (see [`../README.md`](../README.md)). It is 76 mm wide: the USB-B socket of an Arduino Uno R3 sticks about 2 mm out of its long side.
- **Hoverino Q only.** The camera stand and the two parts of its rod.
- **Socket and plug.** Both have a bore of 51 mm for a tube of about 50 mm.
- **Tube plug.** It takes the VL53L0X board, screwed across the beam of the lid, or an HC-SR04 ultrasonic module, laid along it with its two transducers through the lid. The firmware reads the VL53L0X only.
- **Cable clip.** It snaps onto the tube from the side and holds a flat cable of four wires. Its inner diameter is 49.8 mm: it follows the outer diameter of the tube, so measure the tube first.
- **Camera rod.** The two parts join with a dovetail. The rod goes under the base, in a channel with a pocket at each end, so the stand can go on either side.
- **Camera stand.** For the InnoMaker U20CAM-9281M. It rests on the table, astride the rod, and the ridges of the rod stop it sliding: lift it and set it down again to change the distance from the tube, in steps of 5 mm.
