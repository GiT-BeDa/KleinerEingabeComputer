# Keyboard shortcuts and LED

Use these shortcuts on the keyboard that is plugged into KEC. The LED blinks briefly when KEC accepts one
(except when switching with Ctrl + Caps Lock).

## Everyday use

| Shortcut | Effect |
|---|---|
| **Left Ctrl + Caps Lock** | Switch keyboard and mouse to the other PC. Does nothing if no running PC is connected there. |
| **Right Ctrl + 1** / **Right Ctrl + 2** | Go straight to side A / side B. Does nothing if no running PC is connected there. |
| **Right Ctrl + K** | Lock or unlock switching (mouse and shortcuts stay on the current PC) |
| **Right Ctrl + L** | Lock both PCs. The default is Windows on both sides, which also works for Linux. For a Mac or an Android device, change the operating system of that side in the web configuration. |
| **Right Ctrl + I** | Type a status table into the active window, e.g. an empty text editor: device, firmware, power, temperature, resets and link quality of both sides. Starts when you release the keys, takes about 10 seconds (Windows 22, Android 45), any key stops it. |
| **Right Ctrl + Right Alt (AltGr)** | Slow mouse for precise work on/off |
| **Left Ctrl + Right Shift + G** | Gaming mode on/off: the mouse stays on the current PC and works like a normal (relative) mouse. Recommended for games, because movements arrive without KEC's mouse acceleration. Lasts until KEC restarts; make it permanent with "Gaming Mode Default ON" in the web configuration. |

You can also switch without a shortcut: push the mouse across the screen edge towards the other PC and the keyboard follows.

**Android:** set the operating system of that side to Android in the web configuration, otherwise there is no pointer. The screen edge
does not switch back from an Android device; use Right Ctrl + 1 or 2.

## Keeping a PC awake

| Shortcut | Effect |
|---|---|
| **Left Ctrl + Right Shift + S** | "Pong": after 4 minutes without input the pointer wanders across the screen |
| **Left Ctrl + Right Shift + J** | "Jitter": same, but the pointer only moves slightly |
| **Left Ctrl + Right Shift + X** | Turn both off |

This applies to the currently active PC and only until the next restart. Use the web configuration to make it permanent or change the times.

## Setup and firmware

| Shortcut | Effect |
|---|---|
| **Left Ctrl + Right Shift + C + O** | Configuration mode on/off. The side with the keyboard shows up as a drive named `KEC`: open `config.htm` from it in Chrome, Chromium or Edge (WebHID), or copy a new `kec.uf2` onto it. The page also shows the status of both sides. Ends by itself after 5 minutes without access. |
| **Right Ctrl + F12** | Restart both sides |
| **Right Shift + F12 + Y** | Align screen heights: on the larger screen, move the pointer level with the top or bottom edge of the smaller one, then press. **On a German keyboard press the Z key instead of Y.** |
| **Right Shift + F12 + D** | **Hold for 3 seconds:** erase all settings on both sides. The LED blinks when it is done. Device number and board revision stay. |
| **Left Shift + Right Shift + F12 + A** | Put the side **with the keyboard** into the USB bootloader (drive `RPI-RP2`) |
| **Left Shift + Right Shift + F12 + B** | Put the **other** side into the USB bootloader; the drive appears on that side's PC |

<a id="was-die-led-anzeigt"></a>
## What the LED shows

Each half has its own red LED. It shows the state of **that** half.

| LED | Meaning |
|---|---|
| **steady on** | Keyboard and mouse are on this PC |
| **off** | Keyboard and mouse are on the other PC, and this side's own PC supplies power |
| **slowly fades in and out** | This side's own PC supplies no power, so the other PC powers this half too |
| **blinks rapidly**, five times per second without a pause | This half is being updated. Leave all cables plugged in until it stops. |
| **blinks briefly** | Shortcut accepted or device plugged in |
| **blinks briefly every second** | Configuration mode is on |
| **double flash every 2 seconds** | Power problem: the voltage is too low or too high, or the keyboard/mouse port is overloaded. Try another cable or another USB port on the PC, and unplug the device you connected last. If that is not enough, use a [powered USB hub](#not-enough-power-use-a-powered-usb-hub). |

You can change the LED in the web configuration under "Onboard LED": turn off after 1 second or 2 minutes without input,
status blinks only, or always off.

## Not enough power? Use a powered USB hub

Keyboards and mice with RGB lighting need far more power than simple models. Each USB-A port on KEC supplies at most about
0.45 A (calculated), and less is available when one PC powers both halves. If the LED shows a power problem or a device keeps dropping out,
connect a USB hub **with its own power supply** between KEC and the keyboard and mouse. The hub then powers the devices.

- Use one simple USB 2.0 hub with four ports. KEC can handle one hub with up to four devices per side; many hubs with seven or more
  ports contain two hubs internally.
- Only keyboards and mice work behind it.
- Pick a hub that does not feed its 5 V back to the upstream port.
- If keyboard and mouse share the hub, leave "Enforce Ports" switched off in the web configuration (default).

The firmware supports hubs, but this has not been tested on KEC hardware yet.

## Notes

- KEC looks at the position of a key, not its label. Y and Z are swapped on German keyboards; all other letters in this list
  are in the same place.
- To leave the bootloader without flashing, unplug **all** cables to the PCs and plug them in again.
- Some keyboards cannot report both Shift keys at once. Use configuration mode instead.
- Most shortcuts come from the original firmware [hrvach/deskhop](https://github.com/hrvach/deskhop). Right Ctrl + 1, 2, I and F12 are KEC's own.
  Source: `src/keyboard.c`, `src/handlers.c`. This list has not yet been tested item by item on the prototype.
