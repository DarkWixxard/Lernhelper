// ============================================================
// ELEKTROTECHNIK: MOSFET
//
// Lernkarten mit Schaltplan, Erklärung und oft einer Aufgabe.
// Antippen deckt die Lösung auf (lernkarten.cpp).
//
//   +--------------------------------+
//   | <  Low-Side-Schalter           |
//   |        (Schaltplan)            |
//   |  Text ...                      |
//   |  Tippen für die Lösung         |
//   | [< Zurück]   3 / 20 [Weiter >] |
//   +--------------------------------+
//
// Jede Karte hat eine eigene Zeichenfunktion (oder nullptr).
// Die Fläche ist BILD_W x BILD_H = 280 x 110 Punkte groß.
// Bauteile und MOSFET: siehe zeichnen.h.
// ============================================================

#include "screens.h"
#include "zeichnen.h"

static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }


// ------------------------------------------------------------
// Bilder
// ------------------------------------------------------------

// INHALT-BILDER-ANFANG

// Kennlinie: bis x_start flach auf der Achse (y = 95), danach
// eine Parabel nach oben, bis y = 10 erreicht ist
static void parabel(lv_obj_t *f, int x_start, float k)
{
    lv_point_precise_t p[32];
    int n = 0;
    p[n].x = 40;
    p[n].y = 95;
    n++;
    for (int x = x_start; n < 32; x += 6)
    {
        float y = 95 - k * (x - x_start) * (x - x_start);
        if (y < 10)
        {
            // letzter Punkt genau auf y = 10 (zwischen den Schritten)
            float px = p[n - 1].x;
            float py = p[n - 1].y;
            p[n].x = px + (py - 10) / (py - y) * (x - px);
            p[n].y = 10;
            n++;
            break;
        }
        p[n].x = x;
        p[n].y = y;
        n++;
    }
    linie(f, p, n, 2);
}

// Achsen für eine Kennlinie ID über UGS
static void kennlinien_achsen(lv_obj_t *f)
{
    pfeil(f, P(40, 95), P(40, 4));
    pfeil(f, P(40, 95), P(272, 95));
    beschriftung(f, "ID", 46, 0);
    beschriftung(f, "UGS", 240, 74);
}

static void b_symbol(lv_obj_t *f)
{
    bt_mosfet(f, 140, 55, false, false, nullptr);
    beschriftung(f, "G", 104, 36);
    beschriftung(f, "D", 156, 26);
    beschriftung(f, "S", 156, 68);
    beschriftung(f, "Gate", 40, 47, COLOR_HINT);
    beschriftung(f, "Drain", 170, 26, COLOR_HINT);
    beschriftung(f, "Source", 170, 68, COLOR_HINT);
}

static void b_aufbau(lv_obj_t *f)
{
    // p-Substrat mit zwei n+-Inseln
    rechteck(f, 30, 50, 220, 56);
    rechteck(f, 40, 50, 60, 22);
    rechteck(f, 180, 50, 60, 22);
    beschriftung(f, "n+", 62, 54);
    beschriftung(f, "n+", 202, 54);
    beschriftung(f, "p-Substrat", 100, 86);

    // Gate aus Metall auf dünnem Oxid (Isolator)
    rechteck(f, 96, 43, 88, 6, 1, true);
    rechteck(f, 100, 28, 80, 13);
    beschriftung(f, "Oxid", 58, 14, COLOR_HIGHLIGHT);
    pfeil(f, P(80, 32), P(95, 44), 1);

    // Anschlüsse
    linie(f, { P(50, 50), P(50, 10) });
    linie(f, { P(140, 28), P(140, 10) });
    linie(f, { P(230, 50), P(230, 10) });
    beschriftung(f, "S", 34, 2);
    beschriftung(f, "G", 146, 2);
    beschriftung(f, "D", 236, 2);

    // Kanal entsteht unter dem Gate
    gestrichelt(f, P(100, 57), P(180, 57));
    beschriftung(f, "Kanal", 118, 62, COLOR_HIGHLIGHT);
}

static void b_arten(lv_obj_t *f)
{
    beschriftung(f, "selbstsperrend", 16, 4, COLOR_HIGHLIGHT);
    beschriftung(f, "selbstleitend", 150, 4, COLOR_HIGHLIGHT);
    gestrichelt(f, P(140, 28), P(140, 100), 1);

    bt_mosfet(f, 45, 52, false, false, nullptr);
    bt_mosfet(f, 110, 52, true, false, nullptr);
    bt_mosfet(f, 175, 52, false, true, nullptr);
    bt_mosfet(f, 240, 52, true, true, nullptr);

    beschriftung(f, "N", 36, 82);
    beschriftung(f, "P", 101, 82);
    beschriftung(f, "N", 166, 82);
    beschriftung(f, "P", 231, 82);
}

// Ein Symbol mit langen Anschlüssen und drei Zeilen Text rechts
static void art(lv_obj_t *f, bool p_kanal, bool verarmung,
                const char *z1, const char *z2, const char *z3)
{
    bt_mosfet(f, 100, 55, p_kanal, verarmung, nullptr);
    linie(f, { P(110, 35), P(110, 12) });
    linie(f, { P(110, 75), P(110, 98) });
    linie(f, { P(80, 55), P(55, 55) });
    beschriftung(f, "G", 40, 47);
    beschriftung(f, p_kanal ? "S" : "D", 116, 6);
    beschriftung(f, p_kanal ? "D" : "S", 116, 84);

    beschriftung(f, z1, 150, 24);
    beschriftung(f, z2, 150, 46, COLOR_HIGHLIGHT);
    beschriftung(f, z3, 150, 68, COLOR_HINT);
}

