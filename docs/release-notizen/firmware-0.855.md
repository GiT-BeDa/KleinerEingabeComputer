Firmware for KEC boards (rev. C3). Also contains everything from 0.817 to 0.854, which were test versions and not published as releases.

**Download:** `kec.uf2` (below under "Assets"), the same file for both sides. Checksum in `kec.uf2.sha256`.

## New
- **New base: DeskHop 0.82** with TinyUSB 0.22 and Pico SDK 2.3.1. Input no longer freezes when a device is plugged in.
- **Pick a PC directly:** Right Ctrl + 1 selects side A, Right Ctrl + 2 selects side B.
- **Android:** if you set a side to Android in the web configuration, the mouse works there too. The screen edge does not switch back from an Android device; use the two shortcuts above.
- **KEC recovers from a stuck USB connection by itself:** if the USB part of one side stops answering its PC, KEC restarts that part. The status table counts these restarts and gives the reason in words. Right Ctrl + F12 restarts both sides.
- **No stuck keys after a USB reset:** KEC compares the key state with the PC again. Before, a lost key release could leave a key repeating.
- **Status in the web configuration:** the page shows the same values as Right Ctrl + I for both sides, with hints in plain language. "Wipe Config" now asks first.
- **Only KEC firmware is accepted as an update** on the drive `KEC` and from the other side. Any other file is refused and the installed firmware keeps running. The drive `RPI-RP2` belongs to the chip itself and still accepts any file.
- **Less interference on side A:** it now drives its line to side B with 2 mA and slow edges. This does not replace the [wire bridge on side A](https://github.com/GiT-BeDa/KleinerEingabeComputer/blob/main/docs/rework-side-a.md).
- **Status table on Windows:** typed more slowly, with a pause around every Enter, because some line breaks were missing. It now takes about 20 seconds there.

## Installing
**From 0.809 or later:** plug the PC and the keyboard into side B and unplug the mouse from side A. Press Left Ctrl + Right Shift + C + O, copy `kec.uf2` onto the drive `KEC`, and wait until the other side stops blinking rapidly. Press Right Ctrl + I in an empty text editor: both sides must show 0.855. Gaming mode is off again after the restart, unless you made it permanent.

**From 0.802, flash each side separately through the bootloader:** plug the keyboard into the side you want to flash and connect that side's USB-C port to the PC. Press Left Shift + Right Shift + A (still **without** F12 in 0.802) and copy `kec.uf2` onto the drive `RPI-RP2`. Then do the same on the other side.

With empty flash, the drive `RPI-RP2` appears by itself.

**Do not use the original hrvach/deskhop firmware:** it does not switch on KEC's USB-A ports, so keyboard and mouse get no power.

## Test status
- Simulated on a PC without errors: update from 0.816 over a disturbed link and with power loss at every write position, typing with packet loss, status table, USB restart logic, USB protection, mouse polling, power logic, LED, web configuration.
- **With two PCs** on one prototype with the wire bridge: 42 minutes of continuous load in both directions without a USB restart or a damaged packet. This was done with test version 0.829, which was still based on DeskHop 0.80.
- On the same prototype: 0.853 ran on both sides and 0.854 was installed on side B. 0.855 itself has **not run on a board yet**; it differs from 0.854 only in how the status table is typed on Windows.
- **Still open:** everyday use over a longer time, restarting a PC while KEC is connected, and whether all line breaks arrive on Windows now.

License GPL-3.0. Based on hrvach/deskhop 0.82 (commit 9d025ba) plus `firmware/kec.patch` from this repo.
