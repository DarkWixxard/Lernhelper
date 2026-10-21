// ============================================================
// GEHÄUSE FÜR DEN LERNHELPER (CYD 2,8") MIT AKKU
//
// Zwei Teile, mit 4 Schrauben M2 x 10 verbunden:
//
//   VORNE   Rahmen mit Fenster für das Display
//   HINTEN  Schale mit Platz für Akku, Lademodul, 5-V-Wandler
//           und Schiebeschalter
//
//        Seitenansicht (Schnitt):
//
//        ┌──────────── Fenster ───────────┐
//   ═════╧════════════════════════════════╧═══  vorne (Deckel)
//        [  Display (Touch)               ]
//   ─────────── Platine (CYD) ────────────────  ← Trennfuge
//        [ Bauteile auf der Rückseite     ]
//        [ Akku        ] [Lader][5V] [Schalter]
//   ══════════════════════════════════════════  hinten (Boden)
//
// Die Platine wird zwischen den beiden Teilen eingeklemmt:
// Vorne drückt der Rahmen auf den Rand des Displays, hinten
// drücken vier Stützen auf die Ecken der Platine. Die Bohrungen
// der Platine werden nicht gebraucht.
//
// BENUTZUNG
//   1. OpenSCAD installieren (kostenlos, openscad.org)
//   2. Diese Datei öffnen
//   3. Die Maße im Abschnitt "MASSE ZUM NACHMESSEN" prüfen
//   4. Unten bei "teil" auswählen, was gezeigt werden soll
//   5. F6 (Rendern), dann Datei > Exportieren > STL
//
// Alle Maße in Millimeter.
// ============================================================

// Was soll gezeigt bzw. exportiert werden?
//   "alles"   beide Teile auseinandergezogen (zum Anschauen)
//   "vorne"   Rahmen, liegt zum Drucken mit dem Fenster nach unten
//   "hinten"  Schale, liegt zum Drucken mit dem Boden nach unten
//   "test"    dünne Platte zum Prüfen, ob das Fenster über dem Bild liegt
teil = "alles";


// ------------------------------------------------------------
// MASSE ZUM NACHMESSEN (mit Lineal oder Messschieber)
// ------------------------------------------------------------
//
// "links" ist die kurze Platinenseite, an der der Micro-USB-
// Anschluss des CYD sitzt. "unten" ist die lange Seite, die zu
// dir zeigt, wenn das Bild richtig herum ist.

// Platine
platine_l = 86;      // Länge
platine_b = 50;      // Breite
platine_d = 1.6;     // Dicke

// Wie hoch steht das Display (mit Touchfolie) über der
// Vorderseite der Platine?
display_h = 4.6;

// Höchstes Bauteil auf der Rückseite der Platine
// (meist der USB-Anschluss oder die Stecker P1/P3)
bauteile_h = 4.5;

// Leuchtendes Bild: Größe und Mitte, gemessen von der linken
// bzw. unteren Platinenkante bis zur Mitte des Bildes
bild_l      = 60;
bild_b      = 45.5;
bild_mitte_x = 40;
bild_mitte_y = 25;

// Micro-USB des CYD (zum Programmieren): Mitte, gemessen von
// der unteren Platinenkante. Der Anschluss sitzt links.
usb_mitte_y = 25;


// ------------------------------------------------------------
// TEILE IM INNERN (aus der Einkaufsliste)
// ------------------------------------------------------------

// Li-Po-Akku 3,7 V, z. B. 604060 = 6 x 40 x 60 mm, 2000 mAh
akku_l = 60;
akku_b = 40;
akku_d = 6;

// Lademodul TP4056 mit USB-C und Schutzschaltung
lader_l = 28;        // in Richtung der USB-Buchse
lader_b = 17.5;
lader_d = 5;         // mit USB-Buchse

// 5-V-Wandler (z. B. Pololu U1V11F5, 11,4 x 10,2 mm)
wandler_l = 12;
wandler_b = 11;

// Schiebeschalter SS12D00 (Körper 8,6 x 3,6 mm, Hebel 4 mm)
schalter_l = 8.8;
schalter_b = 3.8;


// ------------------------------------------------------------
// GEHÄUSE
// ------------------------------------------------------------

rand    = 5.6;   // Wand außen herum (mit Platz für die Schrauben)
deckel  = 1.6;   // Dicke der Vorderseite
boden   = 1.6;   // Dicke der Rückseite
spiel   = 0.4;   // Luft um die Platine
extra   = 13;    // Platz rechts neben der Platine für Lader und Schalter
ecke_r  = 6;     // Rundung der Außenecken
fase    = 1.2;   // Schräge am Fensterrand (angenehmer zum Tippen)

