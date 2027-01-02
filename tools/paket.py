#!/usr/bin/env python3
"""Erzeugt release/SHA256SUMS und release/INHALT.md (Inventar mit Größe, Prüfsumme, Zweck und Evidenzstufe)."""
import os, hashlib, json, datetime

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REL = os.path.join(ROOT, "release")

ZWECK = [
    ("fertigung/gerber_jlc.zip", "Gerber + drill data for JLCPCB (upload)", "exported from KiCad, DRC see test report"),
    ("fertigung/gerber/", "single Gerber/Excellon/drill map files", "exported"),
    ("fertigung/bom_jlc.csv", "parts list in JLC format (LCSC numbers)", "generated from the design source"),
    ("fertigung/cpl_jlc.csv", "placement data (pick & place)", "rotations checked in the JLC placement view on 18 December 2026"),
    ("fertigung/drehlagen_pruefliste.md", "rotation checklist (German)", "generated"),
    ("doku/schaltplan.pdf", "schematic", "ERC checked"),
    ("doku/bestueckung_oben.pdf", "assembly drawing", "exported"),
    ("doku/kupfer_", "copper layers as PDF", "exported"),
    ("doku/ansicht_", "3D views", "rendered"),
    ("doku/kec.step", "3D model", "exported"),
    ("firmware/", "firmware images (UF2/BIN/ELF)", "compiled, tested on a PC"),
]


def sha(p):
    h = hashlib.sha256()
    with open(p, "rb") as f:
        for b in iter(lambda: f.read(1 << 20), b""):
            h.update(b)
    return h.hexdigest()


files = []
for d, _, fs in os.walk(REL):
    for f in fs:
        p = os.path.join(d, f)
        r = os.path.relpath(p, REL)
        if r in ("SHA256SUMS", "INHALT.md"):
            continue
        files.append(r)
files.sort()
sums = [(r, sha(os.path.join(REL, r)), os.path.getsize(os.path.join(REL, r))) for r in files]
open(os.path.join(REL, "SHA256SUMS"), "w").write("".join(f"{h}  {r}\n" for r, h, _ in sums))

drc = json.load(open(os.path.join(ROOT, "build", "drc.json")))
err = sum(1 for x in drc["violations"] if x["severity"] == "error")
unc = len(drc["unconnected_items"]); par = len(drc["schematic_parity"])
L = ["# KEC rev. C3: package contents\n",
     f"As of {datetime.date.today().isoformat()}. Checksums: `SHA256SUMS` (verify with `sha256sum -c SHA256SUMS`).\n",
     "## Status\n",
     f"- Board: DRC {err} errors, {unc} unconnected items, {par} parity deviations (KiCad 9, details in `docs/pruefbericht.md`, German).",
     "- Ready to order prototypes **only if the three values above are 0** and the rotations have been checked in the JLC preview.",
     "- Five prototypes were delivered on 28 December 2026, one of them has the wire bridge and was tested with two PCs.",
     "- Voltages and currents have not been measured with instruments yet; see `docs/inbetriebnahme.md` for the test plan.\n",
     "## Files\n", "| File | Size | SHA256 (start) | Purpose | Status |", "|---|---|---|---|---|"]
for r, h, s in sums:
    z = next(((a, b) for k, a, b in ZWECK if r.startswith(k)), ("", ""))
    L.append(f"| `{r}` | {s:,} B | `{h[:12]}` | {z[0]} | {z[1]} |")
open(os.path.join(REL, "INHALT.md"), "w").write("\n".join(L) + "\n")
print(f"{len(sums)} Dateien, DRC-Fehler {err}, nicht verbunden {unc}, Parität {par}")
