First firmware under the name **KEC (KleinerEingabeComputer)** and the first one to run on real hardware (board rev. C3).

**Download:** `kec.uf2` (below under "Assets"), the same file for both sides. Checksum in `kec.uf2.sha256`.

## Installing
1. Unplug keyboard and mouse and connect only "PC A" to a PC. With empty flash, the drive `RPI-RP2` appears by itself.
2. Copy `kec.uf2` onto it. The drive disappears and the device reports itself as "KEC".
3. Move the cable to "PC B" and copy the same file again.

If firmware is already installed, use the [shortcuts](https://github.com/GiT-BeDa/KleinerEingabeComputer/blob/main/docs/tastenkuerzel.md) for configuration mode or the bootloader.

**Do not mix with the original hrvach/deskhop firmware:** it does not switch on KEC's USB-A ports, so keyboard and mouse get no power. This firmware, in turn, is only meant for KEC boards.

## New
- USB device, drive and configuration page are named "KEC"; the function is the same as in 0.801.
- List of all keyboard shortcuts.

## Test status
- Tested on one prototype: flashing both sides, keyboard and mouse with **one** PC.
- Not tested yet: switching between two PCs, updating through the link to the other side, voltages and currents under load.

License GPL-3.0. Based on hrvach/deskhop 0.80 (commit 7c1e7b2) plus `firmware/kec.patch` from this repo.
