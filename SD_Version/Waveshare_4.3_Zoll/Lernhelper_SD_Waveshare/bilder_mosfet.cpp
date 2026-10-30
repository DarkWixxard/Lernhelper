// ============================================================
// BILDER: MOSFET
//
// Automatisch erzeugt von SD_Version/Werkzeuge/aus_altem_projekt.py
// aus mosfet.cpp des alten Projekts. Die Textdateien auf der SD-Karte
// rufen die Bilder über ihren Namen auf, z. B.
//   bild: mosfet.kennlinien_achsen
// Neue Bilder: Funktion hier schreiben und unten eintragen.
// ============================================================

#include "bilder.h"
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
// Namen der Bilder
// ------------------------------------------------------------

extern const BildEintrag BILDER_MOSFET[] =
{
    { "mosfet.kennlinien_achsen", kennlinien_achsen },
    { "mosfet.b_symbol", b_symbol },
    { "mosfet.b_aufbau", b_aufbau },
    { "mosfet.b_arten", b_arten },
    { "mosfet.b_n_sperrend", b_n_sperrend },
    { "mosfet.b_p_sperrend", b_p_sperrend },
    { "mosfet.b_n_leitend", b_n_leitend },
    { "mosfet.b_p_leitend", b_p_leitend },
    { "mosfet.b_vergleich", b_vergleich },
    { "mosfet.b_kennlinie", b_kennlinie },
    { "mosfet.b_rdson", b_rdson },
    { "mosfet.b_logic", b_logic },
    { "mosfet.b_low_side", b_low_side },
    { "mosfet.b_pulldown", b_pulldown },
    { "mosfet.b_high_side", b_high_side },
    { "mosfet.b_gate_r", b_gate_r },
    { "mosfet.b_bodydiode", b_bodydiode },
    { "mosfet.b_freilauf", b_freilauf },
    { "mosfet.b_pwm", b_pwm },
    { "mosfet.b_treiber", b_treiber },
    { "mosfet.b_hbruecke", b_hbruecke },
    { "mosfet.b_pegel", b_pegel },
    { "mosfet.b_verpol", b_verpol },
    { "mosfet.b_cmos", b_cmos },
    { "mosfet.b_kuehlung", b_kuehlung },
};

extern const int ANZAHL_BILDER_MOSFET = ANZAHL_VON(BILDER_MOSFET);
