# KEC Rev. C3 – Paketinhalt

Stand: 2026-12-29. Prüfsummen: `SHA256SUMS` (prüfen mit `sha256sum -c SHA256SUMS`).

## Status

- Leiterplatte: DRC 0 Fehler, 0 nicht verbundene Elemente, 0 Paritätsabweichungen (KiCad 9, Details `docs/pruefbericht.md`).
- Bestellreife: **Erstmuster-bestellfähig nur, wenn die drei Werte oben 0 sind** und die Drehlagen in der JLC-Vorschau geprüft wurden.
- Gemessen: nichts. Alle Aussagen sind berechnet, simuliert, kompiliert oder geometrisch geprüft.
- Bestellung: fünf Erstmuster Rev. C3 am 11.12.2026 bestellt; Lieferung und Messung stehen aus.

## Dateien

| Datei | Größe | SHA256 (Anfang) | Zweck | Stand |
|---|---|---|---|---|
| `doku/ansicht_oben.png` | 481.215 B | `0c8c068d561a` | 3D-Ansichten | gerendert |
| `doku/ansicht_unten.png` | 391.140 B | `048701291146` | 3D-Ansichten | gerendert |
| `doku/bestueckung_oben.pdf` | 255.262 B | `c9a6de972ae4` | Bestückungsansicht | exportiert |
| `doku/kec.step` | 101.256 B | `5efea5d19284` | 3D-Modell | exportiert |
| `doku/kupfer_oben.pdf` | 352.935 B | `9b9540d5fc55` | Kupferlagen als PDF | exportiert |
| `doku/kupfer_unten.pdf` | 204.502 B | `2b1e0de29d3c` | Kupferlagen als PDF | exportiert |
| `doku/schaltplan.pdf` | 828.767 B | `0e89d3f053ce` | Schaltplan | ERC geprüft |
| `fertigung/bom_jlc.csv` | 2.562 B | `3b04e2c6f2d0` | Stückliste im JLC-Format (LCSC-Nummern) | aus Entwurfsquelle erzeugt |
| `fertigung/cpl_jlc.csv` | 4.264 B | `f447cb5310c4` | Bestückungsdaten (Pick&Place) | Drehlagen am 18.12.2026 in der JLC-Bestückungsansicht geprüft |
| `fertigung/drehlagen_pruefliste.md` | 4.845 B | `ae9f50d0ae12` |  |  |
| `fertigung/gerber/deskhop-c-B_Cu.gbl` | 282.347 B | `83b6395a8d6a` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-B_Mask.gbs` | 1.591 B | `8cf926f02359` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-B_Paste.gbp` | 452 B | `d07e1980f701` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-B_Silkscreen.gbo` | 7.241 B | `3dc0bdec821e` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-Edge_Cuts.gm1` | 606 B | `087552f22dee` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-F_Cu.gtl` | 655.858 B | `42b0f2861db0` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-F_Mask.gts` | 20.105 B | `495524bea1ed` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-F_Paste.gtp` | 18.727 B | `db6f5258f366` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-F_Silkscreen.gto` | 99.577 B | `e8cf224546c4` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-NPTH-drl_map.gbr` | 40.019 B | `6ff16dcd978b` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-NPTH.drl` | 476 B | `611593ad774e` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-PTH-drl_map.gbr` | 85.836 B | `f87b9ff7225f` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-PTH.drl` | 6.813 B | `f1a81c890bf9` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber/deskhop-c-job.gbrjob` | 2.700 B | `8fb3b11d1687` | Einzeldateien Gerber/Excellon/Bohrplan | exportiert |
| `fertigung/gerber_jlc.zip` | 278.097 B | `705091f60465` | Gerber + Bohrdaten für JLCPCB (Upload) | aus KiCad exportiert. DRC siehe Prüfbericht |
| `firmware/kec.bin` | 262.144 B | `bc0a79d6bba6` | Firmware-Abbilder (UF2/BIN/ELF) | kompiliert. läuft auf einem Erstmuster mit einem PC |
| `firmware/kec.elf` | 389.756 B | `744ccbb96482` | Firmware-Abbilder (UF2/BIN/ELF) | kompiliert. läuft auf einem Erstmuster mit einem PC |
| `firmware/kec.uf2` | 524.288 B | `ff09ce35a891` | Firmware-Abbilder (UF2/BIN/ELF) | kompiliert. läuft auf einem Erstmuster mit einem PC |
