Firmware for KEC boards (rev. C3).

**Download:** `kec.uf2` (below under "Assets"), the same file for both sides. Checksum in `kec.uf2.sha256`.

## New
- **1000 Hz mice:** KEC now polls full-speed mice every millisecond, whatever interval they report. Some gaming mice report the same value for high speed and full speed, so they only ran at 250 Hz on KEC. Example: Corsair M65 RGB ULTRA, measured 250 Hz before and 1000 Hz now.
- Keyboards, low-speed mice and devices without the standard mouse identifier (boot protocol) are polled as before.

**Good to know:** with faster polling, the pointer can feel slower during quick movements outside gaming mode, because KEC's mouse acceleration is calculated per report. You can turn it off in the web configuration ("Enable Acceleration"). It has no effect in gaming mode (Left Ctrl + Right Shift + G).

## Installing
**From 0.809:** Left Ctrl + Right Shift + C + O, copy `kec.uf2` onto the drive `KEC`, and wait until the other side stops blinking rapidly. Gaming mode is off again after the restart.

**From 0.802, flash each side separately through the bootloader:** plug the keyboard into the side you want to flash and connect that side's USB-C port to the PC. Press Left Shift + Right Shift + A (still **without** F12 in 0.802) and copy `kec.uf2` onto the drive `RPI-RP2`. Then do the same on the other side. See [release 0.809](https://github.com/GiT-BeDa/KleinerEingabeComputer/releases/tag/firmware-v0.809) for what has been added since 0.802.

With empty flash, the drive `RPI-RP2` appears by itself.

**Do not mix with the original hrvach/deskhop firmware:** it does not switch on KEC's USB-A ports, so keyboard and mouse get no power.

## Test status
- Simulated on a PC without errors: mouse polling with the USB data of the Corsair, 1000 reports per second to the PC, update over a disturbed link and with power loss at every write position, input logic, power logic, LED.
- On one prototype with one PC: update 0.809 → 0.810 through configuration mode, automatic transfer to the other side (versions of both sides read back), mouse at 1000 Hz.
- **Open:** the Corsair's sniper button (lowers the resolution while held) works in gaming mode, but had no noticeable effect in normal mode. The cause is not known yet.
- **Known issue:** when the PC is connected to "PC A" on the prototype, it briefly resets the USB connection now and then. This did not happen on "PC B". The cause is still open; it may be limited to this one unit.
- **Not tested yet:** operation with two PCs.

License GPL-3.0. Based on hrvach/deskhop 0.80 (commit 7c1e7b2) plus `firmware/kec.patch` from this repo.
