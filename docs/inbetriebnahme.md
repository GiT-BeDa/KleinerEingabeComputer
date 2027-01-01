# KEC: flashing, bring-up and test plan (prototype)

Status of this document: **instructions and test plan, not yet carried out on hardware except where noted.** All values in the "Expected" column are calculated or taken from datasheets; fill in the "Actual" column on the prototype.

## 0. Location of connectors and test points

The board (60 × 54 mm) is largely symmetrical: domain B is the mirror image of domain A along the centre line; only the RP2040 block (chip, flash, crystal, USB-C connector, test points) is shifted instead of mirrored on B. Both PC ports (USB-C) are on the top edge (rear), both ports for keyboard and mouse (USB-A) on the bottom edge (front). View of the component side with the label "PC A" at the top left:

| Item | Domain A (left half) | Domain B (right half) |
|---|---|---|
| USB-C to the PC (label "PC A"/"PC B") | J101, top edge left | J201, top edge right |
| USB-A for keyboard/mouse (label "Tastatur/Maus") | J102, bottom edge left | J202, bottom edge right |
| SWCLK / SWDIO / GND / BOOT | TP101 / TP102 / TP104 / TP105, middle of the left edge | TP201 / TP202 / TP204 in a vertical row below left of U204, TP205 to their right |
| RUN (reset) | TP103, right of R108 | TP203, below TP205 |
| Status LED | D101, bottom left | D201, bottom right |

The isolation gap (4 mm, label "Trennung 4 mm") runs vertically through the middle. U301 (ISO7721) and the modules PS301/PS302 bridge it.

## 1. Visual inspection (bare/assembled board)

1. Check the assembly against `release/fertigung/bom_jlc.csv` and the assembly drawing (polarity of LEDs D101/D201, pin 1 of U104/U204, U105/U205, U301, orientation of modules PS301/PS302).
2. The isolation gap in the middle (4 mm wide) must be free of solder, flux residue and components; only U301 and the two modules bridge it.
3. Resistance between GND_A (e.g. TP104) and GND_B (TP204) with an insulation tester/ohmmeter: expected "open" (> 100 MΩ at 500 V DC, if an insulation tester is available). High-voltage tests above 500 V only with suitable equipment; module datasheet: 3 kV DC/1 min.

## 2. First power-up without firmware (current limit)

Bench supply 5.0 V, current limit 150 mA, through a USB-C breakout to J101 (VBUS/GND). J201 open, no USB-A devices.

| No. | Measuring point | Expected | Actual |
|---|---|---|---|
| M1 | Current without firmware (flash empty, RP2040 in USB boot) | about 20–40 mA (assumption) | |
| M2 | A_3V3 (C104) | 3.3 V ± 2 % | |
| M3 | A_SYS (C102) | VBUS − < 50 mV | |
| M4 | B_MODOUT (C228/C128 per side) | 0 V (converter off, EN pull-down) | |
| M5 | A_VPORT (USB-A) | 0 V (port off) | |
| M6 | LOCAL_PWR A (pin 36 or R107) | 3.3 V (VIN1 active) | |

## 3. Flashing the firmware

> **Never flash the original hrvach/deskhop firmware**, not even as an "update". It does not know about the switches for the
> USB-A ports: keyboard and mouse get no power, so the shortcuts for an update stop working as well.
> The only way back is then through the BOOT test points (step 2). Always use `release/firmware/kec.uf2` from this project.

Each domain has its own RP2040 with its own flash. Both get **the same** image `release/firmware/kec.uf2`; the firmware detects the role (A/B) by itself (upstream method `board_autoprobe`: A sees the output of the ISO7721 on GP13, on B GP13 is open).

1. **First flash (flash empty, as delivered by JLC):** the RP2040 finds no valid program and, according to the datasheet, starts the USB bootloader by itself. Connect the USB-C cable from J101 to the PC; the drive `RPI-RP2` appears.
2. Only if no drive appears, or for emergency recovery: connect TP105 (BOOT) to TP104 (GND), plug in the cable, remove the bridge.
3. Copy `kec.uf2` onto the drive; the RP2040 restarts.
4. Do the same for domain B using TP205/TP204 and J201.
5. Alternatively use SWD through TP101 (SWCLK), TP102 (SWDIO), TP103 (RUN), TP104 (GND) with a debug probe and `openocd -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c "program kec.elf verify reset exit"`.

Later updates:

