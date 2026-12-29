// KEC Rev. C3 – 3D-druckbares Gehäuse (Wanne + Deckel), OpenSCAD.
// Koordinaten der Platine wie in KiCad: Ursprung oben links, x nach rechts, y nach unten (y = 0: Kante mit den PCs).
// Im Modell liegt y = 0 hinten (große Y-Werte), die Tastatur/Maus-Kante vorne.
// Maße der Buchsen: Datenblätter HRO TYPE-C-31-M-12 (LCSC C165948) und XKB U231-091N-4BLRA00-S (C2880618).
// Höhe der Wandler F0505S-1WR3: 10 mm (LCSC C2992398). Alle Werte unten sind Einstellgrößen; nach dem ersten
// Probedruck prüfen (Stecker ganz einstecken, Deckel schließt, LED sichtbar).
//
// Ausgabe:  openscad -D 'teil="wanne"'  -o wanne.stl  kec-gehaeuse-clip.scad
//           openscad -D 'teil="deckel"' -o deckel.stl kec-gehaeuse-clip.scad
//           openscad -D 'teil="clip_probe"' -o clip_probe.stl kec-gehaeuse-clip.scad   (kleines Probestück mit einem Clip)
//           teil="alles" zeigt beides zusammen (Deckel angehoben), teil="platine" nur die Platinenhülle.

teil = "alles";

// Platine
PW = 60; PH = 54; PT = 1.6;          // Größe und Dicke (JLC 1,6 mm)
// Gehäuse
SPALT  = 0.4;    // Luft Platine – Innenwand
WAND   = 2.0;
BODEN  = 1.6;
DECKE  = 1.6;
UNTEN  = 4.0;    // Raum unter der Platine (Lötstifte der Module/USB-A ragen durch)
OBEN   = 12.0;   // Raum über der Platine (Wandler 10 mm hoch)
ABSATZ = 1.0;    // Randauflage unter der Platinenkante
$fn = 48;

// Zapfen durch die Löcher H301/H302 (3,2 mm, ohne Kupfer) in der Mitte des Trennstreifens: halten die Platine seitlich
LOECHER = [[30, 3.6], [30, 50.4]];
SAEULE_D = 6.5;                       // Sperrfläche um die Löcher: 7 mm
ZAPFEN_D = 2.9; ZAPFEN_H = 1.8;       // Durchmesser und Überstand über die Platine
ZAPFEN_LOCH_D = 3.5;                  // Gegenloch im Deckeldom
DOM_LUFT = 0.1;                       // Luft Deckeldom – Platine (Platinendicke +/- 10 %)

// Clipverschluss: Federzungen in den Seitenwänden des Deckels, rasten außen in die Wanne ein
CLIP_Y = [15, 43.8];                  // Mitten je Seite, Gehäusekoordinate y (vorne = 0)
CLIP_B = 9.0;                         // Breite der Zunge
CLIP_T = 1.6;                         // Dicke der Zunge (Wand 2,0)
CLIP_HAKEN = 0.7;                     // Überstand der Rastnase nach innen
CLIP_SCHLITZ = 0.5;                   // Schlitz neben der Zunge im Deckel, gleichzeitig Luft in der Wanne
CLIP_LUFT = 0.1;                      // Luft Zunge – Wanne (quer)
CLIP_LUFT_Z = 0.15;                   // Luft der Rastfläche (hoch)
CLIP_WURZEL = 2.6;                    // Abstand der Zungenwurzel von der Gehäuseoberseite

// LEDs D101/D201 (0603, rot), Mitte; Lichtschacht bis knapp über die LED
LEDS = [[22.0, 50.6], [38.0, 50.6]];
LICHT_D = 3.1;   // passend für 3-mm-Acrylstab (optional), sonst offenes Loch
LICHT_WAND = 0.8;
LICHT_ABSTAND = 1.2;   // Unterkante Schacht über der Platinenoberseite (LED 0603 ca. 0,8 mm hoch)

