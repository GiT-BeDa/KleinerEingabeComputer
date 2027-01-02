Firmware for KEC boards (rev. C3).

**Download:** `kec.uf2` (below under "Assets"), the same file for both sides. Checksum in `kec.uf2.sha256`.

## New
- **No stuck mouse buttons:** if you switch with a shortcut while holding a mouse button, KEC releases it on the old PC and ignores it on the new one until you let go. Button presses are now also repeated on the link between the sides, like key presses, so a damaged packet no longer loses a click or a release.
- **Updates with the mouse plugged in:** while a side fetches the new firmware from the other one, it switches its USB-A port off. Keyboard or mouse on that port pause until the side has restarted. This works for updates **from** 0.856 on, see "Installing".
- **Erasing all settings needs 3 seconds:** hold Right Shift + F12 + D. The LED blinks when it is done.
- **Better protection on the link between the sides:** a 16-bit checksum (CRC-16) now covers the type and content of every packet. Sides with older firmware are still understood, so updating works as before.
- **Device number, board revision and chip ID** in the status table and on the configuration page. Number and revision are entered once on that page and survive updates and erased settings.

## Installing
Plug the PC and the keyboard into side B and, **for this update only, unplug the mouse from side A**, because the firmware still running there cannot switch its port off yet. Press Left Ctrl + Right Shift + C + O, copy `kec.uf2` onto the drive `KEC`, and wait until the other side stops blinking rapidly. Press Right Ctrl + I in an empty text editor: both sides must show 0.856.

**Do not use the original hrvach/deskhop firmware:** it does not switch on KEC's USB-A ports, so keyboard and mouse get no power.

License GPL-3.0. Based on hrvach/deskhop 0.82 (commit 9d025ba) plus `firmware/kec.patch` from this repo.