- **Configuration mode:** Left Ctrl + Right Shift + C + O. The side with the keyboard (say A) shows up as a drive named `KEC`; copy `kec.uf2` onto it. A loads the image into the staging area, checks it, installs it and restarts. B then fetches it over the link through the ISO7721 (takes about a minute, longer if the link is disturbed; the LED blinks rapidly meanwhile; unplug the mouse from B first, with a mouse connected the transfer was disturbed several times) and restarts as well. If the transfer is interrupted, the old firmware keeps running. The web configuration shows both versions under "Running FW version" and "Other side FW version". B only takes over the image if its version number is **higher** than its own, so increase `KEC_REV` in `firmware/deskhop/CMakeLists.txt` with every firmware change. Power must not fail only during the actual installation (a few seconds before the restart); otherwise that side starts in the bootloader and has to be flashed again.
- **Bootloader by shortcut:** Left Shift + Right Shift + F12 + A puts the side with the keyboard into the USB bootloader (drive `RPI-RP2` on its PC), Left Shift + Right Shift + F12 + B does the same for the other side (drive on that side's PC).
- Last resort without working firmware: BOOT test point (see above).

Building the firmware yourself: `firmware/build.sh` (Docker, Debian trixie, arm-none-eabi-gcc 14.2). Host tests of the power logic: see `docs/pruefbericht.md` (German).

## 4. Bring-up with firmware

| No. | Step | Expected | Actual |
|---|---|---|---|
| M7 | Only PC A on J101 | A enumerates; after ≥ 1.5 s MOD_EN A = 1; B starts through PS301 | |
| M8 | B_MODOUT under load (device on J202) | 4.25–5.75 V (module tolerance); **document the spread** | |
| M8a | B_MODOUT (or A_MODOUT) during changeover: plug in PC B as well, oscilloscope on MODOUT, peak value until MOD_EN A = 0 | **< 6.0 V** (ME6211C50 abs. max. 6.5 V); if exceeded, add clamping before a series | |
| M9 | B_AUX / B_SYS | ≤ 5.1 V, ≥ 4.4 V desirable | |
| M10 | Voltage at J202 (device plugged in) | ≥ 4.4 V desirable (see power budget) | |
| M11 | Current from PC A (USB meter), keyboard on A, mouse on B | typ. ~220 mA, worst case ≤ 455 mA (calculated) | |
| M12 | Mouse on B moves the pointer on PC A, keyboard on A types on PC A | works | |
| M13 | Switch to B (shortcut/screen edge) without PC B | is prevented (switching lock) | |
| M14 | Add PC B on J201 | B changes to VIN1 (LOCAL_PWR B = 1); MOD_EN A goes to 0 after ≤ ~0.7 s | |
| M15 | Unplug PC A, PC B stays | A briefly without power, after ~1 s B supplies it (MOD_EN B = 1), A restarts; active output becomes B | |
| M16 | Back-feeding: only PC B, measure voltage at J101 VBUS (open) | < 0.5 V (the firmware switches off the D+ pull-up without the side's own PC; before that, about 2.6 V would have been possible through the ESD protection, calculated) | |
| M16a | Switch off PC B, 5 V stays on J201 (standby), replug KEC, only PC A runs, mouse on J202 | mouse keeps working on PC A for more than 3 s | |
| M17 | Short circuit on J102 (through a 1 Ω load, briefly) | port limits/switches off, MCU keeps running, retry after 2 s | |
| M18 | Temperature of PS301/PS302 and LDOs U109/U209 after 30 min with one PC | < 60 °C surface (assumption) | **preliminary, 28 December 2026:** 47.9 °C at most on PS301, PS302 clearly cooler (three thermal images at 12:53, 12:55 and 13:05, only PC A, case open; running time may have been under 30 min, emissivity not checked), [image](bilder/waermebild.jpg). Open: closed case, 30 min |
| M19 | EMC pre-check: one-PC operation, AM/FM radio or SDR next to the device, compare converter on/off (MOD_EN); check USB audio of the PC for hum/whistle | no clear difference; otherwise fit C303 (Y1, 1 nF, 7.5 mm pitch) and repeat | |

## 5. Known open points

- **Side A of rev. C3 needs a wire bridge**, otherwise its USB connection drops under load: [`rework-side-a.md`](rework-side-a.md).
- Plug KEC directly into the PC if possible. Behind four USB hubs in a row the supply of side B fell to 4.18 V; the firmware then switches the
  USB-A port off below 4.30 V and on again after 2 s, so an RGB keyboard kept restarting. Directly on the PC it stayed at 4.76 V or more.
- The voltage at the USB-A devices of the domain powered from the other side depends on module tolerance (power budget, worst case ~4.1 V).
- Behaviour with PCs that switch off or limit VBUS in standby: not investigated.
- USB compliance (inrush current) not tested: only C01 is directly on VBUS; C02 (22 µF) is behind the TPS2116, whose soft start limits the inrush current (datasheet). Measure the VBUS dip when plugging in during M7 with an oscilloscope.
