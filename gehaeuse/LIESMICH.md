# KEC case, rev. C3 (3D print)

Two parts: **tray** (`wanne.stl`) and **lid** (`deckel.stl`), source `kec-gehaeuse.scad` (OpenSCAD, all dimensions
are parameters at the top of the file). Outer size 64.8 × 58.8 × 20.8 mm.

> A version with a snap-fit lid instead of screws is in [`clip/`](clip/README.md). It has not been printed yet.

![Lid from above](vorschau_deckel_oben.png)

## What the case takes into account

| Item | Implementation | Basis |
|---|---|---|
| USB-C "PC A"/"PC B" (rear) | cutout 13.0 × 7.0 mm per port, centred on the connector | connector HRO TYPE-C-31-M-12: 8.94 × 3.26 mm; plug body at most 12.35 × 6.5 mm according to the USB-C specification |
| USB-A "Tastatur/Maus" (keyboard/mouse, front) | cutout 17.0 × 9.0 mm per port | connector XKB U231-091N: 14.5 × 7.0 mm, opening 12.5 × 5.7 mm; common plug bodies up to about 16 × 8 mm |
| Plugs go in fully | cutouts are larger than the plug body, which may sink into the wall up to the front of the connector | checked: intersection of plug body and case is empty |
| Board fits | 0.4 mm clearance all around; the board rests on a 1 mm ledge and two posts | checked: intersection of board envelope and case 0 mm³ (contact surfaces only) |
| Height | 12 mm above the board (F0505S converters are 10 mm tall), 4 mm below (solder pins) | LCSC data for C2992398 |
| **LED visible** | light shaft Ø 3.1 mm above D101/D201, from 1.2 mm above the LED through the lid, marked "A"/"B" outside | LEDs near the front edge, viewed from above |
| Labels | "PC A", "PC B", 2 × "Tastatur/Maus", "A"/"B", engraved 0.6 mm into the lid | same as the silkscreen |
| Fastening | 2 × M3 × 10 from below through board holes H301/H302 into the lid (self-tapping, 2.6 mm pilot hole) | holes without copper in the isolation gap: the screws do not bridge the galvanic isolation |

## Printing

- Material PLA or PETG, layer height 0.2 mm, 3 perimeters, 20 % infill.
- **Tray** with its floor on the print bed, **lid** with its top (labels) on the print bed.
  This way neither part needs supports (cutouts are at the top or open upwards).
- LED: the open hole is enough, the red LED is directly visible from above. For a bright dot flush with the
  lid, insert a clear acrylic rod, Ø 3 mm, 12.4 mm long (optional).
- No metal case and no metal parts touching both halves: the shields of the USB connectors
  on side A and side B must not be connected.

## Assembly

1. The first flash also works with the case closed (empty flash starts the USB bootloader by itself), and
   updates use a keyboard shortcut (`docs/inbetriebnahme.md`). Only emergency recovery through the
   BOOT test points TP105/TP205 needs the case open, so do the first flash and the measurements on the
   prototype before fitting it.
2. Place the board in the tray (USB-C to the rear), put the lid on, and fit two M3 × 10 screws from below.
3. Insert a plug into each of the four ports: if it clicks in fully, the cutout fits.

## Status

**First case printed (28 December 2026):** the prototype fits into tray and lid, a USB-C cable at "PC A" and one plug in each
USB-A connector can be inserted, and the LED is visible through the lid (judged from photos). Open: the small lettering
"Tastatur/Maus" filled in during printing and has to become larger or deeper. Typical parameters to adjust in the
SCAD file are `PORTS` (position and size of the cutouts), `SPALT` (clearance around the board), `OBEN`/`UNTEN` (space above/below the board)
and `LICHT_D` (light shaft diameter).