// Schrauben M2 x 10
schraube_vor  = 1.7;   // Kernloch im vorderen Teil (Schraube schneidet ihr Gewinde)
schraube_loch = 2.4;   // Durchgang im hinteren Teil
schraube_kopf = 4.2;   // Senkung für den Kopf
schraube_abst = 1.9;   // Abstand der Schraube von der Innenecke (schräg)

$fn = 40;


// ------------------------------------------------------------
// ABGELEITETE MASSE (nicht ändern)
// ------------------------------------------------------------

innen_l = platine_l + 2 * spiel + extra;
innen_b = platine_b + 2 * spiel;
aussen_l = innen_l + 2 * rand;
aussen_b = innen_b + 2 * rand;

hoehe_vorne  = platine_d + display_h + 0.2 + deckel;
hoehe_hinten = boden + akku_d + 0.5 + bauteile_h;

// Ecke der Platine im Gehäuse
px = spiel;
py = spiel;

boden_z = -hoehe_hinten + boden;   // Oberseite des Bodens

echo(str("Gehäuse: ", aussen_l, " x ", aussen_b, " x ",
         hoehe_vorne + hoehe_hinten, " mm"));

schrauben = [
    [-schraube_abst, -schraube_abst],
    [innen_l + schraube_abst, -schraube_abst],
    [-schraube_abst, innen_b + schraube_abst],
    [innen_l + schraube_abst, innen_b + schraube_abst],
];


// ------------------------------------------------------------
// BAUSTEINE
// ------------------------------------------------------------

module abgerundet(l, b, h, r)
{
    translate([r, r, 0])
        linear_extrude(h)
            offset(r) square([l - 2 * r, b - 2 * r]);
}

module aussenform(z0, h)
{
    translate([-rand, -rand, z0])
        abgerundet(aussen_l, aussen_b, h, ecke_r);
}

// Fenster mit Schräge nach außen
module fenster()
{
    mx = px + bild_mitte_x;
    my = py + bild_mitte_y;
    z0 = hoehe_vorne - deckel - 0.01;
    hull()
    {
        translate([mx - bild_l / 2, my - bild_b / 2, z0])
            cube([bild_l, bild_b, 0.01]);
        translate([mx - bild_l / 2 - fase, my - bild_b / 2 - fase, hoehe_vorne])
            cube([bild_l + 2 * fase, bild_b + 2 * fase, 0.02]);
    }
    translate([mx - bild_l / 2, my - bild_b / 2, z0])
        cube([bild_l, bild_b, deckel + 0.1]);
}

// Niedrige Leisten, die ein Teil auf dem Boden festhalten
module halterung(x, y, l, b, h = 2)
{
    translate([x - 1, y - 1, boden_z])
        difference()
        {
            cube([l + 2, b + 2, h]);
            translate([1, 1, -0.1]) cube([l, b, h + 0.2]);
            // Ecken offen lassen, damit Kabel durchpassen
            translate([-0.1, -0.1, -0.1]) cube([4, 4, h + 0.2]);
            translate([l - 2, b - 2, -0.1]) cube([4.2, 4.2, h + 0.2]);
        }
}


// ------------------------------------------------------------
// LAGE DER TEILE IN DER SCHALE
// ------------------------------------------------------------
//
//   +-----------------------------------------------------+
//   |  +----------------------+      +--------+           |
//   |  |                      |      | 5V     |      [Sch]| ← Schalter
//   |  |        Akku          |      +--------+           |
//   |  |                      |   +------------------+    |
//   |  +----------------------+   |  Lader (TP4056)  |[C]| ← USB-C
//   |                             +------------------+    |
//   +-----------------------------------------------------+

akku_x = px + 1;
akku_y = (innen_b - akku_b) / 2;

lader_x = innen_l - lader_l - 0.3;   // USB-C bündig an der rechten Wand
lader_y = 6;

wandler_x = lader_x;
wandler_y = innen_b - wandler_b - 8;

schalter_y = innen_b - 11;           // Mitte des Schalters
schalter_z = boden_z + 1.8;   // Mitte des Hebels (Schalter liegt auf dem Boden)


// ------------------------------------------------------------
// VORNE
// ------------------------------------------------------------

module vorne()
{
    difference()
    {
        aussenform(0, hoehe_vorne);

        // Innenraum für Platine und Display
        translate([0, 0, -0.1])
            cube([innen_l, innen_b, hoehe_vorne - deckel + 0.1]);

        fenster();

        // Kernlöcher für die Schrauben
        for (s = schrauben)
            translate([s[0], s[1], -0.1])
                cylinder(d = schraube_vor, h = hoehe_vorne - 1);
    }
}


// ------------------------------------------------------------
// HINTEN
// ------------------------------------------------------------