// Ports: [x-Mitte, Kante ("hinten" = y 0, "vorne" = y 54), Mittenhöhe über Platinenoberseite, Breite, Höhe]
// USB-C: Buchse 8,94 x 3,26 mm; Stecker-Umspritzung nach USB-C-Spezifikation höchstens 12,35 x 6,5 mm.
// USB-A: Buchse 14,5 x 7,0 mm, Öffnung 12,5 x 5,7 mm; übliche Steckerkörper bis ca. 16 x 8 mm.
PORTS = [
    [ 9.0, "hinten", 1.63, 13.0, 7.0, "PC A"],
    [53.0, "hinten", 1.63, 13.0, 7.0, "PC B"],
    [ 9.0, "vorne",  3.50, 17.0, 9.0, "Tastatur/Maus"],
    [51.0, "vorne",  3.50, 17.0, 9.0, "Tastatur/Maus"],
];

// abgeleitete Größen
AW = PW + 2 * (SPALT + WAND);            // Außenmaß x
AH = PH + 2 * (SPALT + WAND);            // Außenmaß y
Z_PU = BODEN + UNTEN;                    // Platinenunterseite
Z_PO = Z_PU + PT;                        // Platinenoberseite = Trennebene Wanne/Deckel
Z_TOP = Z_PO + OBEN + DECKE;             // Gesamthöhe
O = SPALT + WAND;                        // Versatz Platinenursprung im Gehäuse
function P(x, y) = [O + x, O + (PH - y)];   // Platinen- in Gehäusekoordinaten (y gespiegelt)

module port_ausschnitte() {
    for (p = PORTS) {
        c = P(p[0], p[1] == "hinten" ? 0 : PH);
        yy = p[1] == "hinten" ? AH - WAND - SPALT - 1 : -1;
        translate([c[0] - p[3] / 2, yy, Z_PO + p[2] - p[4] / 2])
            cube([p[3], WAND + SPALT + 2, p[4]]);
    }
}

// Profil im Schnitt x–z für die linke Seite (x = 0 außen); clips() spiegelt es auf die rechte Seite
module clips(breite) {
    for (s = [0, 1]) for (y = CLIP_Y)
        translate([s * AW, y, 0]) mirror([s, 0, 0])
            rotate([90, 0, 0]) translate([0, 0, -breite / 2]) linear_extrude(breite) children();
}

RAST_Z = 4.2;                          // Unterkante der Rastkante in der Wanne an der Zungenseite

// Aussparung in der Wanne: außen Platz für die Zunge, darunter die Tasche für die Rastnase, unten offen zum Aufhebeln
module clip_tasche() {
    g = CLIP_T + CLIP_LUFT; n = CLIP_T + CLIP_HAKEN + 0.3;
    polygon([[-1, -1], [g + 0.3, -1], [n, 1.6], [n, RAST_Z - 0.5], [g, RAST_Z], [g, Z_PU], [WAND + 0.01, Z_PU], [WAND + 0.01, Z_PO + 1], [-1, Z_PO + 1]]);
}
// Zunge mit Rastnase: unten Einführschräge, oben leicht schräge Rastfläche (lässt sich wieder öffnen)
module clip_zunge() {
    z = RAST_Z - CLIP_LUFT_Z; n = CLIP_T + CLIP_HAKEN;
    polygon([[0, 1.0], [0.8, 1.0], [n, 2.8], [n, z - 0.4], [CLIP_T, z], [CLIP_T, Z_TOP - CLIP_WURZEL - 1.0],
             [CLIP_T + 0.4, Z_TOP - CLIP_WURZEL], [CLIP_T + 0.4, Z_TOP - 1], [0, Z_TOP - 1]]);   // reicht in die Decke, damit alles ein Körper ist
}