static void b_n_sperrend(lv_obj_t *f)
{
    art(f, false, false, "leitet, wenn", "UGS > UGS(th)", "z. B. +2 V");
}

static void b_p_sperrend(lv_obj_t *f)
{
    art(f, true, false, "leitet, wenn", "UGS < UGS(th)", "z. B. -2 V");
}

static void b_n_leitend(lv_obj_t *f)
{
    art(f, false, true, "leitet bei 0 V", "sperrt, wenn", "UGS negativ");
}

static void b_p_leitend(lv_obj_t *f)
{
    art(f, true, true, "leitet bei 0 V", "sperrt, wenn", "UGS positiv");
}

static void b_vergleich(lv_obj_t *f)
{
    // Links: NPN, gesteuert durch den Basisstrom
    bt_npn(f, 70, 45, nullptr);
    linie(f, { P(80, 25), P(80, 10) });
    linie(f, { P(80, 65), P(80, 78) });
    linie(f, { P(50, 45), P(30, 45) });
    beschriftung(f, "B", 22, 26);
    beschriftung(f, "C", 86, 2);
    beschriftung(f, "E", 86, 62);
    beschriftung(f, "Strom IB", 30, 86, COLOR_HIGHLIGHT);

    // Rechts: MOSFET, gesteuert durch die Gate-Spannung
    bt_mosfet(f, 200, 45, false, false, nullptr);
    linie(f, { P(210, 25), P(210, 10) });
    linie(f, { P(210, 65), P(210, 78) });
    linie(f, { P(180, 45), P(160, 45) });
    beschriftung(f, "G", 152, 26);
    beschriftung(f, "D", 216, 2);
    beschriftung(f, "S", 216, 62);
    beschriftung(f, "Spannung UGS", 150, 86, COLOR_HIGHLIGHT);
}

static void b_kennlinie(lv_obj_t *f)
{
    kennlinien_achsen(f);
    parabel(f, 110, 85.0f / 14400);
    linie(f, { P(110, 91), P(110, 99) });
    beschriftung(f, "UGS(th)", 50, 74, COLOR_HIGHLIGHT);
}

static void b_rdson(lv_obj_t *f)
{
    bt_mosfet(f, 80, 55, false, false, nullptr);
    linie(f, { P(90, 35), P(90, 15) });
    linie(f, { P(90, 75), P(90, 95) });
    linie(f, { P(60, 55), P(40, 55) });
    beschriftung(f, "G", 26, 47);
    beschriftung(f, "D", 96, 6);
    beschriftung(f, "S", 96, 84);

    beschriftung(f, "an", 134, 26, COLOR_HIGHLIGHT);
    linie(f, { P(132, 50), P(150, 50) }, 3);
    linie(f, { P(132, 60), P(150, 60) }, 3);

    bt_widerstand(f, 200, 55, true, "25 mΩ");
    linie(f, { P(200, 35), P(200, 15) });
    linie(f, { P(200, 75), P(200, 95) });
    beschriftung(f, "D", 206, 6);
    beschriftung(f, "S", 206, 84);
}

static void b_logic(lv_obj_t *f)
{
    kennlinien_achsen(f);

    // Logic-Level: schon bei kleiner Spannung viel Strom
    parabel(f, 73, 85.0f / (77 * 77));
    beschriftung(f, "LL", 116, 6, COLOR_HIGHLIGHT);

    // Normaler Typ: braucht deutlich mehr
    parabel(f, 106, 85.0f / (124 * 124));
    beschriftung(f, "normal", 230, 34);

    // 3,3 V vom Mikrocontroller
    gestrichelt(f, P(113, 28), P(113, 95), 1);
    beschriftung(f, "3,3 V", 70, 10, COLOR_HINT);
}

// Low-Side-Schalter mit Motor, Freilaufdiode, Gate-Widerstand und
// Pull-down. "farbe" hebt den Pull-down hervor.
static void low_side(lv_obj_t *f, uint32_t farbe)
{
    beschriftung(f, "+12 V", 150, 0);
    linie(f, { P(200, 4), P(240, 4) });

    bt_rund(f, 200, 24, true, "M");
    bt_diode(f, 240, 24, NACH_OBEN, "D1");
    linie(f, { P(200, 44), P(240, 44) });
    punkt(f, 200, 44);

    bt_mosfet(f, 190, 64, false, false, "Q1");
    bt_masse(f, 200, 84);

    // GPIO → Gate-Widerstand → Gate, Pull-down nach Masse
    beschriftung(f, "GPIO", 4, 24);
    punkt(f, 10, 44);
    linie(f, { P(10, 44), P(60, 44) });
    bt_widerstand(f, 80, 44, false, "220 Ω");
    linie(f, { P(100, 44), P(140, 44), P(140, 64), P(170, 64) });
    punkt(f, 120, 44);
    bt_widerstand(f, 120, 64, true, nullptr);
    bt_masse(f, 120, 84);
    beschriftung(f, "10 kΩ", 66, 60, farbe);
}

