# 2 or 4 layers?

Decision for rev. C1/C2: **2 layers** (1.6 mm FR-4, 1 oz). Status: a judgement, not backed by measurements.

| Criterion | 2 layers | 4 layers |
|---|---|---|
| Signals | only USB full speed (12 Mbit/s), short QSPI at ~60 MHz, UART at 3.7 Mbit/s; no controlled impedance needed | continuous ground plane, better return paths |
| Isolation | the isolation gap has to be kept clear on two layers only, easy to check | inner layers must be separated too; the distance through the prepreg (inner layer to inner layer) needs an additional assessment |
| EMC | ground areas per domain on both sides plus vias; sufficient for low-speed/full-speed devices (experience from the original DeskHop, also 2 layers) | better, especially for emissions |
| Cost | cheapest JLC class | surcharge for the board; assembly is the same |
| Manufacturing | standard rules (0.15/0.15 mm, via 0.3/0.6 mm) | same |

Conclusion: 4 layers bring no necessary advantage for these signals, but make the prototype more expensive and the isolation distances harder to verify. If the prototype shows EMC or signal problems (e.g. PIO-USB errors with long cables), a 4-layer version would be the first step.