module wanne() {
    difference() {
        union() {
            difference() {
                cube([AW, AH, Z_PO]);
                translate([WAND, WAND, BODEN]) cube([AW - 2 * WAND, AH - 2 * WAND, Z_PO]);
            }
            // Randauflage unter der Platinenkante
            difference() {
                translate([WAND, WAND, BODEN]) cube([AW - 2 * WAND, AH - 2 * WAND, UNTEN]);
                translate([O + ABSATZ, O + ABSATZ, BODEN - 1]) cube([PW - 2 * ABSATZ, PH - 2 * ABSATZ, UNTEN + 2]);
            }
            for (h = LOECHER) translate([each P(h[0], h[1]), 0]) {
                cylinder(d = SAEULE_D, h = Z_PU);
                cylinder(d = ZAPFEN_D, h = Z_PO + ZAPFEN_H - 0.6);
                translate([0, 0, Z_PO + ZAPFEN_H - 0.6]) cylinder(d1 = ZAPFEN_D, d2 = ZAPFEN_D - 1.0, h = 0.6);
            }
        }
        clips(CLIP_B + 2 * CLIP_SCHLITZ) clip_tasche();
        port_ausschnitte();
    }
}

// Symbole Tastatur und Maus statt Schrift: Linien und Stege rund 1 mm, damit sie beim Druck nicht zulaufen
SYM_L = 1.0;                           // Linienbreite
module rahmen(b, h, r) {
    difference() {
        offset(r) square([b - 2 * r, h - 2 * r], center = true);
        offset(max(r - SYM_L, 0.01)) square([b - 2 * max(r, SYM_L + 0.01), h - 2 * max(r, SYM_L + 0.01)], center = true);
    }
}
module symbol_tastatur() {             // 11,5 x 7,2 mm
    rahmen(11.5, 7.2, 1.3);
    for (i = [-1.5 : 1.5]) translate([i * 2.1, 1.05]) square(SYM_L + 0.1, center = true);
    translate([0, -1.05]) square([5.4, SYM_L + 0.1], center = true);
}
module symbol_maus() {                 // 5,8 x 8,6 mm und Kabel
    translate([0, -0.8]) {
        rahmen(5.8, 8.6, 2.8);
        translate([0, 1.5]) square([SYM_L, 2.2], center = true);
        translate([-SYM_L / 2, 3.8]) square([SYM_L, 2.1]);
    }
}
module symbole() {                     // zusammen 18,9 mm breit
    translate([-3.7, 0]) symbol_tastatur();
    translate([6.55, 0]) symbol_maus();
}

module deckel() {
    difference() {
        union() {
            difference() {
                translate([0, 0, Z_PO]) cube([AW, AH, OBEN + DECKE]);
                translate([WAND, WAND, Z_PO - 1]) cube([AW - 2 * WAND, AH - 2 * WAND, OBEN + 1]);
                // Freiraum um die Federzungen
                clips(CLIP_B + 2 * CLIP_SCHLITZ) translate([-1, Z_PO - 1]) square([WAND + 1.01, OBEN + DECKE + 1 - CLIP_WURZEL]);
            }
            clips(CLIP_B) clip_zunge();
            // Druckdome auf die Platine über den Befestigungslöchern
            for (h = LOECHER) translate([each P(h[0], h[1]), Z_PO + DOM_LUFT]) cylinder(d = SAEULE_D, h = OBEN - DOM_LUFT + 0.01);
            // Lichtschächte über den LEDs (schirmen Fremdlicht ab, führen das LED-Licht zur Deckeloberseite)
            for (l = LEDS) translate([each P(l[0], l[1]), Z_PO + LICHT_ABSTAND])
                cylinder(d = LICHT_D + 2 * LICHT_WAND, h = OBEN - LICHT_ABSTAND + 0.01);
        }
        for (h = LOECHER) translate([each P(h[0], h[1]), Z_PO - 1]) cylinder(d = ZAPFEN_LOCH_D, h = ZAPFEN_H + 1.6);
        for (l = LEDS) translate([each P(l[0], l[1]), Z_PO]) cylinder(d = LICHT_D, h = OBEN + DECKE + 1);
        port_ausschnitte();
        // Beschriftung (0,6 mm vertieft) auf der Deckeloberseite
        for (p = PORTS) {
            c = P(p[0], p[1] == "hinten" ? 5 : PH - 7);
            translate([c[0], c[1], Z_TOP - 0.6]) linear_extrude(1)
                if (p[5] == "Tastatur/Maus") symbole();
                else text(p[5], size = 4.0, halign = "center", valign = "center", font = "Liberation Sans:style=Bold");
        }
        for (k = [0, 1]) {
            c = P(LEDS[k][0] + (k == 0 ? 3.6 : -3.6), LEDS[k][1]);
            translate([c[0], c[1], Z_TOP - 0.6]) linear_extrude(1)
                text(k == 0 ? "A" : "B", size = 3.0, halign = "center", valign = "center", font = "Liberation Sans:style=Bold");
        }
    }
}

