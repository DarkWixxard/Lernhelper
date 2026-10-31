// ============================================================
// GEHÄUSE FÜR DEN LERNHELPER (WAVESHARE ESP32-S3-TOUCH-LCD-4.3)
// MIT AKKU
//
// Das Waveshare-Board lädt den Akku selbst (Buchse "BAT") und
// macht daraus 5 V. Im Gehäuse sind deshalb nur:
//   - der Akku
//   - ein Schiebeschalter in der Plus-Leitung des Akkus
//   - zwei Widerstände für die Akkuanzeige
//
// Zwei Teile, mit 4 Schrauben M2 x 10 verbunden:
//
//   VORNE   Rahmen mit Fenster für das Display
//   HINTEN  Schale mit Fach für den Akku und Halter für den Schalter
//
//        Seitenansicht (Schnitt):
//
//        ┌──────────── Fenster ───────────┐
//   ═════╧════════════════════════════════╧═══  vorne (Deckel)
//        [  Display mit Touch-Glas         ]
//   ─────────── Platine ──────────────────────  ← Trennfuge
//        [ Bauteile und Stecker hinten     ]
//        [           Akku          ]  [Schalter]
//   ══════════════════════════════════════════  hinten (Boden)
//
// Das Board hat an den Ecken der Rückseite vier angelötete
// Abstandshalter aus Messing mit Gewinde. Die Schale steht mit vier
// Säulen darauf und wird mit 4 Schrauben M2,5 von außen daran
// festgeschraubt. Vorne hält der Rahmen den Rand des Touch-Glases.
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
// Board mit dem Display nach vorne so hinlegen, dass die beiden
// USB-C-Buchsen an der LINKEN Kante sind. "Links" und "unten"
// beziehen sich auf diese Lage. Unten ist dann die Kante mit den
// Tastern BOOT und RESET und dem Kartenhalter der SD-Karte.

// Board (Touch-Version laut Waveshare: 106,1 x 67,8 mm)
platine_l = 106.1;
platine_b = 67.8;
platine_d = 1.6;

// Wie hoch steht das Display mit Touch-Glas über der Vorderseite
// der Platine?
display_h = 4.8;

// Höchstes Bauteil über dem Akku (Stecker, USB-C, Taster).
// Die Steckbrücken bei "CAN" und "RS-485" sind höher (8,5 mm),
// liegen aber neben dem Akku und stören nicht.
bauteile_h = 6.0;

// Abstandshalter aus Messing an den Ecken der Rückseite:
// Höhe von der Platine bis zum Ende (BITTE NACHMESSEN!) und
// Abstand ihrer Mitte von den Kanten des Boards.
stift_h    = 6.0;
stift_abst = 3.7;

// Leuchtendes Bild (4,3": 95,04 x 53,86 mm): Mitte, gemessen von
// der linken bzw. unteren Kante des Boards
bild_l       = 95.5;
bild_b       = 54.5;
bild_mitte_x = 53;
bild_mitte_y = 31.5;   // laut Waveshare-Zeichnung: Rand 4,35 mm an der Kante
                       // mit BOOT/RESET/SD, 9,09 mm an der gegenüberliegenden
                       // (vorher 33,9: Fenster lag 2,4 mm zu weit oben)

// Öffnungen für die zwei USB-C-Buchsen "UART" und "USB".
// Seite: "links", "rechts", "oben" oder "unten".
// Mitten: Abstand von der unteren (bzw. linken) Kante des Boards.
usb_seite  = "links";
usb_mitten = [12.9, 32.9];   // laut Waveshare-Zeichnung
usb_breite = 14;   // großzügig, passt auch für dicke Stecker

// Löcher im Boden für die Taster BOOT und RESET. Sie sitzen hinten
// an der unteren Kante (laut Zeichnung linke Kante 44,1 bzw. 55,2 mm
// von links). Man drückt sie mit einem Zahnstocher oder einer
// aufgebogenen Büroklammer durch ein Röhrchen, das bis kurz vor den
// Taster reicht.
taster_x     = [47.6, 58.7];  // Mitten, von der linken Kante
taster_y     = 2.8;           // Mitte, von der unteren Kante
taster_loch  = 3.0;
taster_h     = 6.5;           // Platz zwischen Platine und Röhrchen
                              // (Röhrchen endet 7,5 mm hinter der Platine,
                              // ist also nur 5 mm hoch)

