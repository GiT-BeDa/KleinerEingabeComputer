# KEC rev. C3: package contents

As of 2026-12-29. Checksums: `SHA256SUMS` (verify with `sha256sum -c SHA256SUMS`).

## Status

- Board: DRC 0 errors, 0 unconnected items, 0 parity deviations (KiCad 9, details in `docs/pruefbericht.md`, German).
- Ready to order prototypes **only if the three values above are 0** and the rotations have been checked in the JLC preview.
- Five prototypes were delivered on 28 December 2026, the first one is running with one PC.
- Voltages and currents have not been measured with instruments yet; see `docs/inbetriebnahme.md` for the test plan.

## Files

| File | Size | SHA256 (start) | Purpose | Status |
|---|---|---|---|---|
| `doku/ansicht_oben.png` | 481,215 B | `0c8c068d561a` | 3D views | rendered |
| `doku/ansicht_unten.png` | 391,140 B | `048701291146` | 3D views | rendered |
| `doku/bestueckung_oben.pdf` | 255,262 B | `c9a6de972ae4` | assembly drawing | exported |
| `doku/kec.step` | 101,256 B | `5efea5d19284` | 3D model | exported |
| `doku/kupfer_oben.pdf` | 352,935 B | `9b9540d5fc55` | copper layers as PDF | exported |
| `doku/kupfer_unten.pdf` | 204,502 B | `2b1e0de29d3c` | copper layers as PDF | exported |
| `doku/schaltplan.pdf` | 828,767 B | `0e89d3f053ce` | schematic | ERC checked |
| `fertigung/bom_jlc.csv` | 2,562 B | `3b04e2c6f2d0` | parts list in JLC format (LCSC numbers) | generated from the design source |
| `fertigung/cpl_jlc.csv` | 4,264 B | `f447cb5310c4` | placement data (pick & place) | rotations checked in the JLC placement view on 18 December 2026 |
| `fertigung/drehlagen_pruefliste.md` | 4,845 B | `ae9f50d0ae12` | rotation checklist (German) | generated |
| `fertigung/gerber/deskhop-c-B_Cu.gbl` | 282,347 B | `83b6395a8d6a` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-B_Mask.gbs` | 1,591 B | `8cf926f02359` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-B_Paste.gbp` | 452 B | `d07e1980f701` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-B_Silkscreen.gbo` | 7,241 B | `3dc0bdec821e` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-Edge_Cuts.gm1` | 606 B | `087552f22dee` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-F_Cu.gtl` | 655,858 B | `42b0f2861db0` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-F_Mask.gts` | 20,105 B | `495524bea1ed` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-F_Paste.gtp` | 18,727 B | `db6f5258f366` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-F_Silkscreen.gto` | 99,577 B | `e8cf224546c4` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-NPTH-drl_map.gbr` | 40,019 B | `6ff16dcd978b` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-NPTH.drl` | 476 B | `611593ad774e` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-PTH-drl_map.gbr` | 85,836 B | `f87b9ff7225f` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-PTH.drl` | 6,813 B | `f1a81c890bf9` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber/deskhop-c-job.gbrjob` | 2,700 B | `8fb3b11d1687` | single Gerber/Excellon/drill map files | exported |
| `fertigung/gerber_jlc.zip` | 278,097 B | `705091f60465` | Gerber + drill data for JLCPCB (upload) | exported from KiCad, DRC see test report |
| `firmware/kec.bin` | 262,144 B | `f5d6300362b7` | firmware images (UF2/BIN/ELF) | compiled, running on one prototype with one PC |
| `firmware/kec.elf` | 391,996 B | `d4577bf0c3bb` | firmware images (UF2/BIN/ELF) | compiled, running on one prototype with one PC |
| `firmware/kec.uf2` | 524,288 B | `10b79c168890` | firmware images (UF2/BIN/ELF) | compiled, running on one prototype with one PC |
