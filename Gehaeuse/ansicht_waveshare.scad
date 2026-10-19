// ============================================================
// ANSICHT: WAVESHARE-GEHÄUSE MIT ALLEN TEILEN
//
// Nur zum Anschauen, nicht zum Drucken. Zeigt, wo Board, Akku,
// Schalter, Kabel und Widerstände im Gehäuse sitzen.
//
// Die Bauteile auf der Rückseite des Boards (ESP32-Modul, Stecker)
// sind nur angedeutet. Ihre genaue Lage hängt vom Board ab.
//
//   ansicht = "zu"      Gehäuse geschlossen
//   ansicht = "schnitt" Gehäuse in der Mitte aufgeschnitten
//   ansicht = "offen"   Schale ohne Board und Rahmen, von oben
// ============================================================

include <lernhelper_waveshare_gehaeuse.scad>

teil = "nichts";       // aus der Gehäusedatei nichts zeichnen
ansicht = "schnitt";

$fn = 24;


// ------------------------------------------------------------
// Farben
// ------------------------------------------------------------

FARBE_GEHAEUSE = [0.82, 0.84, 0.86];
FARBE_RAHMEN   = [0.27, 0.51, 0.71];
FARBE_PLATINE  = [0.10, 0.45, 0.25];
FARBE_DISPLAY  = [0.06, 0.06, 0.08];
FARBE_BILD     = [0.06, 0.09, 0.13];
FARBE_AKKU     = [0.55, 0.62, 0.72];
FARBE_STECKER  = [0.95, 0.95, 0.92];
FARBE_MODUL    = [0.70, 0.72, 0.74];
FARBE_SCHALTER = [0.12, 0.12, 0.12];
FARBE_ROT      = [0.85, 0.12, 0.10];
FARBE_SCHWARZ  = [0.15, 0.15, 0.15];
FARBE_GELB     = [0.95, 0.80, 0.10];
FARBE_WIDERST  = [0.85, 0.75, 0.55];
FARBE_KAPTON   = [0.95, 0.65, 0.15];


// ------------------------------------------------------------
// Lage der Teile (Mitte der Buchsen auf der Board-Rückseite)
// ------------------------------------------------------------

bat_x = 64;  bat_y = 58;     // Buchse "BAT" (angenommen)
sen_x = 80;  sen_y = 58;     // Buchse "Sensor" (angenommen)
sch_x = innen_l - 2.4;       // Schalter
sch_z = boden_z + 2;
kabel_z = boden_z + akku_d + 0.9;   // Kabel liegen auf dem Akku


// ------------------------------------------------------------
// Bausteine
// ------------------------------------------------------------

// Beim Schnitt wird alles vor der Mitte des Akkus weggeschnitten.
// render() sorgt dafür, dass die Schnittfläche die Farbe des Teils
// bekommt (sonst färbt OpenSCAD sie anders ein).
schnitt_y = akku_y + akku_b / 2;

module zuschnitt()
{
    if (ansicht == "schnitt")
        render(convexity = 6) intersection()
        {
            children();
            translate([-50, schnitt_y, -50]) cube([innen_l + 100, 200, 100]);
        }
    else
        children();
}

// Farbe und Zuschnitt in einem
module teil_in(farbe, alpha = 1)
{
    color(farbe, alpha) zuschnitt() children();
}

// Kabel als Kette von Kugeln
module kabel(punkte, farbe, d = 1.3)
{
    teil_in(farbe)
        for (i = [0 : len(punkte) - 2])
            hull()
            {
                translate(punkte[i]) sphere(d = d, $fn = 12);
                translate(punkte[i + 1]) sphere(d = d, $fn = 12);
            }
}

module widerstand(von, nach)
{
    // Körper mit Farbringen (braun schwarz gelb = 100 kOhm)
    teil_in(FARBE_WIDERST) hull() { translate(von) sphere(d = 2.4); translate(nach) sphere(d = 2.4); }
    for (i = [0 : 2])
    {
        t = 0.3 + 0.12 * i;
        c = [[0.45, 0.25, 0.1], [0.05, 0.05, 0.05], [0.95, 0.8, 0.1]][i];
        p = von + (nach - von) * t;
        teil_in(c) translate(p) sphere(d = 2.6, $fn = 12);
    }
}