// Schlitz für die microSD-Karte (für die SD-Karten-Version).
// Der Kartenhalter sitzt hinten an derselben Kante wie die Taster
// BOOT und RESET, rechts neben dem Flachkabel des Displays.
// Laut Zeichnung von Waveshare liegt seine Öffnung 75 bis 91 mm von
// der linken Kante entfernt. sd_mitte: Mitte, von der linken Kante.
sd_seite  = "unten";
sd_mitte  = 83;
sd_breite = 16;    // Karte ist 11 mm breit, Rest ist Luft
sd_tiefe  = 3.5;   // wie weit der Schlitz hinter die Platine reicht
// Mulde außen am Schlitz, damit man die Karte mit dem Fingernagel
// (oder einem Zahnstocher) erreicht: so breit und so tief in die Wand
mulde_breite = 26;
mulde_tiefe  = 2.5;


// ------------------------------------------------------------
// TEILE IM INNERN
// ------------------------------------------------------------

// Li-Po-Akku 3,7 V. Vorgabe: 605080 = 6 x 50 x 80 mm, ca. 3000 mAh.
// Größter Akku, der mit Schalter passt: 6 x 60 x 90 mm.
akku_l = 80;
akku_b = 50;
akku_d = 6;

// Schiebeschalter SS12D00 (Körper 8,6 x 3,6 mm, Hebel 4 mm),
// sitzt innen an der unteren Wand, rechts vom Akku.
// schalter_x: Mitte, gemessen von der linken Kante.
schalter_l = 8.8;
schalter_b = 3.8;
schalter_x = 91;


// ------------------------------------------------------------
// GEHÄUSE
// ------------------------------------------------------------

rand    = 5.0;   // Wand außen herum (mit Platz für die Schrauben)
deckel  = 1.6;   // Dicke der Vorderseite
boden   = 1.6;   // Dicke der Rückseite
spiel   = 0.4;   // Luft um das Board
ecke_r  = 6;     // Rundung der Außenecken
fase    = 1.6;   // Schräge am Fensterrand
kante_r = 2.0;   // Rundung der Außenkanten vorne und hinten
fuge_r  = 0.6;   // kleine Rundung an der Fuge zwischen den Teilen

// Schrauben M2 x 10 (Rahmen an Schale)
schraube_vor  = 1.9;   // Kernloch im vorderen Teil (gedruckt wird es enger)
schraube_loch = 2.4;   // Durchgang im hinteren Teil
schraube_kopf = 4.2;   // Senkung für den Kopf
schraube_abst = 1.8;   // Abstand der Schraube von der Innenecke (schräg)

// Schrauben M2,5 (Schale an die Abstandshalter des Boards)
saeule_d      = 8.0;   // Säule unter jedem Abstandshalter
stift_loch    = 2.9;   // Durchgang für M2,5
stift_kopf    = 5.2;   // Senkung für den Kopf (Zylinderkopf ist 4,5 mm breit)
stift_senk    = 2.8;   // so tief ist die Senkung (Kopf ist 2,5 mm hoch)

$fn = 40;


// ------------------------------------------------------------
// ABGELEITETE MASSE (nicht ändern)
// ------------------------------------------------------------

innen_l = platine_l + 2 * spiel;
innen_b = platine_b + 2 * spiel;
aussen_l = innen_l + 2 * rand;
aussen_b = innen_b + 2 * rand;

hoehe_vorne  = platine_d + display_h + 0.2 + deckel;
hoehe_hinten = boden + akku_d + 0.5 + bauteile_h;

px = spiel;
py = spiel;
boden_z = -hoehe_hinten + boden;

echo(str("Gehäuse: ", aussen_l, " x ", aussen_b, " x ",
         hoehe_vorne + hoehe_hinten, " mm"));

// Mitte der Abstandshalter (im Gehäuse gemessen)
stifte = [
    [px + stift_abst, py + stift_abst],
    [px + platine_l - stift_abst, py + stift_abst],
    [px + stift_abst, py + platine_b - stift_abst],
    [px + platine_l - stift_abst, py + platine_b - stift_abst],
];
saeule_h = -boden_z - stift_h;    // vom Boden bis zum Abstandshalter

// Länge der Schrauben M2,5: durch Boden und Säule, 3 mm ins Gewinde
echo(str("Schrauben fürs Board: M2,5 x ", floor(boden + saeule_h - stift_senk + 3), " (oder die nächste Länge darunter)"));
if (saeule_h < 2)
    echo("ACHTUNG: Abstandshalter so hoch, dass keine Säule mehr passt!");

