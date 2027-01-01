# Ordering from JLCPCB: KEC rev. C3 (assembled)

> **Rev. C3 has a known hardware fault.** Side A needs a [wire bridge](rework-side-a.md) after delivery, otherwise the USB connection on
> "PC A" drops. JLCPCB does not do this rework. Order only if you can solder it yourself, or wait for the next revision. Do not order 20 pieces of rev. C3.

**Recommendation: order in two stages.** Stage 1: 5 assembled prototypes
(PCB Qty 5, PCBA Qty 5), then work through the test plan `docs/inbetriebnahme.md`, especially M8a (module voltage during
changeover < 6.0 V) and M10 (voltage at the input device). Stage 2: 20 pieces of a corrected revision, provided the
measurements are fine. Anyone who orders 20 right away takes the risk that one mistake affects all 20.

You order and pay in your own JLCPCB account. All files are in `release/fertigung/`.
Options and prices on the JLC site can change; what the site shows when you order is what counts.

Checked against the real site: prototype order on 10 December 2026 (English site, prices in EUR).

## 1. Board

1. jlcpcb.com → "Order Now" → upload **`gerber_jlc.zip`**. For an existing project: "My Account → Projects", open the project.
2. Check: "Detected 2 layer board of 54×60mm". In the preview "PC A"/"PC B" at the top, "Tastatur/Maus" at the bottom, isolation gap in the middle, "DeskHop-C C3" on the bottom side (mirrored in the preview, which is correct).
3. Settings (only those in bold differ from the defaults):

| Field | Value | Reason |
|---|---|---|
| Base Material / Layers | FR-4 / 2 | |
| Dimensions | 60 × 54 mm | detected from the outline |
| PCB Qty | 5 (prototypes) or 20 | |
| Product Type | Industrial/Consumer electronics | |
| Different Design / Delivery Format | 1 / Single PCB | |
| PCB Thickness | 1.6 mm | |
| PCB Color / Silkscreen | Green / White | green is cheapest and fastest |
| Material Type | FR4 TG135 | |
| **Surface Finish** | **LeadFree HASL** (default is OSP) | OSP stores badly and is hard to rework; HASL about +€1.10 |
| Outer Copper Weight | 1 oz | |
| Via Covering | Tented | |
| Min via hole size | 0.3mm/(0.4/0.45mm) | vias with 0.3 mm holes, no surcharge |
| Board Outline Tolerance | ±0.2mm | the case has 0.4 mm clearance |
| **Confirm Production file** | **Yes** (about €0.96) | JLC adds edge rails (see 2.) and submits the changed file for approval |
| Mark on PCB | Remove Mark | offered without surcharge |
| Electrical Test | Flying Probe Fully Test | |
| other high-spec options | No | |

## 2. Assembly (PCB Assembly)

Turn on **PCB Assembly**. The default is "Economic"; the fields change after switching to Standard.

| Field | Value | Reason |
|---|---|---|
| **PCBA Type** | **Standard** | converters PS301/PS302 are through-hole parts (hand soldering) |
| Assembly Side | Top Side | |
| PCBA Qty | 5 or 20 | |
| Edge Rails/Fiducials | Added by JLCPCB | Standard PCBA requires ≥ 70 mm per side, JLC enlarges to 70 × 70 mm |
| **Confirm Parts Placement** | **Yes** (about €0.41) | part rotations are submitted for approval before soldering |
| Stencil/Fixture Storage | No | |
| Parts Selection | By Customer (Self-Service) | LCSC numbers are in the BOM |
| **Depanel boards & edge rail before delivery** | **Yes** (about €3, charged later) | clean single boards for the case |
| **Assembly remark** | **Yes**, text below (price "Quote after review") | the USB connectors overhang the edge and must not collide with the edge rail |
| other Advanced Options | No (Packaging: Antistatic bubble film, Solder Paste: High temp.) | |

Text for "Assembly remark":

```
USB connectors J101/J201 (top edge) and J102/J202 (bottom edge) overhang the board edge by up to 1.5 mm. Please leave a gap/milled slot between board and edge rails at these connectors. Please remove edge rails before delivery.
```

Leave the stencil switch off. Tick the assembly terms → **NEXT**.

## 3. Parts list and placement data

1. Tab "Bill of Materials": upload **`bom_jlc.csv`** and **`cpl_jlc.csv`** ("Upload BOM/CPL").
2. Expected: "28 parts detected". Compare all LCSC numbers with the BOM.
3. **J102/J202 USB-A (C2880618)** appears with quantity 0, a yellow ⓘ and **no tick**: "The processing of this component is difficult. A special component fee of €0.0275 per piece will be charged." (Assembly difficulty: High). **Tick it**; the quantity changes to 10. Without the tick the connectors are not assembled. Do not buy the single part from a third-party seller offered below it.
4. Tab **"Component Placements": mandatory check before paying** (see section 3a). If the preview stays empty,
   do **not** continue ordering: reload the page, use another browser or come back later.