static void b_low_side(lv_obj_t *f)
{
    low_side(f, 0xFFFFFF);
}

static void b_pulldown(lv_obj_t *f)
{
    low_side(f, COLOR_HIGHLIGHT);
}

static void b_high_side(lv_obj_t *f)
{
    // P-Kanal: Source an +12 V, Drain zur Last
    linie(f, { P(150, 6), P(210, 6) });
    beschriftung(f, "+12 V", 218, 0);
    bt_mosfet(f, 200, 26, true, false, "Q1");
    bt_lampe(f, 210, 66, true, "Last");
    bt_masse(f, 210, 86);

    // Pull-up hält das Gate auf +12 V (= aus)
    bt_widerstand(f, 150, 26, true, nullptr);
    beschriftung(f, "10 kΩ", 96, 18);
    punkt(f, 150, 46);
    linie(f, { P(150, 46), P(170, 46), P(170, 26), P(180, 26) });

    // NPN zieht das Gate nach Masse (= an)
    bt_npn(f, 140, 66, "Q2");
    bt_masse(f, 150, 86);
    bt_widerstand(f, 90, 66, false, "1 kΩ");
    linie(f, { P(110, 66), P(120, 66) });
    beschriftung(f, "GPIO", 4, 46);
    punkt(f, 10, 66);
    linie(f, { P(10, 66), P(70, 66) });
}

static void b_gate_r(lv_obj_t *f)
{
    beschriftung(f, "GPIO", 4, 30);
    punkt(f, 10, 50);
    linie(f, { P(10, 50), P(100, 50) });
    bt_widerstand(f, 120, 50, false, "Rg 100 Ω");
    linie(f, { P(140, 50), P(170, 50) });

    // Das Gate wirkt wie ein Kondensator
    punkt(f, 155, 50);
    bt_kondensator(f, 155, 70, true, nullptr);
    bt_masse(f, 155, 90);
    beschriftung(f, "Ciss", 112, 62, COLOR_HIGHLIGHT);

    bt_mosfet(f, 190, 50, false, false, nullptr);
    linie(f, { P(200, 30), P(200, 12) });
    beschriftung(f, "Last", 206, 4);
    bt_masse(f, 200, 70);
}

static void b_bodydiode(lv_obj_t *f)
{
    bt_mosfet(f, 120, 55, false, false, nullptr);
    linie(f, { P(100, 55), P(80, 55) });
    beschriftung(f, "G", 66, 47);

    linie(f, { P(130, 35), P(130, 8) });
    linie(f, { P(130, 75), P(130, 102) });
    beschriftung(f, "D", 136, 0);
    beschriftung(f, "S", 136, 92);

    // Diode von Source (Anode) nach Drain (Kathode)
    punkt(f, 130, 20);
    punkt(f, 130, 90);
    linie(f, { P(130, 20), P(170, 20), P(170, 35) });
    linie(f, { P(130, 90), P(170, 90), P(170, 75) });
    bt_diode(f, 170, 55, NACH_OBEN, nullptr);
    beschriftung(f, "Body-Diode", 184, 47, COLOR_HIGHLIGHT);
}

static void b_freilauf(lv_obj_t *f)
{
    pfeil(f, P(20, 100), P(272, 100));
    pfeil(f, P(20, 100), P(20, 4));
    beschriftung(f, "UDS", 26, 0);
    beschriftung(f, "t", 264, 80);

    // Mit Diode: nach dem Ausschalten nur 12 V + 0,7 V
    linie(f, { P(20, 92), P(100, 92), P(100, 48), P(260, 48) });
    beschriftung(f, "an", 50, 74);
    beschriftung(f, "aus", 170, 74);
    beschriftung(f, "mit D1: 12,7 V", 130, 52);

    // Ohne Diode: hohe Spannungsspitze
    gestrichelt(f, P(100, 48), P(106, 6));
    gestrichelt(f, P(106, 6), P(114, 48));
    beschriftung(f, "ohne D1: Spitze!", 118, 4, COLOR_HIGHLIGHT);
}

static void b_pwm(lv_obj_t *f)
{
    // PWM-Signal mit 25 % Tastgrad
    beschriftung(f, "PWM 25 %", 10, 26, COLOR_HIGHLIGHT);
    linie(f, { P(10, 80), P(30, 80), P(30, 50), P(45, 50), P(45, 80),
               P(90, 80), P(90, 50), P(105, 50), P(105, 80), P(130, 80) });
    pfeil(f, P(136, 64), P(168, 64));

    bt_mosfet(f, 190, 64, false, false, nullptr);
    bt_masse(f, 200, 84);
    bt_led(f, 200, 24, NACH_UNTEN, nullptr);
    linie(f, { P(190, 4), P(210, 4) });
    beschriftung(f, "+12 V", 216, 0);
    beschriftung(f, "LEDs", 216, 26);
}