schrauben = [
    [-schraube_abst, -schraube_abst],
    [innen_l + schraube_abst, -schraube_abst],
    [-schraube_abst, innen_b + schraube_abst],
    [innen_l + schraube_abst, innen_b + schraube_abst],
];

// Akku links, damit rechts Platz für Schalter, Kabel und den
// Stecker in "BAT" bleibt
akku_x = 2;
akku_y = (innen_b - akku_b) / 2;

if (akku_x + akku_l + 1 > schalter_x - schalter_l / 2 - 1.5)
    echo("ACHTUNG: Akku zu lang, er stößt an den Schalter und den Stecker BAT!");
if (akku_y < 1 + stift_abst + saeule_d / 2)
    echo("ACHTUNG: Akku zu breit, er stößt an die Säulen!");


// ------------------------------------------------------------
// BAUSTEINE
// ------------------------------------------------------------

module abgerundet(l, b, h, r)
{
    translate([r, r, 0])
        linear_extrude(h)
            offset(r) square([l - 2 * r, b - 2 * r]);
}

// Außenform mit gerundeten Kanten unten (r_unten) und oben (r_oben).
// Die Rundung wird aus dünnen Scheiben zusammengesetzt (hull), die
// zum Rand hin immer kleiner werden: ein Viertelkreis.
module aussenform(z0, h, r_unten = 0, r_oben = 0)
{
    schritte = 8;
    module scheibe(z, einzug)
        translate([-rand + einzug, -rand + einzug, z0 + z])
            abgerundet(aussen_l - 2 * einzug, aussen_b - 2 * einzug, 0.01, ecke_r - einzug);
    hull()
    {
        translate([-rand, -rand, z0 + r_unten])
            abgerundet(aussen_l, aussen_b, h - r_unten - r_oben, ecke_r);
        for (i = [0 : schritte])
        {
            a = 90 * i / schritte;
            if (r_unten > 0) scheibe(r_unten - r_unten * sin(a), r_unten - r_unten * cos(a));
            if (r_oben > 0)  scheibe(h - r_oben + r_oben * sin(a) - 0.01, r_oben - r_oben * cos(a));
        }
    }
}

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

// Niedrige Leisten, die den Akku auf dem Boden festhalten
module halterung(x, y, l, b, h = 2)
{
    translate([x - 1, y - 1, boden_z])
        difference()
        {
            cube([l + 2, b + 2, h]);
            translate([1, 1, -0.1]) cube([l, b, h + 0.2]);
            translate([-0.1, -0.1, -0.1]) cube([5, 5, h + 0.2]);
            translate([l - 3, b - 3, -0.1]) cube([5.2, 5.2, h + 0.2]);
        }
}

// Flache Mulde außen in einer Seitenwand (nur "unten" wird gebraucht)
module wand_mulde(mitte, breite, tiefe, z_unten, z_oben)
{
    translate([px + mitte - breite / 2, -rand - 0.1, z_unten])
        cube([breite, tiefe + 0.1, z_oben - z_unten]);
}

// Öffnung in einer Seitenwand, direkt hinter der Platine
module wand_oeffnung(seite, mitte, breite, z_unten, z_oben)
{
    h = z_oben - z_unten;
    if (seite == "unten")
        translate([px + mitte - breite / 2, -rand - 0.1, z_unten]) cube([breite, rand + 0.2, h]);
    else if (seite == "oben")
        translate([px + mitte - breite / 2, innen_b - 0.1, z_unten]) cube([breite, rand + 0.2, h]);
    else if (seite == "links")
        translate([-rand - 0.1, py + mitte - breite / 2, z_unten]) cube([rand + 0.2, breite, h]);
    else
        translate([innen_l - 0.1, py + mitte - breite / 2, z_unten]) cube([rand + 0.2, breite, h]);
}


// ------------------------------------------------------------
// VORNE
// ------------------------------------------------------------

