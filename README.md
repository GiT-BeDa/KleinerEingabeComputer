# KEC: KleinerEingabeComputer (rev. C3)

[![Build and test](https://github.com/GiT-BeDa/KleinerEingabeComputer/actions/workflows/build.yml/badge.svg?branch=main)](https://github.com/GiT-BeDa/KleinerEingabeComputer/actions/workflows/build.yml)

![KEC: assembled board in the lower half of the case, the two USB-A ports in front, the two USB-C ports at the back](docs/bilder/gehaeuse-offen.jpg)

A keyboard and mouse switch for two PCs, based on [hrvach/deskhop](https://github.com/hrvach/deskhop) and
redesigned as a single board with **USB-C**, **galvanic isolation** and **operation from just one PC**.
The name is German for "little input computer".

> **Status: rev. C3 prototypes, 2 January 2027.** Keyboard and mouse work, the other side fetches firmware updates by itself.
> First thermal images with the case open: 47.9 °C at most.
>
> **Known hardware fault: rev. C3 needs a [wire bridge on side A](docs/rework-side-a.md).** Without it, the USB connection on "PC A" drops
> when side B sends a lot of data. A data line crosses the crystal traces there. With the wire there were no dropouts while receiving in 50 of 50 test starts,
> without it there were dropouts in every single one. "PC B" is not affected.
> **Please do not order rev. C3 unless you are willing to do this rework;** the next revision will route the line differently.
>
> With two PCs, a load test ran for 42 minutes without errors; everyday use over a longer time is still open. Voltages and currents have
> **not been measured with instruments yet**; the figures in the documentation are calculated. Work through the test plan in [`docs/inbetriebnahme.md`](docs/inbetriebnahme.md) before building a series.

**[⬇ Download firmware (`kec.uf2`)](https://github.com/GiT-BeDa/KleinerEingabeComputer/releases/latest/download/kec.uf2)** ·
[all releases](https://github.com/GiT-BeDa/KleinerEingabeComputer/releases) ·
**[keyboard shortcuts](docs/tastenkuerzel.md)** ·
**[blog post](https://www.bk99.de/en/blog/2026/kec/)** ([Deutsch](https://www.bk99.de/blog/2026/kec/), [Español](https://www.bk99.de/es/blog/2026/kec/))

| In its case | A look inside: one PC powers both sides |
|---|---|
| ![KEC in its white 3D-printed case with PC, keyboard and mouse connected](docs/bilder/gehaeuse-zu.jpg) | ![Open KEC: only PC A is connected, keyboard and mouse are plugged into both sides](docs/bilder/im-betrieb.jpg) |

![Photo and thermal image of the same view: only the converter from A to B is warm, 47.8 °C at most](docs/bilder/waermebild.jpg)

*Photo and thermal image of the same view: only the converter that powers side B from PC A is working.*

This is an independent project and not affiliated with the author of DeskHop.

Until December 2026 the project was called "DeskHop-C"; the first prototypes (rev. C3) and their manufacturing files still carry that name.

## What it does

Just like DeskHop: push the mouse across the screen edge to change PCs and the keyboard follows. Shortcuts,
screensaver, gaming mode and web configuration work as in the original, because KEC runs the original firmware plus a patch.

| | Original DeskHop | KEC |
|---|---|---|
| Connection to the PC | Micro-USB (Pico) | USB-C (5.1 kΩ on CC1/CC2) |
| Construction | two Raspberry Pi Pico on a carrier | one board, two RP2040 + flash |
| Only one PC switched on | other side has no power, its device stops working | isolated converter powers the other side too |
| Switching to a PC that is off | possible (pointer "disappears") | blocked until that PC has enumerated KEC |
| Mouse polling | as often as the mouse requests | every millisecond (1000 Hz), even if the mouse requests less; low-speed mice unchanged |
| USB-A ports | not switched | switch with 0.45 A current limit, 2 × 22 µF |
| Isolation distance | ≈ 1.6 mm | ≥ 3.5 mm copper (4 mm isolation gap) |
| Status LED | Pico LED on GP25 | red LED on GP25 (470 Ω) per side |
| Status of both sides | – | device number, board revision, firmware, power, voltages, chip temperature and link quality: Right Ctrl + I types them as text, the web configuration shows them too |
| Stuck USB connection to a PC | – | the affected side restarts its USB part by itself |
| Wrong firmware file | – | refused on the drive `KEC`, the installed firmware keeps running |
| Keystrokes and mouse buttons between the halves | sent once, XOR checksum | repeated and protected by a CRC-16, so a damaged packet does not swallow a character or a click |
| Switching with a mouse button held | – | the button is released on the old PC and ignored on the new one |
| Erasing all settings | immediately | only after holding the shortcut for 3 seconds |

### Most important shortcuts

| Shortcut | Effect |
|---|---|
| Left Ctrl + Caps Lock | switch to the other PC |
| Right Ctrl + 1 / 2 | go straight to side A / side B |
| Right Ctrl + K | lock/unlock switching |
| Right Ctrl + L | lock both PCs |
| Right Ctrl + I | type the status of both sides into an open text editor |
| Right Ctrl + Right Alt (AltGr) | slow mouse on/off |
| Left Ctrl + Right Shift + G | gaming mode on/off |
| Left Ctrl + Right Shift + C + O | configuration mode (drive `KEC`) |

Full list, with notes for German keyboards: [`docs/tastenkuerzel.md`](docs/tastenkuerzel.md)

### What the LED shows

| LED (one per half) | Meaning |
|---|---|
| steady on | keyboard and mouse are on this PC |
| off | the other PC is active |
| blinks briefly | shortcut accepted |
| slowly fades in and out | the other PC powers this half too |
| blinks rapidly, five times per second | update running, leave the cables plugged in |
| double flash every 2 seconds | power problem; with RGB keyboards and mice a powered USB hub helps |

All signals, and what to do about a power problem: [`docs/tastenkuerzel.md`](docs/tastenkuerzel.md#was-die-led-anzeigt)

### What the status text looks like

Open an empty text editor, press Right Ctrl + I and release. Shortened example from a prototype with two PCs:

```
KEC STATUS          SIDE A      SIDE B
Power from          own PC      own PC
PC connected        on          on
PC OS               Windows     Linux
Temperature         33 C        36 C
Voltage             5.01 V      4.77 V
Voltage min         4.99 V      4.74 V
Converter           off         off
USB resets          0           0
USB restarts        0           0
Bad packets         0           0
```

The values come from the chips themselves and are not calibrated.

## Architecture

| Top | Bottom |
|---|---|
| ![Top side](release/doku/ansicht_oben.png) | ![Bottom side](release/doku/ansicht_unten.png) |

- Two domains, A and B, on one board (60 × 54 mm, 2 layers). Both PC ports (USB-C, "PC A"/"PC B")
  are on the top edge, both USB-A ports for keyboard/mouse on the bottom edge. B is the mirror image of A; only the
  RP2040 block (chip, flash, crystal, USB-C input) is shifted instead of mirrored on B, because the chip cannot be
  mirrored on the same layer.
- Per domain: USB-C to the PC, RP2040 + W25Q16JV, USB-A as PIO-USB host (GP14/15), LED on GP25,
  test points SWD/RUN/BOOT/GND.
- Link between the domains: digital isolator ISO7721, UART as upstream (A: GP12/13, B: GP16/17).
- Power: a TPS2116 selects VBUS of the side's own PC (priority) or AUX from the other domain. AUX comes from
  an isolated 1 W converter F0505S-1WR3 (3 kV DC, base load 2 × 470 Ω to meet its minimum load) and a
  5 V clamping regulator ME6211C50. Each converter is fed only from VBUS of **its own** domain and switched by an
  SY6280 → no back-feeding into a PC, no loop.
- Firmware: upstream 0.82 + `firmware/kec.patch` ([changes](firmware/UPSTREAM.txt)): power control (converter only runs
  if this side's PC has enumerated KEC and the other side has none; ports enabled within a voltage window), switching lock,
  restart of a stuck USB connection, safe updates.

Limits: when one PC powers both sides, the calculated budget covers a keyboard and a mouse with ≤ 100 mA each
(worst case ≈ 4.1 V at the device powered from the other side). Details (in German): [`docs/leistungsbilanz.md`](docs/leistungsbilanz.md).

## Directories

| Path | Contents |
|---|---|
| `hw/design.py` | design source: parts (MPN, LCSC number), netlist |
| `hw/placement.py` | component placement |
| `hw/kec.kicad_*` | KiCad 9 project (schematic, board, rules) |
| `hw/lib/` | custom symbols/footprints (SY6280, F0505S, SOIC-8 with 4 mm isolation distance) |
| `tools/` | generators: schematic, board, router, export, prices, power budget, test report |
| `firmware/` | patch against upstream, `get_upstream.sh`, `build.sh`, host tests. GitHub builds the firmware and runs the tests on every push; the result must match the image in `release/firmware/` |
| `release/fertigung/` | manufacturing: Gerber/drill ZIP, BOM and CPL in JLCPCB format, rotation checklist |
| `release/doku/` | schematic, copper layers, assembly drawing (PDF), 3D views, STEP |
| `release/firmware/` | `kec.uf2` (for flashing), `.bin`, `.elf` |
| `docs/` | ordering guide, bring-up/test plan, test report, power budget, cost, 2 vs. 4 layers |

## Documentation

File names, code comments and the generated reports are still in German.

- [`docs/tastenkuerzel.md`](docs/tastenkuerzel.md): all keyboard shortcuts and LED signals
- [`docs/rework-side-a.md`](docs/rework-side-a.md): **wire bridge for side A of rev. C3**, cause, measurements, steps
- [`docs/inbetriebnahme.md`](docs/inbetriebnahme.md): connector layout, flashing, test plan M1 to M19
- [`docs/bestellung_jlc.md`](docs/bestellung_jlc.md): ordering assembled boards from JLCPCB, step by step
- [`gehaeuse/LIESMICH.md`](gehaeuse/LIESMICH.md): 3D-printable case (OpenSCAD, STL), ports and LED window; test version with snap-fit lid in [`gehaeuse/clip/`](gehaeuse/clip/README.md)
- [`docs/lagen.md`](docs/lagen.md): why 2 layers instead of 4
- [`release/doku/schaltplan.pdf`](release/doku/schaltplan.pdf): schematic
- [`docs/pruefbericht.md`](docs/pruefbericht.md) (German): ERC/DRC, net comparison, firmware build, part availability
- [`docs/leistungsbilanz.md`](docs/leistungsbilanz.md) (German): current and voltage budget
- [`docs/kosten.md`](docs/kosten.md) (German): component cost by quantity (snapshot)

## Ordering

> Rev. C3 needs the [wire bridge on side A](docs/rework-side-a.md) after delivery. If you do not want to solder, wait for the next revision.

The files in `release/fertigung/` (`gerber_jlc.zip`, `bom_jlc.csv`, `cpl_jlc.csv`) are made for JLCPCB
(2 layers, 1.6 mm, Standard PCBA, all parts with LCSC numbers). Some part rotations are not backed by evidence;
check them in the placement preview or choose "Confirm Parts Placement"
([`drehlagen_pruefliste.md`](release/fertigung/drehlagen_pruefliste.md), German). Recommendation: order a few prototypes first.

## Firmware

```
firmware/get_upstream.sh   # fetches upstream 9d025ba and applies the patch (run first)
firmware/build.sh          # builds in a debian:trixie container
firmware/test.sh           # host tests: power logic, LED, USB restart and protection, mouse polling, input and link
```

The build is reproducible; `release/firmware/kec.uf2` has SHA256
`54cad68fbd95af9a626d51743d2d7e002947f6187522ef53f6fc8268df0eaeac`. Flashing: with empty flash, the drive
`RPI-RP2` appears by itself when you plug in the cable. Copy the UF2 onto it; both sides get the same file. Only as a last resort,
hold the BOOT test point to GND while plugging in.

**Never flash the original hrvach/deskhop firmware:** it leaves the USB-A ports without power, so keyboard and mouse
stay dead. If you change the firmware, increase `KEC_REV` in `CMakeLists.txt`, otherwise the
other side will not take over the update.

New release: put the image into `release/firmware/`, the text into `docs/release-notizen/firmware-<version>.md`, then push the tag
`firmware-v<version>`; `.github/workflows/release.yml` builds the firmware again, runs all tests and creates the release only if the image is identical.

## Regenerating the hardware

Requires Docker (containers `kicad/kicad:9.0`, `debian:trixie`) and gcc for the router core.

```
tools/build_pcb.sh                                  # schematic, ERC, netlist, placement, routing, ground, DRC
PF_VARIANTS=7 GND_ROUNDS=6 PF_ITERS2=60 tools/route_parallel.sh   # several routing variants, the best one is used
tools/export.sh                                     # Gerber, drill data, BOM, CPL, PDFs, 3D
firmware/build.sh > build/firmware_build.log 2>&1   # firmware, log for the test report
python3 tools/pruefbericht.py && python3 tools/paket.py
```

Routing depends on the net order (`PF_SEED`); see `docs/pruefbericht.md` for how the published board was created.
If you reroute, bring the DRC back to 0 errors and 0 unconnected items. For simple changes, edit the
KiCad project in `hw/` directly.

## Nanos gigantum umeris insidentes

Dwarfs sitting on the shoulders of giants. KEC is the dwarf, and these are the giants:

- [DeskHop](https://github.com/hrvach/deskhop) by Hrvoje Cavrak and its contributors: the idea and nearly all of the firmware
- [TinyUSB](https://github.com/hathach/tinyusb) and [Pico-PIO-USB](https://github.com/sekigon-gonnoc/Pico-PIO-USB): USB towards the PCs and towards keyboard and mouse
- the [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk) and the published RP2040 hardware documentation
- [KiCad](https://www.kicad.org/) and [OpenSCAD](https://openscad.org/): board and case

That is why the KEC changes stay a patch on top of DeskHop, which KEC takes over as a whole instead of picking single fixes. The fault on side A, on the other hand, is
KEC's own: on DeskHop the crystal and its traces sit on the ready-made Raspberry Pi Pico.

## License

GPL-3.0, like the upstream project (see [`LICENSE`](LICENSE)). The firmware is a patch against
[hrvach/deskhop](https://github.com/hrvach/deskhop) (GPL-3.0, © Hrvoje Cavrak).
