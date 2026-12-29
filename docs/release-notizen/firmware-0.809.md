Firmware for KEC boards (rev. C3). Also contains everything from 0.803 to 0.808, which were not published as releases.

**Download:** `kec.uf2` (below under "Assets"), the same file for both sides. Checksum in `kec.uf2.sha256`.

## New
- **The LED shows more:** slow, dimmed fading means the other PC powers this half too. A double flash every 2 seconds reports a power problem. Rapid blinking means an update is running. [All LED signals](https://github.com/GiT-BeDa/KleinerEingabeComputer/blob/main/docs/tastenkuerzel.md#was-die-led-anzeigt)
- **Safe firmware update:** new firmware is first loaded completely and checked, and only then installed. If the transfer is interrupted, the old firmware keeps running.
- **The other side updates itself:** copy `kec.uf2` only to the side with the keyboard. Lost or damaged data is requested again piece by piece.
- **Web configuration** also shows the version of the other side.
- **Bootloader shortcuts now need F12:** Left Shift + Right Shift + **F12** + A or B.
- **Power, Sleep and Wake keys** also work when the PC on the other side is active.
- **Standby:** empty reports from some keyboards no longer wake a sleeping PC.
- **More keyboards:** models that spread their keys over several USB interfaces.

## Installing
**When going from 0.802 to 0.809, flash each side separately through the bootloader:** plug the keyboard into the side you want to flash and connect that side's USB-C port to the PC. Press Left Shift + Right Shift + A (still **without** F12 in 0.802) and copy `kec.uf2` onto the drive `RPI-RP2`. Then do the same on the other side.

**Later updates** are easier: Left Ctrl + Right Shift + C + O, copy `kec.uf2` onto the drive `KEC`, and wait until the other side stops blinking rapidly.

With empty flash, the drive `RPI-RP2` appears by itself.

**Do not mix with the original hrvach/deskhop firmware:** it does not switch on KEC's USB-A ports, so keyboard and mouse get no power.

## Test status
- Simulated on a PC without errors: update over a disturbed link and with power loss at every write position, input logic, power logic, LED.
- On one prototype with one PC: update through configuration mode, automatic transfer to the other side (most recently 0.808 → 0.809 in under a minute, versions of both sides read back), keyboard and mouse.
- **Known issue:** when the PC is connected to "PC A" on the prototype, it briefly resets the USB connection now and then. This did not happen on "PC B". The cause is still open; it may be limited to this one unit.
- **Not tested yet:** operation with two PCs.

License GPL-3.0. Based on hrvach/deskhop 0.80 (commit 7c1e7b2) plus `firmware/kec.patch` from this repo.
