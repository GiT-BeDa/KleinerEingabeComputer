Firmware for KEC boards (rev. C3). Also contains everything from 0.811 to 0.815, which were test versions and not published as releases.

**Download:** `kec.uf2` (below under "Assets"), the same file for both sides. Checksum in `kec.uf2.sha256`.

## New
- **No more lost keystrokes between the two halves:** the half with the keyboard now repeats the current key state every 5 milliseconds while a key is held, and eight more times after release. Before, every key change was sent only once, so a damaged packet could swallow a character or leave a key stuck.
- **Status at the push of a button:** Right Ctrl + I types a table with the state of both sides into the active window. It shows firmware, power source, voltages, chip temperature, USB resets by the PC, damaged packets and rescued keystrokes. Open an empty text editor first, not a terminal. Any key stops the output.
- **Windows is now the default operating system on both sides** (before: macOS for A, Linux for B). "Lock both PCs" (Right Ctrl + L) therefore works for Windows and Linux without any setup. For a Mac, change the operating system of that side in the web configuration. Saved settings are kept.
- **Unplugging a keyboard while a key is held** now also releases the key on the other PC.

## Installing
**From 0.809 or 0.810:** Left Ctrl + Right Shift + C + O, copy `kec.uf2` onto the drive `KEC`, and wait until the other side stops blinking rapidly. The keyboard and the PC must be plugged into the same side. Gaming mode is off again after the restart, unless you made it permanent.

**From 0.802, flash each side separately through the bootloader:** plug the keyboard into the side you want to flash and connect that side's USB-C port to the PC. Press Left Shift + Right Shift + A (still **without** F12 in 0.802) and copy `kec.uf2` onto the drive `RPI-RP2`. Then do the same on the other side.

With empty flash, the drive `RPI-RP2` appears by itself.

**Do not mix with the original hrvach/deskhop firmware:** it does not switch on KEC's USB-A ports, so keyboard and mouse get no power.

## Test status
- Simulated on a PC without errors: typing with 5 % and 20 % packet loss (every character arrives exactly once), status text, update over a disturbed link and with power loss at every write position, USB protection, mouse polling, power logic, LED.
- On one prototype with one PC: update through configuration mode, automatic transfer to the other side, status text with both versions. In an earlier test version, the new counter showed six lost key packets that had been replaced.
- **Known issue:** when the PC is connected to "PC A" on the prototype, it briefly resets the USB connection now and then; mouse and keyboard stall for a moment and a keystroke can still get lost. Copying the update was also interrupted twice there. The old firmware simply kept running, and copying through "PC B" worked right away. **Update, 1 January 2027:** this is a fault of board rev. C3, not of a single unit and not of the converter. It is fixed by a [wire bridge on side A](https://github.com/GiT-BeDa/KleinerEingabeComputer/blob/main/docs/rework-side-a.md).
- **Not tested yet:** operation with two PCs.

License GPL-3.0. Based on hrvach/deskhop 0.80 (commit 7c1e7b2) plus `firmware/kec.patch` from this repo.
