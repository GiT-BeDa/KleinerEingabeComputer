# KEC case with snap-fit lid (not printed yet)

> **Test version.** Checked in the CAD model only. The proven version with two screws is in the [parent folder](../LIESMICH.md).

![Lid with keyboard and mouse symbols](vorschau_deckel_oben.png)

## Print these files

All three STL files are already in print orientation, no supports needed.

1. **[`clip_probe.stl`](clip_probe.stl) first:** two small parts with a single clip. Press them together. The clip should lock and come
   loose again with a small flat screwdriver.
2. **[`wanne.stl`](wanne.stl)** (tray) and **[`deckel.stl`](deckel.stl)** (lid, labels facing down) if the test piece works.

| Setting | Value |
|---|---|
| Material | PETG recommended: flexes better and withstands more heat than PLA |
| Layer height | 0.2 mm |
| Perimeters | 3 |
| Infill | 20 % |

## Assembly

1. Place the board on the two pins in the tray, with the USB-C ports on the side marked "PC A" and "PC B".
2. Press the lid on until all four clips lock. No screws and no glue.
3. To open, push a small flat screwdriver from below into the slot under a clip and pry the clip outwards. Do both clips on one side first.

![Lid from inside with the four clips](vorschau_deckel_innen.png)
![Tray with the two pins](vorschau_wanne.png)

## If the clip does not fit

Change these values in `kec-gehaeuse-clip.scad`:

| Problem | Value |
|---|---|
| does not lock | increase `CLIP_LUFT_Z` (0.15) |
| too tight | increase `CLIP_LUFT` (0.1) or reduce `CLIP_HAKEN` (0.7) |
| comes loose too easily | increase `CLIP_HAKEN` |

Outer size 64.8 × 58.8 × 20.8 mm and all port cutouts are the same as in the screwed version.