module text_flach(t, groesse, farbe = "white")
{
    teil_in(farbe) linear_extrude(0.15) text(t, size = groesse, halign = "center", valign = "center",
                                         font = "Liberation Sans:style=Bold");
}

// Das Hauptmenü auf dem Display (in Punkten wie im Code, 400 x 240)
module menue()
{
    s = bild_l / 400;   // mm pro Punkt
    links = px + bild_mitte_x - bild_l / 2;
    oben = py + bild_mitte_y + bild_b / 2;
    teil_in(FARBE_BILD) translate([links, oben - bild_b, 0]) cube([bild_l, bild_b, 0.1]);
    translate([links + 200 * s, oben - 24 * s, 0.1]) text_flach("MEIN LERNGERÄT", 13 * s);
    translate([links + 368 * s, oben - 9 * s, 0.1]) text_flach("56 %", 7 * s, [0.55, 0.6, 0.67]);
    namen = ["SPANISCH", "ELEKTROTECHNIK", "PYTHON", "EINSTELLUNGEN"];
    for (i = [0 : 3])
    {
        bx = links + (10 + (i % 2) * 195) * s;
        by = oben - (50 + floor(i / 2) * 90 + 80) * s;
        teil_in([0.9, 0.22, 0.21]) translate([bx, by, 0.1]) cube([185 * s, 80 * s, 0.1]);
        translate([bx + 92.5 * s, by + 40 * s, 0.2]) text_flach(namen[i], 9 * s);
    }
}


// ------------------------------------------------------------
// Die Teile
// ------------------------------------------------------------

module board()
{
    // Platine
    teil_in(FARBE_PLATINE) translate([px, py, 0]) cube([platine_l, platine_b, platine_d]);
    // Display mit Touch-Glas
    teil_in(FARBE_DISPLAY) translate([px, py, platine_d]) cube([platine_l, platine_b, display_h]);
    translate([0, 0, platine_d + display_h]) menue();

    // Rückseite (angedeutet): ESP32-S3-Modul, USB-C, Stecker, Taster
    teil_in(FARBE_MODUL) translate([px + 30, py + 22, -3.2]) cube([18, 25.5, 3.2]);
    teil_in(FARBE_MODUL) translate([px + usb_mitte - 4.5, py - 0.4, -3.3]) cube([9, 7.5, 3.3]);
    teil_in(FARBE_MODUL) translate([px + usb_mitte + 16, py - 0.4, -3.3]) cube([9, 7.5, 3.3]);
    for (x = [12, 26, 40, bat_x - 4, sen_x - 4.5])
        teil_in(FARBE_STECKER) translate([px + x, py + platine_b - 9, -5.8]) cube([x == sen_x - 4.5 ? 9 : 8, 5, 5.8]);
    teil_in(FARBE_SCHALTER) for (x = [92, 99]) translate([px + x, py + 8, -2]) cube([4, 3, 2]);
}

module akku()
{
    translate([akku_x, akku_y, boden_z + 0.2])
    {
        teil_in(FARBE_AKKU) minkowski() { translate([1, 1, 0.5]) cube([akku_l - 2, akku_b - 2, akku_d - 1]); sphere(r = 0.5, $fn = 8); }
        // Schutzplatine am Ende
        teil_in(FARBE_PLATINE) translate([akku_l - 0.5, akku_b / 2 - 6, 1.5]) cube([2.5, 12, 3]);
        translate([akku_l / 2, akku_b / 2 + 6, akku_d]) text_flach("LiPo 3,7 V", 6, [0.15, 0.2, 0.3]);
        translate([akku_l / 2, akku_b / 2 - 6, akku_d]) text_flach("3000 mAh", 6, [0.15, 0.2, 0.3]);
    }
    // Kaptonband oben drauf
    teil_in(FARBE_KAPTON, 0.55) translate([akku_x + 5, akku_y + 3, boden_z + 0.2 + akku_d]) cube([akku_l - 10, akku_b - 6, 0.12]);
}

