# Enclosure — Version 2 (TFT 1.8")

🇮🇩 [Versi Bahasa Indonesia](../id/ENCLOSURE.md) · [← Back to README](../../README.md)

![Enclosure render](../images/enclosure_render.png)

A small 3D-printed box for the 1.8" TFT + EC11 module and an ESP32-DevKitC 38-pin: **88 × 52 × 50 mm** (the knob adds 14 mm at the front). Three printed parts, all printable **without supports**, about **60 g** of filament.

## Files

| File | Use |
|---|---|
| [`enclosure/Green_ESP32SDR_enclosure_print.3mf`](../../enclosure/Green_ESP32SDR_enclosure_print.3mf) | All three parts laid out on the bed with their print settings. Open it in PrusaSlicer, Bambu Studio or OrcaSlicer. |
| [`enclosure/stl/`](../../enclosure/stl/) | One STL per part, already turned onto the face that goes on the bed. |
| [`enclosure/step/`](../../enclosure/step/) | STEP files to edit in Fusion 360, FreeCAD, Onshape and so on, plus the whole assembly with the modules. |

| Part | STL | Bed side |
|---|---|---|
| Shell (front, top, bottom, sides) | `Green_ESP32SDR_shell.stl` | front face down |
| Back plate (holds the ESP32) | `Green_ESP32SDR_back_plate.stl` | outer face down |
| K0 button cap | `Green_ESP32SDR_k0_button_cap.stl` | flange down |

## Print settings

- PLA or PETG, 0.4 mm nozzle, 0.2 mm layers
- Shell: 3 walls, 20 % infill. Back plate: 3 walls, 25 %. Button cap: 3 walls, 100 %.
- No supports, no brim needed. The front edge has a 1 mm chamfer against elephant's foot.

## Hardware

- 4 × M3 × 8 self-tapping screws, pan head (display module to the front bosses)
- 4 × M3 × 8 self-tapping screws, countersunk (side walls into the back plate posts)
- 4 × rubber bumpers 12 × 3.5 mm
- Optional: PJ-392 3.5 mm panel jack (M6 bush) and a PCM5102A DAC module

## Assembly

1. **K0 cap:** from the inside, push the orange cap through its hole in the front panel. The flange stays inside.
2. **Display module:** put it into the shell from the back: display into the window, encoder bushing through the round hole, the K0 switch right behind the cap. Fix it with 4 × M3 × 8 pan-head screws into the bosses. Tighten gently: the bosses are plastic.
3. **ESP32:** slide the board into the two rails of the back plate from the right, components facing forward (away from the plate), USB socket at the right end, until it reaches the stop at the left.
4. **Wiring:** follow the [TFT wiring](BUILD_TFT18.md). There is only about 9 mm between the ESP32 pins and the back plate, so **solder the wires to the ESP32 pins**: Dupont plugs are too tall for this box. On the display module side there is room for Dupont plugs.
5. **Audio:** the box has no speaker grille. Use a **PCM5102A** DAC: stick it inside the left half with double-sided tape and wire its L / G / R pads to a PJ-392 jack in the hole of the back plate. If you use a MAX98357A instead, connect only a passive speaker to that jack, and keep both jack contacts away from GND.
6. **Close:** push the back plate into the rear opening (corner posts inside) and fix it with 4 × M3 × 8 countersunk screws through the side holes.
7. Stick the 4 rubber feet under the box. The USB cable plugs in on the right side.

## Check these sizes before printing

The model was made from the module's drawing (PCB 79 × 43 mm, mounting holes 73 × 38 mm) and typical part heights. Measure your module and change the STEP if needed:

| Size in the model | Value |
|---|---|
| Mounting hole spacing | 73 × 38 mm |
| EC11 body height above the PCB | 6.5 mm |
| Display (backlight + glass) above the PCB | 4 mm |
| K0 switch height above the PCB | 5 mm |
| ESP32-DevKitC board | 54.4 × 27.9 mm |

The enclosure is designed for the ESP32-DevKitC 38-pin. A DevKit V1 30-pin board is shorter and may sit loose in the rails.