module hinten()
{
    difference()
    {
        union()
        {
            difference()
            {
                aussenform(-hoehe_hinten, hoehe_hinten);
                translate([0, 0, boden_z])
                    cube([innen_l, innen_b, hoehe_hinten]);
            }

            // Stützen unter den vier Platinenecken
            for (x = [px, px + platine_l - 4], y = [py, py + platine_b - 4.5])
                translate([x, y, boden_z])
                    cube([4, 4.5, -boden_z]);

            // Halterungen für Akku, Lader und Wandler
            halterung(akku_x, akku_y, akku_l, akku_b);
            halterung(lader_x, lader_y, lader_l, lader_b);
            halterung(wandler_x, wandler_y, wandler_l, wandler_b);

            // Führung für den Schalter innen an der rechten Wand
            translate([innen_l - 4.5, schalter_y - schalter_l / 2 - 1.5, boden_z])
                difference()
                {
                    cube([4.5, schalter_l + 3, 6.5]);
                    translate([-0.1, 1.5, 0])
                        cube([4.2, schalter_l, 7]);
                }
        }

        // Schrauben: Durchgang und Senkung für den Kopf
        for (s = schrauben)
        {
            translate([s[0], s[1], -hoehe_hinten - 0.1])
                cylinder(d = schraube_loch, h = hoehe_hinten + 0.2);
            translate([s[0], s[1], -hoehe_hinten - 0.1])
                cylinder(d = schraube_kopf, h = hoehe_hinten - 4 + 0.1);
        }

        // USB-C des Laders (rechts)
        translate([innen_l - 0.1, lader_y + lader_b / 2, boden_z + 2.6])
            rotate([0, 90, 0])
                hull()
                    for (d = [-2.6, 2.6])
                        translate([0, d, 0]) cylinder(d = 4.6, h = rand + 0.2);

        // Hebel des Schalters (rechts)
        translate([innen_l - 0.1, schalter_y - 3.5, schalter_z - 1.5])
            cube([rand + 0.2, 7, 3]);

        // Micro-USB des CYD (links, direkt unter der Platine)
        translate([-rand - 0.1, py + usb_mitte_y - 6.5, -bauteile_h - 0.5])
            cube([rand + 0.2, 13, bauteile_h + 0.6]);

        // Beschriftung auf der Rückseite
        translate([aussen_l / 2 - rand, innen_b / 2, -hoehe_hinten - 0.1])
            mirror([1, 0, 0])
                linear_extrude(0.6)
                    text("LERNHELPER", size = 6, halign = "center", valign = "center",
                         font = "Liberation Sans:style=Bold");
    }
}


// ------------------------------------------------------------
// TEST: nur die Vorderseite, 1 mm dick
// ------------------------------------------------------------
//
// Auf das CYD legen: Liegt das Fenster genau über dem Bild?
// Wenn nicht, bild_mitte_x / bild_mitte_y anpassen.

module test()
{
    difference()
    {
        aussenform(0, 1);
        translate([px + bild_mitte_x - bild_l / 2, py + bild_mitte_y - bild_b / 2, -0.1])
            cube([bild_l, bild_b, 1.2]);
        // Umriss der Platine zum Anlegen
        translate([px, py, 0.6])
            difference()
            {
                cube([platine_l, platine_b, 1]);
                translate([0.6, 0.6, -0.1]) cube([platine_l - 1.2, platine_b - 1.2, 1.2]);
            }
    }
}


// ------------------------------------------------------------
// AUSGABE
// ------------------------------------------------------------

if (teil == "vorne")
{
    // Zum Drucken umdrehen: Fenster liegt auf dem Druckbett
    translate([0, innen_b, hoehe_vorne]) rotate([180, 0, 0]) vorne();
}
else if (teil == "hinten")
{
    translate([0, 0, hoehe_hinten]) hinten();
}
else if (teil == "nichts")
{
    // nichts zeigen (wird von der Ansicht mit allen Teilen benutzt)
}
else if (teil == "test")
{
    test();
}
else
{
    // Auseinandergezogen zum Anschauen
    color("SteelBlue") translate([0, 0, 14]) vorne();
    color("LightGray") hinten();
    // Akku und Module angedeutet
    color("Orange", 0.8) translate([akku_x, akku_y, boden_z + 0.2]) cube([akku_l, akku_b, akku_d]);
    color("Green", 0.8) translate([lader_x, lader_y, boden_z + 0.2]) cube([lader_l, lader_b, lader_d]);
    color("Purple", 0.8) translate([wandler_x, wandler_y, boden_z + 0.2]) cube([wandler_l, wandler_b, 3]);
    color("Gold", 0.6) translate([px, py, 7]) cube([platine_l, platine_b, platine_d]);
}