module schalter()
{
    teil_in(FARBE_SCHALTER)
    {
        translate([innen_l - 4.4, schalter_y - 4.3, boden_z + 0.5]) cube([3.6, 8.6, 3.5]);
        translate([innen_l - 1, schalter_y - 0.9, sch_z + 0.3]) cube([rand + 1.5, 1.8, 1.4]);
    }
    // Anschlussbeinchen
    teil_in("silver") for (d = [-2.5, 0, 2.5])
        translate([innen_l - 6, schalter_y + d - 0.3, boden_z + 1.8]) cube([1.8, 0.6, 0.6]);
}

module verkabelung()
{
    ende = akku_x + akku_l + 2.5;     // Kabel kommen aus der Schutzplatine
    my = akku_y + akku_b / 2;
    zk = boden_z + 2.5;
    rx = innen_l - 9;                 // Spalte für die Widerstände

    // Rot: Akku-Plus zum Schalter (unterer Anschluss)
    kabel([[ende, my + 2, zk], [ende + 3, my + 2, zk], [innen_l - 6, schalter_y - 2.5, boden_z + 2.1]], FARBE_ROT);

    // Rot: Schalter (Mitte) nach oben zum Stecker BAT
    plus = [rx, my + 8, zk];
    kabel([[innen_l - 6, schalter_y, boden_z + 2.1], plus, [rx, bat_y - 2, kabel_z],
           [bat_x, bat_y - 2, kabel_z], [bat_x, bat_y - 2, -6]], FARBE_ROT);

    // Schwarz: Akku-Minus zum Stecker BAT
    minus = [ende + 2, my - 2, zk];
    kabel([[ende, my - 2, zk], minus, [ende + 2, my + 10, kabel_z - 1], [ende + 2, bat_y + 1, kabel_z],
           [bat_x + 2, bat_y + 1, kabel_z], [bat_x + 2, bat_y, -6]], FARBE_SCHWARZ);

    // Spannungsteiler: Plus -> 100k -> Mitte -> 100k -> Minus
    mitte = [rx, my - 10, zk];
    widerstand(plus + [0, -3, 0], mitte + [0, 4, 0]);
    widerstand(mitte + [0, -4, 0], [rx, my - 20, zk]);
    kabel([[rx, my - 20, zk], [rx - 4, my - 22, zk], [ende + 2, my - 22, zk], minus], FARBE_SCHWARZ, 0.8);

    // Gelb: Mitte zum Anschluss "Sensor" (IO6)
    kabel([mitte, mitte + [4, 0, 0], [innen_l - 5, sen_y - 3, kabel_z + 0.5],
           [sen_x + 2, sen_y - 3, kabel_z + 0.5], [sen_x + 2, sen_y - 3, -6]], FARBE_GELB, 1.0);
    // Schwarz dünn: GND zum Anschluss "Sensor"
    kabel([[rx, my - 20, zk], [innen_l - 3, my - 20, zk + 1], [innen_l - 3, sen_y - 5, kabel_z + 1],
           [sen_x - 2, sen_y - 5, kabel_z + 1], [sen_x - 2, sen_y - 5, -6]], FARBE_SCHWARZ, 1.0);

    // Stecker in den Buchsen auf der Rückseite des Boards
    teil_in(FARBE_STECKER) translate([bat_x - 3, bat_y - 4, -9]) cube([7, 6, 3.2]);
    teil_in(FARBE_STECKER) translate([sen_x - 4, sen_y - 6.5, -9]) cube([8, 6, 3.2]);
}

module gehaeuse_hinten() { teil_in(FARBE_GEHAEUSE) hinten(); }
module gehaeuse_vorne()  { teil_in(FARBE_RAHMEN) vorne(); }

module alles(mit_vorne = true, mit_board = true)
{
    gehaeuse_hinten();
    akku();
    schalter();
    verkabelung();
    if (mit_board) board();
    if (mit_vorne) gehaeuse_vorne();
}


// ------------------------------------------------------------
// Ausgabe
// ------------------------------------------------------------

if (ansicht == "zu")
{
    alles();
}
else if (ansicht == "schnitt")
{
    // Vordere Hälfte weggeschnitten (siehe zuschnitt)
    alles();
}
else if (ansicht == "offen")
{
    alles(mit_vorne = false, mit_board = false);
}