// Hüllkörper der Platine mit Buchsen und Wandlern (nur zur Kontrolle)
module platine() {
    color("darkgreen") difference() {
        translate([O, O, Z_PU]) cube([PW, PH, PT]);
        for (h = LOECHER) translate([each P(h[0], h[1]), Z_PU - 1]) cylinder(d = 3.2, h = PT + 2);
    }
    color("silver") for (p = PORTS) {
        usbc = p[3] < 15;
        w = usbc ? 8.94 : 14.5; h = usbc ? 3.26 : 7.0; l = usbc ? 7.35 : 14.2; vor = usbc ? 0.55 : 1.14;
        c = P(p[0], p[1] == "hinten" ? 0 : PH);
        translate([c[0] - w / 2, p[1] == "hinten" ? c[1] - l + vor : c[1] - vor, Z_PO]) cube([w, l, h]);
    }
    // Wandlerkörper nach Datenblatt (Stiftreihe 0,7 mm vor der Rückseite), Rev. C3: PS302 oben, PS301 darunter
    color("black") for (m = [[18.98, 7.55, 38.48, 13.55], [21.52, 17.75, 41.02, 23.75]]) {
        a = P(m[0], m[3]);
        translate([a[0], a[1], Z_PO]) cube([m[2] - m[0], m[3] - m[1], 10]);
    }
    color("red") for (l = LEDS) translate([each P(l[0], l[1]), Z_PO]) cylinder(d = 1.2, h = 0.8);
}

// Steckerkörper bis an die Buchsenfront (USB-C 12,35 x 6,5; USB-A 16 x 8), 15 mm lang – zur Kollisionsprüfung
module stecker() {
    for (p = PORTS) {
        usbc = p[3] < 15;
        w = usbc ? 12.35 : 16.0; h = usbc ? 6.5 : 8.0; vor = usbc ? 0.55 : 1.14;
        c = P(p[0], p[1] == "hinten" ? 0 : PH);
        translate([c[0] - w / 2, p[1] == "hinten" ? c[1] + vor : c[1] - vor - 15, Z_PO + p[2] - h / 2]) cube([w, 15, h]);
    }
}

// Probestück: je ein Stück Seitenwand von Wanne und Deckel in Drucklage nebeneinander
module clip_probe() {
    module stueck() { translate([-1, CLIP_Y[0] - 9, -1]) cube([9, 18, Z_TOP + 2]); }
    intersection() { wanne(); stueck(); }
    translate([20, 0, Z_TOP]) rotate([0, 180, 0]) intersection() { deckel(); stueck(); }
}

if (teil == "pruefung_teile") intersection() { wanne(); deckel(); }
else if (teil == "pruefung_auszug") intersection() { wanne(); translate([0, 0, 0.6]) deckel(); }   // muss sich überschneiden: Clips halten
else if (teil == "schnitt") intersection() { union() { color("silver") wanne(); color("orange") deckel(); platine(); } translate([-1, CLIP_Y[0], -1]) cube([AW + 2, AH, Z_TOP + 2]); }
else if (teil == "clip_probe") clip_probe();
else if (teil == "pruefung_platine") intersection() { union() { wanne(); deckel(); } platine(); }
else if (teil == "pruefung_stecker") intersection() { union() { wanne(); deckel(); } stecker(); }
else if (teil == "wanne") wanne();
else if (teil == "deckel") deckel();
else if (teil == "platine") platine();
else { wanne(); platine(); translate([0, 0, 15]) deckel(); }