static void b_treiber(lv_obj_t *f)
{
    beschriftung(f, "GPIO", 4, 40);
    punkt(f, 10, 60);
    linie(f, { P(10, 60), P(90, 60) });

    // Treiber-IC als Dreieck (Puffer)
    linie(f, { P(90, 40), P(90, 80), P(130, 60), P(90, 40) });
    linie(f, { P(110, 50), P(110, 25) });
    beschriftung(f, "12 V", 98, 6);
    linie(f, { P(110, 70), P(110, 85) });
    bt_masse(f, 110, 85);
    beschriftung(f, "Treiber", 124, 74, COLOR_HIGHLIGHT);

    linie(f, { P(130, 60), P(140, 60) });
    bt_widerstand(f, 160, 60, false, "10 Ω");
    linie(f, { P(180, 60), P(200, 60) });

    bt_mosfet(f, 220, 60, false, false, nullptr);
    linie(f, { P(230, 40), P(230, 20) });
    beschriftung(f, "Last", 236, 12);
    bt_masse(f, 230, 80);
}

static void b_hbruecke(lv_obj_t *f)
{
    linie(f, { P(70, 8), P(210, 8) });
    beschriftung(f, "+12 V", 110, 12);

    // Linke Hälfte
    bt_mosfet(f, 60, 28, true, false, "Q1");
    bt_mosfet(f, 60, 72, false, false, "Q2");
    linie(f, { P(70, 48), P(70, 52) });
    bt_masse(f, 70, 92);

    // Rechte Hälfte
    bt_mosfet(f, 200, 28, true, false, "Q3");
    bt_mosfet(f, 200, 72, false, false, "Q4");
    linie(f, { P(210, 48), P(210, 52) });
    bt_masse(f, 210, 92);

    // Motor in der Mitte
    bt_rund(f, 140, 50, false, "M");
    linie(f, { P(70, 50), P(120, 50) });
    linie(f, { P(160, 50), P(210, 50) });
    punkt(f, 70, 50);
    punkt(f, 210, 50);
}

static void b_pegel(lv_obj_t *f)
{
    // 3,3-V-Seite (LV)
    beschriftung(f, "3,3 V", 14, 0);
    linie(f, { P(60, 8), P(100, 8), P(100, 68), P(120, 68) });
    bt_widerstand(f, 60, 28, true, nullptr);
    beschriftung(f, "10 kΩ", 6, 20);
    linie(f, { P(60, 48), P(60, 96) });
    punkt(f, 60, 96);
    linie(f, { P(24, 96), P(150, 96), P(150, 88) });
    beschriftung(f, "LV", 4, 88, COLOR_HIGHLIGHT);

    bt_mosfet(f, 140, 68, false, false, "BSS138");

    // 5-V-Seite (HV)
    linie(f, { P(150, 48), P(262, 48) });
    punkt(f, 230, 48);
    bt_widerstand(f, 230, 28, true, nullptr);
    linie(f, { P(220, 8), P(240, 8) });
    beschriftung(f, "5 V", 246, 0);
    beschriftung(f, "10 kΩ", 178, 20);
    beschriftung(f, "HV", 250, 52, COLOR_HIGHLIGHT);
}

static void b_verpol(lv_obj_t *f)
{
    // P-MOSFET in der Plus-Leitung: Drain zur Batterie, Source zur Last
    bt_mosfet(f, 120, 45, true, false, "Q1");
    linie(f, { P(130, 25), P(130, 15), P(40, 15), P(40, 40) });
    bt_lampe(f, 40, 60, true, "Last");
    linie(f, { P(40, 80), P(40, 105), P(250, 105) });

    // Gate über Widerstand an Minus
    linie(f, { P(100, 45), P(95, 45), P(95, 55) });
    bt_widerstand(f, 95, 75, true, nullptr);
    beschriftung(f, "10 kΩ", 104, 72);
    punkt(f, 95, 105);

    // Batterie rechts, Plus oben
    linie(f, { P(130, 65), P(250, 65) });
    bt_batterie(f, 250, 85, true, nullptr);
    beschriftung(f, "12 V", 210, 77);
}

static void b_cmos(lv_obj_t *f)
{
    // Oben P-Kanal an +5 V, unten N-Kanal an Masse
    linie(f, { P(140, 4), P(160, 4) });
    linie(f, { P(150, 4), P(150, 10) });
    beschriftung(f, "+5 V", 166, 0);
    bt_mosfet(f, 140, 30, true, false, "Q1");
    bt_mosfet(f, 140, 72, false, false, "Q2");
    bt_masse(f, 150, 92);

    // Drains verbunden = Ausgang A
    linie(f, { P(150, 50), P(150, 52) });
    punkt(f, 150, 51);
    linie(f, { P(150, 51), P(210, 51) });
    beschriftung(f, "A", 216, 43, COLOR_HIGHLIGHT);

    // Gates verbunden = Eingang E
    linie(f, { P(120, 30), P(110, 30), P(110, 72), P(120, 72) });
    punkt(f, 110, 51);
    linie(f, { P(40, 51), P(110, 51) });
    beschriftung(f, "E", 24, 43, COLOR_HIGHLIGHT);
}

static void b_kuehlung(lv_obj_t *f)
{
    // Wärmewiderstände in Reihe, wie elektrische Widerstände
    bt_widerstand(f, 60, 60, false, "RthJC");
    bt_widerstand(f, 140, 60, false, "RthCK");
    bt_widerstand(f, 220, 60, false, "RthKA");
    linie(f, { P(80, 60), P(120, 60) });
    linie(f, { P(160, 60), P(200, 60) });
    punkt(f, 40, 60);
    punkt(f, 100, 60);
    punkt(f, 180, 60);
    punkt(f, 240, 60);

    beschriftung(f, "Chip", 24, 68);
    beschriftung(f, "Gehäuse", 72, 68);
    beschriftung(f, "Kühlk.", 156, 68);
    beschriftung(f, "Luft", 224, 68);

    pfeil(f, P(40, 100), P(170, 100));
    beschriftung(f, "Wärme", 180, 92, COLOR_HIGHLIGHT);
}
// INHALT-BILDER-ENDE


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------