module vorne()
{
    difference()
    {
        aussenform(0, hoehe_vorne, fuge_r, kante_r);
        translate([0, 0, -0.1])
            cube([innen_l, innen_b, hoehe_vorne - deckel + 0.1]);
        fenster();
        for (s = schrauben)
            translate([s[0], s[1], -0.1])
                cylinder(d = schraube_vor, h = hoehe_vorne - 1);
        // Der USB-Stecker ist dicker als die Buchse und ragt etwas
        // über die Platine hinaus
        for (m = usb_mitten)
            wand_oeffnung(usb_seite, m, usb_breite, -0.1, platine_d + 0.8);
        // Mulde am SD-Schlitz geht ein Stück in den Rahmen hinein
        wand_mulde(sd_mitte, mulde_breite, mulde_tiefe, -0.1, 2);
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
                aussenform(-hoehe_hinten, hoehe_hinten, kante_r, fuge_r);
                translate([0, 0, boden_z])
                    cube([innen_l, innen_b, hoehe_hinten]);
            }

            // Säulen unter den Abstandshaltern des Boards
            for (s = stifte)
                translate([s[0], s[1], boden_z - 0.1])
                    cylinder(d = saeule_d, h = saeule_h + 0.1);

            halterung(akku_x, akku_y, akku_l, akku_b);

            // Röhrchen vom Boden bis kurz vor die Taster BOOT und RESET
            for (x = taster_x)
                translate([px + x, py + taster_y, boden_z - 0.1])
                    cylinder(d = taster_loch + 2.4, h = -boden_z - taster_h - 1 + 0.1);

            // Führung für den Schalter innen an der unteren Wand
            translate([schalter_x - schalter_l / 2 - 1.5, 0, boden_z])
                difference()
                {
                    cube([schalter_l + 3, 4.5, 6.5]);
                    translate([1.5, -0.1, 0])
                        cube([schalter_l, 4.7, 7]);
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

        // Schrauben M2,5 durch Boden und Säulen in die Abstandshalter
        for (s = stifte)
        {
            translate([s[0], s[1], -hoehe_hinten - 0.1])
                cylinder(d = stift_loch, h = hoehe_hinten);
            translate([s[0], s[1], -hoehe_hinten - 0.1])
                cylinder(d = stift_kopf, h = stift_senk + 0.1);
        }

        // Die zwei USB-C-Buchsen des Boards
        for (m = usb_mitten)
            wand_oeffnung(usb_seite, m, usb_breite, -bauteile_h - 0.5, 0.1);

        // microSD-Karte: Schlitz durch die Wand und Mulde außen.
        // Liegt über dem Schlitz für den Schalter, beide stören sich nicht.
        wand_oeffnung(sd_seite, sd_mitte, sd_breite, -sd_tiefe, 0.1);
        wand_mulde(sd_mitte, mulde_breite, mulde_tiefe, -sd_tiefe - 3, 0.1);

        // Hebel des Schalters (untere Wand). Der Schalter liegt auf
        // dem Boden, sein Hebel sitzt 1,8 mm darüber.
        translate([schalter_x - 3.5, -rand - 0.1, boden_z + 0.3])
            cube([7, rand + 0.2, 3]);

        // Löcher für BOOT und RESET durch Boden und Röhrchen
        for (x = taster_x)
            translate([px + x, py + taster_y, -hoehe_hinten - 0.1])
                cylinder(d = taster_loch, h = hoehe_hinten);

        // Beschriftung auf der Rückseite
        for (i = [0, 1])
            translate([px + taster_x[i], py + taster_y + 4.2, -hoehe_hinten - 0.1])
                mirror([1, 0, 0])
                    linear_extrude(0.6)
                        text(i == 0 ? "BOOT" : "RST", size = 2.2, halign = "center", valign = "center",
                             font = "Liberation Sans:style=Bold");
        translate([innen_l / 2, innen_b / 2, -hoehe_hinten - 0.1])
            mirror([1, 0, 0])
                linear_extrude(0.6)
                    text("LERNHELPER", size = 8, halign = "center", valign = "center",
                         font = "Liberation Sans:style=Bold");
    }
}


// ------------------------------------------------------------
// TEST: nur die Vorderseite, 1 mm dick
// ------------------------------------------------------------

module test()
{
    difference()
    {
        aussenform(0, 1);
        translate([px + bild_mitte_x - bild_l / 2, py + bild_mitte_y - bild_b / 2, -0.1])
            cube([bild_l, bild_b, 1.2]);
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
    color("SteelBlue") translate([0, 0, 16]) vorne();
    color("LightGray") hinten();
    color("Orange", 0.8) translate([akku_x, akku_y, boden_z + 0.2]) cube([akku_l, akku_b, akku_d]);
    color("Gold", 0.6) translate([px, py, 8]) cube([platine_l, platine_b, platine_d]);
}