## 3a. Checking the placement preview before paying (mandatory)

Background: rev. C2 was ordered on 10 December 2026 although this preview had stayed empty. In the preview that loaded later,
converters PS301/PS302 overlapped by 3.5 mm (custom footprint not compared with the datasheet). The order was
cancelled. The preview is the only view with JLC's own part models and therefore the only independent
cross-check of our footprints, rotations and offsets.

1. Take screenshots of the whole top side in 2D and 3D.
2. Click each row of the list on the right and take an enlarged screenshot (magnifier, at least 3 steps), at least for:
   U104/U204, U102/U202, U101/U201, U103/U203, U105/U205, U106–U109/U206–U209, U301, PS301/PS302, J101/J201, J102/J202,
   D101/D201, Y101/Y201.
3. Check (with `drehlagen_pruefliste.md` and a pad overlay):
   - pin 1 dot of the JLC model on our pad 1 (square pad or triangle on the silkscreen),
   - model centred on the pads (no offset),
   - **no overlapping component bodies (pink outlines)**,
   - connectors with the plug side towards the edge, LED cathode as printed.
4. Only when every item is ticked off: "Quote & Order". Deviations: correct `tools/jlc_korrekturen.csv` or the footprint,
   run `tools/export.sh`, upload again and check again.

## 4. Quote, cart, checkout

Prototype order (5 pieces, 10 December 2026):

| Item | € |
|---|---|
| Boards (incl. HASL, Confirm Production file) | 5.73 |
| Setup 23.62 + stencil 7.59 | 31.21 |
| Components (28 items) | 47.57 |
| Feeder fee (Extended parts) | 38.39 |
| SMT, hand soldering, manual assembly, packaging, Confirm Placement, special fee USB-A | 9.47 |
| **Goods** | **132.37** |
| Shipping DHL Express (2–4 working days) | 25.24 |
| Customs & taxes (charged at checkout, nothing more due on delivery) | 29.95 |
| Payment fee (PayPal 2.82; Google Pay/Klarna 1.87; card not stated) | 1.87–2.82 |
| **Total** | **about €190** + Depanel about €3 charged later and possibly the remark |

About €70 are fixed costs per order (setup, stencil, feeder), so 20 pieces cost much less than four times as much.

1. Choose a "Product Description" for customs (e.g. Research/Education/DIY) → **SAVE TO CART**.
2. Cart: **tick** the item, otherwise the total shows €0 → **Secure Checkout**.
3. Address → Continue → shipping DHL Express → payment method. Before that, check "Promotional Code" or coupons for a valid voucher (€18.35 and €13.76 were offered).
4. Leave "Order refunds to your JLC Balance" empty (refund through the original payment method).

## 5. Approvals after payment (mandatory)

JLC submits two approvals (by email and in "Order History"). Do not confirm them unchecked:

1. **Production file:** panel with edge rails. Check for a gap or milled slot at the overhanging USB connectors at the top and bottom.
2. **Parts Placement:** rotations according to **`drehlagen_pruefliste.md`** (German), tick off every row. In particular:

| Part | What to look for |
|---|---|
| U104/U204 RP2040 | dot on the package at the pin 1 corner (triangle on the silkscreen) |
| U102/U202 TPS2116 (SOT-583) | no experience value; pin 1 = mark on the silkscreen |
| U101/U107/U201/U207, U103/U106/U108/U109 (+2xx) SOT-23 | experience value −90°; check the pin 1 side |
| U105/U205 flash, U301 ISO7721 (SOIC-8) | experience value 270° |
| J101/J201 USB-C | plug side towards the board edge |
| J102/J202 USB-A | plug side towards the edge (overhangs on purpose) |
| PS301/PS302 modules | pin 1 on the square pad; PS302 (top) is rotated by 180° relative to PS301 (below it); **the bodies face away from each other** (PS302 upwards, PS301 downwards) and do not overlap |
| D101/D201 LED | cathode as printed |
| Y101/Y201 crystal | pin 1 as printed (crystal with 4 pads, 2 of them ground) |

Object to misplaced parts in the approval. Permanent fix: adjust `tools/jlc_korrekturen.csv` and run `tools/export.sh`.

## 6. After delivery

Work through the test plan `docs/inbetriebnahme.md` (M1–M19) on **one** piece first: isolation check, voltages without load, flashing, then one-PC operation with keyboard/mouse.