// Titel, Bild, Code, Text, Lösung
static const Thema THEMEN[] =
{
// INHALT-THEMEN-ANFANG
    {
        "Was ist ein MOSFET?", b_symbol, nullptr,
        "Ein MOSFET ist ein Transistor, der über die Spannung am "
        "Gate (G) schaltet. Zwischen Drain (D) und Source (S) "
        "fließt dann der Strom.\n"
        "Die Steuerspannung heißt UGS (Gate gegen Source). Ins Gate "
        "fließt im Ruhezustand kein Strom. MOSFETs schalten große "
        "Ströme schnell und mit wenig Verlust.",
        nullptr
    },
    {
        "Aufbau", b_aufbau, nullptr,
        "MOS heißt Metall-Oxid-Halbleiter: Das Gate liegt auf einer "
        "hauchdünnen Oxid-Schicht und ist dadurch vom Rest isoliert.\n"
        "Legt man eine positive Spannung ans Gate, zieht es "
        "Elektronen an. Unter dem Gate entsteht ein leitender "
        "Kanal zwischen den beiden n+-Inseln (Source und Drain).",
        nullptr
    },
    {
        "Die vier Arten", b_arten, nullptr,
        "Es gibt N-Kanal und P-Kanal, jeweils selbstsperrend und "
        "selbstleitend.\n"
        "Im Symbol: gestrichelter Kanal = selbstsperrend (ohne "
        "Spannung aus), durchgehender Kanal = selbstleitend (ohne "
        "Spannung an).\n"
        "Der Pfeil zeigt bei N-Kanal zum Kanal hin, bei P-Kanal "
        "vom Kanal weg. In der Praxis nimmt man fast nur "
        "selbstsperrende Typen.",
        nullptr
    },
    {
        "N selbstsperrend", b_n_sperrend, nullptr,
        "N-Kanal, selbstsperrend (Anreicherungstyp): der häufigste "
        "MOSFET.\n"
        "Bei UGS = 0 V sperrt er. Ist das Gate um mehr als die "
        "Schwellspannung UGS(th) positiver als Source, leitet er. "
        "Der Strom fließt von Drain nach Source.\n"
        "Source kommt meist an Masse (Low-Side-Schalter).",
        nullptr
    },
    {
        "P selbstsperrend", b_p_sperrend, nullptr,
        "P-Kanal, selbstsperrend: wie N-Kanal, aber alles "
        "umgedreht.\n"
        "Source liegt meist an Plus. Er leitet, wenn das Gate um "
        "mehr als die Schwellspannung NEGATIVER als Source ist, "
        "also z. B. Gate auf 0 V bei Source an 12 V. Der Strom "
        "fließt von Source nach Drain.\n"
        "Einsatz: Schalter in der Plus-Leitung (High-Side).",
        nullptr
    },
    {
        "N selbstleitend", b_n_leitend, nullptr,
        "N-Kanal, selbstleitend (Verarmungstyp): Der Kanal ist "
        "schon da. Bei UGS = 0 V leitet er.\n"
        "Erst eine negative Gate-Spannung (z. B. -2 V) drückt den "
        "Kanal zu, dann sperrt er.\n"
        "Selten, z. B. für einfache Stromquellen oder "
        "Anlaufschaltungen in Netzteilen (Beispiel: BSS139).",
        nullptr
    },
    {
        "P selbstleitend", b_p_leitend, nullptr,
        "P-Kanal, selbstleitend: Bei UGS = 0 V leitet er. Eine "
        "positive Gate-Spannung sperrt ihn.\n"
        "Diesen Typ gibt es fast nur in Lehrbüchern, zu kaufen "
        "ist er kaum. Merke dir trotzdem das Symbol: "
        "durchgehender Kanal und Pfeil vom Kanal weg.",
        nullptr
    },
    {
        "MOSFET vs. Bipolar", b_vergleich, nullptr,
        "• Bipolar (NPN): braucht dauernd einen Basisstrom. "
        "Eingeschaltet bleiben ca. 0,2 V an CE.\n"
        "• MOSFET: braucht nur Spannung, Strom nur beim Umladen "
        "des Gates. Eingeschaltet wirkt er wie ein kleiner "
        "Widerstand RDS(on).\n"
        "Für große Ströme ist der MOSFET meist besser. Bipolare "
        "sind billig, robust und schalten schon ab 0,7 V.",
        nullptr
    },
    {
        "Schwellspannung", b_kennlinie, nullptr,
        "Die Kennlinie zeigt den Strom ID über der Gate-Spannung "
        "UGS. Unter UGS(th) fließt fast nichts.\n"
        "Achtung: Bei UGS(th) fängt er erst an zu leiten (oft nur "
        "0,25 mA im Datenblatt)! Ganz durchgeschaltet ist er erst "
        "bei deutlich mehr Spannung. Diesen Wert findest du bei "
        "RDS(on), z. B. \"UGS = 10 V\".",
        nullptr
    },
    {
        "RDS(on), Verlust", b_rdson, nullptr,
        "Eingeschaltet wirkt der MOSFET wie ein kleiner "
        "Widerstand RDS(on). Daran wird Wärme frei: P = I² · R\n"
        "Aufgabe: Ein IRLZ44N hat bei UGS = 5 V etwa "
        "RDS(on) = 25 mΩ. Es fließen 8 A. Wie groß ist die "
        "Verlustleistung? Und der Spannungsabfall?",
        "P = I² · RDS(on) = (8 A)² · 0,025 Ω\n"
        "P = 64 · 0,025 W = 1,6 W\n"
        "UDS = I · R = 8 A · 0,025 Ω = 0,2 V\n"
        "Ohne Kühlkörper (TO-220, ca. 62 K/W) wird er dabei ca. "
        "100 K wärmer als die Umgebung: Kühlkörper nehmen!"
    },
    {
        "Logic-Level-MOSFET", b_logic, nullptr,
        "Normale MOSFETs (z. B. IRF540N) brauchen ca. 10 V am "
        "Gate, um ganz durchzuschalten. Ein GPIO liefert nur "
        "3,3 V oder 5 V.\n"
        "Logic-Level-MOSFETs (LL, z. B. IRLZ44N, AO3400) schalten "
        "schon mit 4,5 V oder weniger durch. Im Datenblatt muss "
        "RDS(on) bei deiner Spannung angegeben sein. Für 3,3 V "
        "achte auf eine Angabe bei 2,5 V.",
        nullptr
    },
    {
        "Low-Side-Schalter", b_low_side, nullptr,
        "Der MOSFET sitzt zwischen Last und Masse. Der GPIO "
        "schaltet ihn über den Gate-Widerstand. Der Pull-down "
        "(10 kΩ) hält ihn aus, solange der GPIO nichts tut. D1 "
        "schützt vor der Spannungsspitze des Motors.\n"
        "Aufgabe: GPIO 3,3 V. Welcher Strom fließt beim "
        "Umschalten höchstens aus dem GPIO? Und dauernd durch "
        "den Pull-down?",
        "Beim Umschalten ist das Gate kurz wie ein Kurzschluss:\n"
        "I = 3,3 V / 220 Ω = 15 mA (nur kurz)\n"
        "Pull-down: I = 3,3 V / 10 kΩ = 0,33 mA\n"
        "Beides ist für einen GPIO kein Problem."
    },
    {
        "High-Side mit P-Kanal", b_high_side, nullptr,
        "Hier wird die Plus-Leitung geschaltet, die Last bleibt an "
        "Masse. Der P-Kanal-MOSFET Q1 liegt mit Source an +12 V.\n"
        "GPIO aus: Q2 sperrt, der Pull-up hält das Gate auf "
        "12 V → UGS = 0 → aus.\n"
        "GPIO an: Q2 zieht das Gate auf 0 V → UGS = -12 V → an.\n"
        "Den GPIO direkt ans Gate geht nicht: 3,3 V reichen "
        "nie, um 12 V zu erreichen.",
        nullptr
    },
    {
        "Gate-Widerstand", b_gate_r, nullptr,
        "Das Gate ist wie ein Kondensator (Ciss). Beim Umschalten "
        "fließt ein kurzer, großer Ladestrom. Rg begrenzt ihn und "
        "dämpft Schwingungen. Typisch: 10 bis 220 Ω.\n"
        "Aufgabe: Rg = 100 Ω, Ciss = 1,7 nF (IRLZ44N). Wie groß ist "
        "die Zeitkonstante τ?",
        "τ = R · C = 100 Ω · 1,7 nF = 170 ns\n"
        "Nach etwa 5 · τ = 0,85 µs ist das Gate ganz umgeladen.\n"
        "Größerer Rg: langsamer, mehr Wärme beim Schalten. "
        "Kleinerer Rg: schneller, aber mehr Strom und Störungen."
    },
    {
        "Pull-down am Gate", b_pulldown, nullptr,
        "Beim Einschalten und Hochladen des Mikrocontrollers sind "
        "die GPIOs oft offen (hochohmig). Das Gate hängt dann in "
        "der Luft und kann sich zufällig aufladen. Der MOSFET "
        "leitet halb und wird heiß, oder der Motor läuft los.\n"
        "Der Pull-down (z. B. 10 kΩ) zwischen Gate und Source "
        "zieht das Gate sicher auf 0 V.",
        nullptr
    },
    {
        "Body-Diode", b_bodydiode, nullptr,
        "In jedem Leistungs-MOSFET steckt durch den Aufbau eine "
        "Diode zwischen Source und Drain. Beim N-Kanal zeigt sie "
        "von Source nach Drain.\n"
        "Folge: Der MOSFET sperrt nur in eine Richtung. Wird er "
        "falsch herum angeschlossen, leitet die Diode immer.\n"
        "Nützlich: In einer H-Brücke dient sie als Freilaufdiode, "
        "beim Verpolschutz leitet sie am Anfang.",
        nullptr
    },
    {
        "Motor, Freilaufdiode", b_freilauf, nullptr,
        "Ein Motor (oder Relais) hat eine Spule. Schaltet der "
        "MOSFET ab, will der Strom weiterfließen. Ohne Diode "
        "entsteht eine hohe Spannungsspitze an Drain, die den "
        "MOSFET zerstören kann.\n"
        "Frage: Wohin fließt der Strom mit D1 nach dem Abschalten, "
        "und welche Spannung hat Drain dann?",
        "Der Strom fließt im Kreis durch Motor und D1, bis er "
        "abgeklungen ist.\n"
        "Drain liegt dann nur eine Diodenspannung über Plus: "
        "12 V + 0,7 V = 12,7 V.\n"
        "D1 kommt in Sperrrichtung parallel zum Motor: "
        "Kathode (Strich) an Plus."
    },
    {
        "PWM mit MOSFET", b_pwm,
        "// ESP32, Arduino-Core 3.x\n"
        "const int PIN = 5;\n"
        "ledcAttach(PIN, 1000, 8);\n"
        "ledcWrite(PIN, 64); // ca. 25 %",
        "Mit PWM wird der MOSFET schnell ein- und ausgeschaltet. "
        "Der Tastgrad bestimmt die mittlere Leistung, z. B. für "
        "LED-Streifen oder Motoren.\n"
        "Aufgabe: Ein LED-Streifen an 12 V zieht voll 2 A. Wie "
        "groß sind Strom und Leistung im Mittel bei 25 %?",
        "Mittlerer Strom: 2 A · 0,25 = 0,5 A\n"
        "Leistung voll: P = 12 V · 2 A = 24 W\n"
        "Im Mittel: 24 W · 0,25 = 6 W\n"
        "Der MOSFET bleibt kühl, weil er entweder ganz an oder "
        "ganz aus ist."
    },
    {
        "Gate-Ladung, Treiber", b_treiber, nullptr,
        "Wie schnell ein MOSFET schaltet, hängt von der "
        "Gate-Ladung Qg ab: t = Qg / I. Ein Gate-Treiber (z. B. "
        "TC4420) liefert kurz über 1 A und 12 V am Gate.\n"
        "Aufgabe: Qg = 48 nC (IRLZ44N). Wie lange dauert das "
        "Umladen mit 1 A (Treiber) und mit 20 mA (GPIO)?",
        "Treiber: t = 48 nC / 1 A = 48 ns\n"
        "GPIO: t = 48 nC / 0,02 A = 2400 ns = 2,4 µs\n"
        "Bei hoher PWM-Frequenz (z. B. 20 kHz) wird der MOSFET "
        "am GPIO beim Umschalten spürbar warm."
    },
    {
        "H-Brücke", b_hbruecke, nullptr,
        "Mit vier Schaltern kann ein Motor vorwärts und rückwärts "
        "laufen.\n"
        "Q1 + Q4 an: Strom von links nach rechts durch M.\n"
        "Q3 + Q2 an: Strom andersherum, Motor dreht anders.\n"
        "Niemals Q1 und Q2 (oder Q3 und Q4) gleichzeitig: Das "
        "ist ein Kurzschluss (\"shoot-through\")! Fertige ICs wie "
        "DRV8833 oder TB6612FNG nehmen dir das ab.",
        nullptr
    },
    {
        "Pegelwandler BSS138", b_pegel, nullptr,
        "Verbindet 3,3 V (LV) und 5 V (HV), z. B. für I2C, in "
        "beide Richtungen. Das Gate liegt fest an 3,3 V.\n"
        "• Beide Seiten frei: MOSFET aus, die Pull-ups ziehen "
        "beide Seiten auf High.\n"
        "• LV zieht auf 0 V: UGS = 3,3 V → an → HV wird auch 0 V.\n"
        "• HV zieht auf 0 V: Die Body-Diode zieht LV nach unten, "
        "dann schaltet er ganz durch → LV wird 0 V.",
        nullptr
    },
    {
        "Verpolschutz", b_verpol, nullptr,
        "Richtig gepolt leitet zuerst die Body-Diode, dann liegt "
        "das Gate tiefer als Source und der MOSFET schaltet ganz "
        "durch. Falsch gepolt sperrt alles.\n"
        "Aufgabe: Es fließen 3 A. Wie viel Verlust hat eine "
        "einfache Schutzdiode (0,7 V), wie viel ein MOSFET mit "
        "RDS(on) = 20 mΩ?",
        "Diode: P = 0,7 V · 3 A = 2,1 W\n"
        "MOSFET: P = (3 A)² · 0,02 Ω = 0,18 W\n"
        "Der MOSFET verliert über 10-mal weniger. Ab ca. 20 V "
        "Versorgung braucht das Gate eine Z-Diode zum Schutz "
        "(UGS max. meist ±20 V)."
    },
    {
        "CMOS-Inverter", b_cmos,
        "E   Q1 (P)   Q2 (N)   A\n"
        "0   an       aus      1\n"
        "1   aus      an       0",
        "Ein P- und ein N-Kanal-MOSFET bilden zusammen ein "
        "NICHT-Gatter. Es ist immer genau einer an.\n"
        "Im Ruhezustand fließt fast kein Strom, nur beim "
        "Umschalten. So sind alle Logik-ICs und Prozessoren "
        "aufgebaut (CMOS), auch dein ESP32.",
        nullptr
    },
    {
        "Datenblatt lesen", nullptr,
        "UDS      max. Spannung D-S\n"
        "ID       max. Strom (25 °C!)\n"
        "RDS(on)  Widerstand, wenn an\n"
        "UGS(th)  ab hier leitet er\n"
        "UGS      max. ±20 V am Gate\n"
        "Qg       Gate-Ladung\n"
        "RthJA    Wärmewiderstand",
        "Die wichtigsten Werte stehen auf Seite 1. Lies RDS(on) "
        "immer zusammen mit dem UGS, bei dem es gilt.\n"
        "Beispiel IRLZ44N: 55 V, 47 A, RDS(on) = 22 mΩ bei 10 V "
        "und 25 mΩ bei 5 V, UGS(th) = 1 bis 2 V.\n"
        "Die 47 A gelten nur mit perfekter Kühlung. Plane mit "
        "viel weniger!",
        nullptr
    },
    {
        "Typische Typen", nullptr,
        "Typ      Art   UDS   Gehäuse\n"
        "IRLZ44N  N LL  55 V  TO-220\n"
        "IRF540N  N     100 V TO-220\n"
        "IRF9540N P     100 V TO-220\n"
        "AO3400   N LL  30 V  SOT-23\n"
        "BSS138   N LL  50 V  SOT-23\n"
        "2N7000   N     60 V  TO-92",
        "LL = Logic-Level, geht direkt an 3,3 V oder 5 V.\n"
        "• IRLZ44N: Klassiker für Arduino und ESP32\n"
        "• IRF540N / IRF9540N: brauchen ca. 10 V am Gate\n"
        "• AO3400: winzig, gut für 3,3 V\n"
        "• BSS138, 2N7000: nur kleine Ströme (ca. 0,2 A), "
        "für Signale und Pegelwandler",
        nullptr
    },
    {
        "ESD-Schutz", nullptr, nullptr,
        "Das Gate-Oxid ist nur wenige Nanometer dünn. Schon eine "
        "statische Entladung, die du gar nicht spürst, kann es "
        "durchschlagen.\n"
        "• MOSFETs in der leitenden Tüte oder auf Schaumstoff "
        "lassen\n"
        "• Vor dem Anfassen ein geerdetes Metallteil berühren\n"
        "• Gate nie offen lassen (Pull-down!)\n"
        "• Bei langen Leitungen: Z-Diode (z. B. 15 V) zwischen "
        "Gate und Source",
        nullptr
    },
    {
        "Kühlung", b_kuehlung, nullptr,
        "Wärme fließt vom Chip über Gehäuse und Kühlkörper in die "
        "Luft. Jede Stufe hat einen Wärmewiderstand Rth in K/W. "
        "Es gilt: ΔT = P · Rth (wie U = I · R).\n"
        "Aufgabe: Ein IRLZ44N verheizt 2 W. Ohne Kühlkörper ist "
        "RthJA = 62 K/W. Mit Kühlkörper sind es zusammen "
        "1,4 + 0,5 + 10 K/W. Wie warm wird der Chip bei 25 °C?",
        "Ohne: ΔT = 2 W · 62 K/W = 124 K\n"
        "→ 25 °C + 124 K = 149 °C, viel zu heiß!\n"
        "Mit: Rth = 11,9 K/W, ΔT = 2 W · 11,9 K/W ≈ 24 K\n"
        "→ ca. 49 °C, das ist gut."
    },
    {
        "IGBT und JFET", nullptr,
        "Typ     steuert   Einsatz\n"
        "NPN     Strom IB  klein, billig\n"
        "MOSFET  Spannung  schnell, PWM\n"
        "IGBT    Spannung  600 V und mehr\n"
        "JFET    Spannung  leitet bei 0 V",
        "• IGBT: Gate wie ein MOSFET, Ausgang wie ein Bipolar-"
        "Transistor. Für hohe Spannungen und Ströme, z. B. in "
        "E-Autos, Umrichtern und Induktionsherden. Langsamer, ca. "
        "1,5 bis 2 V Verlust beim Leiten.\n"
        "• JFET: Sperrschicht-FET, immer selbstleitend. Das Gate "
        "ist eine Diode in Sperrrichtung. Gut für rauscharme "
        "Eingänge (z. B. im TL072).",
        nullptr
    },
// INHALT-THEMEN-ENDE
};

static constexpr int ANZAHL = ANZAHL_VON(THEMEN);


// ------------------------------------------------------------
// Seite
// ------------------------------------------------------------

static Lernstapel stapel = { "MOSFET", ANZAHL, nullptr, nullptr, 0,
                             "Tippen für die Lösung", 0, THEMEN };

static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

void show_mosfet()
{
    show_lernkarten(stapel, back_to_elektro);
}

void mosfet_fortschritt_zuruecksetzen() { stapel.current = 0; }

int anzahl_mosfet() { return ANZAHL; }


// Für die Suchliste (elektrotechnik.cpp)
static int  liste_anzahl() { return ANZAHL; }
static void liste_text(int i, const char **a, const char **b) { *a = THEMEN[i].titel; *b = "MOSFET"; }
static void liste_oeffnen(int i, lv_event_cb_t z) { stapel.current = i; show_lernkarten(stapel, z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle MOSFET_QUELLE = { liste_anzahl, liste_text, liste_oeffnen };
