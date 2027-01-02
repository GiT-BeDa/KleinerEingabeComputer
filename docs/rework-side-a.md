# Rework: wire bridge on side A (rev. C3)

**Plan this rework for every rev. C3 board if a PC is going to be plugged into "PC A".** Both boards tested so far show the fault, and the
cause is the layout, not a single unit. Without the rework, the USB connection of side A
drops as soon as side B sends a lot of data, for example while the mouse on B is moving. Side B is not affected.

![Underside of the board: old trace in yellow, new wire in blue, two cuts in red](bilder/rework-side-a.png)

## What goes wrong

- The receive line of side A (`A_UART_RX`, from the isolator U301 to GPIO13 of U104) runs on the bottom side and crosses both
  crystal traces, `A_XIN` and `A_XOUT`, right next to the RP2040.
- On side B the corresponding line crosses only the crystal output, not the sensitive input.
- Very likely the signal couples into the crystal input and disturbs the clock of side A. This has not been measured directly at the crystal.
- The DC/DC converter PS301 is **not** the cause, although it looked that way at first: with the converter off, side B had no power and
  therefore sent nothing.

## Measured effect

Each series restarts KEC 50 times and sends full load for 15 seconds in each direction after every start
(one PC on "PC A", keyboard on B, mouse on A).

| Board | B sends, A receives | A sends, B receives |
|---|---|---|
| Unmodified | USB dropouts in 50 of 50 starts | some dropouts |
| With the wire | **0 of 50** | errors in 6 of 50 starts |
| With the wire, A drives its line with 2 mA and slow edges | **0 of 50** | **0 of 50** |
| Unmodified, 2 mA and slow edges only | USB dropouts in 50 of 50 starts | some dropouts |

So the wire is required, and the firmware setting is a useful addition. The released firmware uses it on side A.

Limits: one board has been reworked so far. With two PCs connected, a load test ran for 42 minutes
without a USB restart or a damaged packet; everyday use over a longer time is still open.

## You need

- thin insulated wire, about 20 mm: enameled copper wire of 0.1 to 0.25 mm or wire-wrap wire (AWG 30)
- a sharp blade (for the prototype: an ultrasonic toothbrush with a scalpel attachment), a microscope or strong magnifier, flux, a fine soldering tip, a multimeter
- solder mask lacquer or Kapton tape to cover the cuts

## Steps

![Under the microscope: bare solder point 2, cut 1, cut covered with green lacquer](bilder/rework-microscope.jpg)

*Left: solder point 2 scraped bare. Middle: solder point 1 (top left) and cut 1. Right: the cut covered with green lacquer, solder point 1 stays free.*

1. Unplug everything and take the board out of its case. Turn it over with the USB-C ports at the top. Side A is now on the **right**.
2. Scrape the solder mask off the ring of the via at solder points 1 and 2 (ring 0.6 mm, hole 0.3 mm).
   On the prototype this was done with an ultrasonic toothbrush that carries a scalpel blade instead of the brush.
3. Measure between the two points: there must be continuity. If not, you are at the wrong place.
4. Cut the trace (0.2 mm wide) at cut 1 and cut 2. `A_SWCLK` runs only 0.36 mm away from cut 1, do not damage it.
5. Measure again: no continuity between points 1 and 2 any more.
6. Cover the cuts and any copper exposed by accident. Keep the two solder points free.
7. Solder the wire to both points and route it as shown, flat on the board and **around** the crystal traces. Do not cross the isolation
   gap in the middle. Fix the wire with Kapton tape or a little glue.
8. Measure: continuity between points 1 and 2, none from point 1 to ground (shell of the "PC A" port) or to 3.3 V.

A short video of scraping and cutting is in the [blog post about the troubleshooting](https://www.bk99.de/en/blog/2027/kec-fehlersuche-quarz/).

## Check

Connect the PC to "PC A", open an empty text editor and press Right Ctrl + I. Both sides must answer. Then use KEC for a while, move the
mouse a lot and print the table again: `USB resets` and `Bad packets` of side A should hardly increase.

**If the wire has no contact, side A believes it is side B**, because the firmware uses this very line to find out which side it is.
Unplug KEC and check the solder joints.

**Undoing it:** remove the wire and bridge both cuts with solder or a short piece of wire.

## Next board revision

No other trace may cross the crystal traces, on either side of the board. The wire is then no longer needed.
