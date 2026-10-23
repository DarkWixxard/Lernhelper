// ============================================================
// ELEKTROTECHNIK: OPERATIONSVERSTÄRKER (OPV)
//
// Lernkarten mit Schaltplan, Erklärung und oft einer Aufgabe.
// Antippen deckt die Lösung auf (lernkarten.cpp).
//
//   +--------------------------------+
//   | <  Invertierender Verstärker   |
//   |        (Schaltplan)            |
//   |  Text ...                      |
//   |  Tippen für die Lösung         |
//   | [< Zurück]   3 / 20 [Weiter >] |
//   +--------------------------------+
//
// Jede Karte hat eine eigene Zeichenfunktion (oder nullptr).
// Die Fläche ist BILD_W x BILD_H = 280 x 110 Punkte groß.
// Bauteile und OPV-Dreieck: siehe zeichnen.h.
// ============================================================

#include "screens.h"
#include "zeichnen.h"

static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }


// ------------------------------------------------------------
// Bilder
// ------------------------------------------------------------

// INHALT-BILDER-ANFANG

// Widerstand oder Kondensator waagrecht (Anschlüsse bei x - 20 und x + 20)
static void element(lv_obj_t *f, int x, int y, bool kondensator, const char *name)
{
    if (kondensator)
        bt_kondensator(f, x, y, false, name);
    else
        bt_widerstand(f, x, y, false, name);
}

// Grundschaltung "invertierend": Eingangsbauteil zum Minus-Eingang,
// Rückkopplung vom Ausgang über ein zweites Bauteil zurück,
// Plus-Eingang an Masse. Wird von mehreren Karten benutzt.
static void invertierer(lv_obj_t *f, bool c_ein, const char *name_ein,
                        bool c_rueck, const char *name_rueck)
{
    bt_opv(f, 170, 65, true, nullptr);

    // Eingang
    beschriftung(f, "Ue", 4, 47);
    linie(f, { P(30, 55), P(70, 55) });
    element(f, 90, 55, c_ein, name_ein);
    linie(f, { P(110, 55), P(140, 55) });

    // Rückkopplung über den OPV
    punkt(f, 125, 55);
    linie(f, { P(125, 55), P(125, 28), P(150, 28) });
    element(f, 170, 28, c_rueck, name_rueck);
    linie(f, { P(190, 28), P(215, 28), P(215, 65) });

    // Ausgang
    punkt(f, 215, 65);
    linie(f, { P(200, 65), P(245, 65) });
    beschriftung(f, "Ua", 249, 57);

    // Plus-Eingang an Masse
    linie(f, { P(140, 75), P(125, 75), P(125, 85) });
    bt_masse(f, 125, 85);
}

static void b_symbol(lv_obj_t *f)
{
    bt_opv(f, 140, 55, true, nullptr);
    beschriftung(f, "U-", 80, 34);
    beschriftung(f, "U+", 80, 56);
    beschriftung(f, "Ua", 176, 36);
    linie(f, { P(100, 45), P(110, 45) });
    linie(f, { P(100, 65), P(110, 65) });
    linie(f, { P(170, 55), P(185, 55) });

    // Versorgung oben und unten
    linie(f, { P(140, 45), P(140, 20) });
    linie(f, { P(140, 65), P(140, 90) });
    beschriftung(f, "+Ub", 146, 10);
    beschriftung(f, "-Ub", 146, 78);
}

static void b_ideal(lv_obj_t *f)
{
    bt_opv(f, 140, 55, true, nullptr);
    linie(f, { P(100, 45), P(110, 45) });
    linie(f, { P(100, 65), P(110, 65) });
    linie(f, { P(170, 55), P(200, 55) });
    beschriftung(f, "Re = ∞", 30, 46, COLOR_HIGHLIGHT);
    beschriftung(f, "V0 = ∞", 112, 10, COLOR_HIGHLIGHT);
    beschriftung(f, "Ra = 0", 178, 62, COLOR_HIGHLIGHT);
}

static void b_regeln(lv_obj_t *f)
{
    bt_opv(f, 160, 60, true, nullptr);

    beschriftung(f, "Ue", 4, 42);
    linie(f, { P(30, 50), P(60, 50) });
    bt_widerstand(f, 80, 50, false, "R1");
    linie(f, { P(100, 50), P(130, 50) });

    punkt(f, 115, 50);
    linie(f, { P(115, 50), P(115, 25), P(140, 25) });
    bt_widerstand(f, 160, 25, false, "R2");
    linie(f, { P(180, 25), P(205, 25), P(205, 60) });

    punkt(f, 205, 60);
    linie(f, { P(190, 60), P(240, 60) });
    beschriftung(f, "Ua", 244, 52);

    linie(f, { P(130, 70), P(115, 70), P(115, 80) });
    bt_masse(f, 115, 80);

    beschriftung(f, "UD ≈ 0", 52, 62, COLOR_HIGHLIGHT);
    beschriftung(f, "I = 0", 130, 84, COLOR_HIGHLIGHT);
}

static void b_symmetrisch(lv_obj_t *f)
{
    // Zwei Batterien in Reihe, die Mitte ist 0 V (Masse)
    bt_batterie(f, 40, 40, true, "12 V");
    bt_batterie(f, 40, 80, true, "12 V");
    punkt(f, 40, 60);
    linie(f, { P(40, 60), P(100, 60) });
    bt_masse(f, 100, 60);
    beschriftung(f, "0 V", 112, 58);

    // Plus- und Minus-Leitung zum OPV
    linie(f, { P(40, 20), P(190, 20), P(190, 50) });
    linie(f, { P(40, 100), P(190, 100), P(190, 70) });
    beschriftung(f, "+12 V", 100, 2, COLOR_HIGHLIGHT);
    beschriftung(f, "-12 V", 100, 82, COLOR_HIGHLIGHT);

    bt_opv(f, 190, 60, true, nullptr);
    linie(f, { P(150, 50), P(160, 50) });
    linie(f, { P(150, 70), P(160, 70) });
    linie(f, { P(220, 60), P(235, 60) });
}

static void b_einfach(lv_obj_t *f)
{
    // Plus-Leitung
    beschriftung(f, "+9 V", 8, 0);
    linie(f, { P(60, 8), P(200, 8), P(200, 50) });

    // Spannungsteiler macht die "künstliche Masse"
    bt_widerstand(f, 60, 28, true, nullptr);
    linie(f, { P(60, 48), P(60, 52) });
    bt_widerstand(f, 60, 72, true, nullptr);
    bt_masse(f, 60, 92);
    beschriftung(f, "10 kΩ", 6, 20);
    beschriftung(f, "10 kΩ", 6, 64);

    punkt(f, 60, 50);
    punkt(f, 100, 50);
    linie(f, { P(60, 50), P(170, 50) });
    bt_kondensator(f, 100, 70, true, "10 µF");
    bt_masse(f, 100, 90);
    beschriftung(f, "4,5 V", 116, 30, COLOR_HIGHLIGHT);

    // OPV mit Plus oben, Versorgung oben 9 V und unten Masse
    bt_opv(f, 200, 60, false, nullptr);
    linie(f, { P(200, 70), P(200, 90) });
    bt_masse(f, 200, 90);
    linie(f, { P(170, 70), P(160, 70) });
    linie(f, { P(230, 60), P(250, 60) });
}

static void b_rail(lv_obj_t *f)
{
    // Versorgung 0 V bis 5 V, die Balken zeigen, wie weit der
    // Ausgang kommt
    beschriftung(f, "+5 V", 4, 12);
    beschriftung(f, "0 V", 4, 92);
    gestrichelt(f, P(44, 20), P(270, 20));
    gestrichelt(f, P(44, 100), P(270, 100));

    linie(f, { P(110, 44), P(110, 99) }, 10);
    beschriftung(f, "LM358", 52, 56);
    beschriftung(f, "3,5 V", 122, 38, COLOR_HIGHLIGHT);

    linie(f, { P(190, 21), P(190, 99) }, 10);
    beschriftung(f, "MCP6002", 202, 52);
}

static void b_komparator(lv_obj_t *f)
{
    bt_opv(f, 80, 55, false, nullptr);
    beschriftung(f, "Ue", 2, 37);
    linie(f, { P(28, 45), P(50, 45) });
    beschriftung(f, "Uref", 2, 57);
    linie(f, { P(38, 65), P(50, 65) });
    linie(f, { P(110, 55), P(135, 55) });
    beschriftung(f, "Ua", 116, 34);

    // Kleines Diagramm: Ue steigt, Ua springt bei Uref
    gestrichelt(f, P(150, 30), P(275, 30));
    linie(f, { P(150, 48), P(275, 8) });
    gestrichelt(f, P(206, 30), P(206, 66), 1);
    linie(f, { P(150, 100), P(206, 100), P(206, 66), P(275, 66) }, 2);
    beschriftung(f, "Ue", 160, 10);
    beschriftung(f, "Uref", 236, 34);
    beschriftung(f, "Ua", 230, 72, COLOR_HIGHLIGHT);
}

static void b_schmitt(lv_obj_t *f)
{
    bt_opv(f, 160, 65, false, nullptr);

    beschriftung(f, "Ue", 4, 47);
    linie(f, { P(30, 55), P(70, 55) });
    bt_widerstand(f, 90, 55, false, "R1");
    linie(f, { P(110, 55), P(130, 55) });

    // Mitkopplung auf den PLUS-Eingang
    punkt(f, 120, 55);
    linie(f, { P(120, 55), P(120, 25), P(140, 25) });
    bt_widerstand(f, 160, 25, false, "R2");
    linie(f, { P(180, 25), P(205, 25), P(205, 65) });

    punkt(f, 205, 65);
    linie(f, { P(190, 65), P(240, 65) });
    beschriftung(f, "Ua", 244, 57);

    linie(f, { P(130, 75), P(120, 75), P(120, 85) });
    bt_masse(f, 120, 85);
}

static void b_invertierend(lv_obj_t *f)
{
    invertierer(f, false, "R1 10 kΩ", false, "R2 47 kΩ");
}

static void b_nichtinvertierend(lv_obj_t *f)
{
    bt_opv(f, 180, 45, true, nullptr);

    // Spannungsteiler R2 / R1 am Minus-Eingang
    punkt(f, 120, 35);
    linie(f, { P(120, 35), P(150, 35) });
    linie(f, { P(120, 35), P(120, 12), P(150, 12) });
    bt_widerstand(f, 170, 12, false, nullptr);
    linie(f, { P(190, 12), P(220, 12), P(220, 45) });
    beschriftung(f, "R2", 226, 14);

    bt_widerstand(f, 120, 55, true, nullptr);
    bt_masse(f, 120, 75);
    beschriftung(f, "R1", 96, 47);

    // Ausgang
    punkt(f, 220, 45);
    linie(f, { P(210, 45), P(250, 45) });
    beschriftung(f, "Ua", 254, 37);

    // Eingang direkt auf PLUS
    linie(f, { P(150, 55), P(140, 55), P(140, 100), P(30, 100) });
    beschriftung(f, "Ue", 4, 92);
}

static void b_folger(lv_obj_t *f)
{
    bt_opv(f, 150, 60, true, nullptr);
    beschriftung(f, "Ue", 14, 62);
    linie(f, { P(40, 70), P(120, 70) });

    // Ausgang direkt zurück auf Minus
    linie(f, { P(120, 50), P(105, 50), P(105, 25), P(195, 25), P(195, 60) });
    punkt(f, 195, 60);
    linie(f, { P(180, 60), P(235, 60) });
    beschriftung(f, "Ua", 239, 52);
}

static void b_summierer(lv_obj_t *f)
{
    bt_opv(f, 200, 60, true, nullptr);

    beschriftung(f, "U1", 4, 22);
    linie(f, { P(30, 30), P(70, 30) });
    bt_widerstand(f, 90, 30, false, "R1 10 kΩ");
    linie(f, { P(110, 30), P(140, 30) });

    beschriftung(f, "U2", 4, 82);
    linie(f, { P(30, 90), P(70, 90) });
    bt_widerstand(f, 90, 90, false, "R2 20 kΩ");
    linie(f, { P(110, 90), P(140, 90) });

    // Sammelleitung zum Minus-Eingang (Summenpunkt)
    linie(f, { P(140, 90), P(140, 8), P(175, 8) });
    punkt(f, 140, 30);
    punkt(f, 140, 50);
    linie(f, { P(140, 50), P(170, 50) });

    bt_widerstand(f, 195, 8, false, nullptr);
    beschriftung(f, "Rf", 188, 14);
    linie(f, { P(215, 8), P(245, 8), P(245, 60) });

    punkt(f, 245, 60);
    linie(f, { P(230, 60), P(270, 60) });
    beschriftung(f, "Ua", 250, 64);

    linie(f, { P(170, 70), P(160, 70), P(160, 80) });
    bt_masse(f, 160, 80);
}

static void b_differenz(lv_obj_t *f)
{
    bt_opv(f, 190, 50, true, nullptr);

    beschriftung(f, "U1", 4, 32);
    linie(f, { P(30, 40), P(70, 40) });
    bt_widerstand(f, 90, 40, false, "R1");
    linie(f, { P(110, 40), P(160, 40) });

    punkt(f, 130, 40);
    linie(f, { P(130, 40), P(130, 12), P(170, 12) });
    bt_widerstand(f, 190, 12, false, nullptr);
    beschriftung(f, "R2", 214, 16);
    linie(f, { P(210, 12), P(235, 12), P(235, 50) });

    punkt(f, 235, 50);
    linie(f, { P(220, 50), P(265, 50) });
    beschriftung(f, "Ua", 244, 54);

    beschriftung(f, "U2", 4, 52);
    linie(f, { P(30, 60), P(70, 60) });
    bt_widerstand(f, 90, 60, false, nullptr);
    beschriftung(f, "R3", 82, 66);
    linie(f, { P(110, 60), P(160, 60) });

    punkt(f, 130, 60);
    linie(f, { P(130, 60), P(130, 85), P(150, 85) });
    bt_widerstand(f, 170, 85, false, nullptr);
    beschriftung(f, "R4", 140, 88);
    linie(f, { P(190, 85), P(200, 85) });
    bt_masse(f, 200, 85);
}

static void b_integrator(lv_obj_t *f)
{
    invertierer(f, false, "R 10 kΩ", true, "C 100 nF");
}

static void b_differenzierer(lv_obj_t *f)
{
    invertierer(f, true, "C 100 nF", false, "R 10 kΩ");
}

static void b_tiefpass(lv_obj_t *f)
{
    bt_opv(f, 180, 70, true, nullptr);

    beschriftung(f, "Ue", 2, 52);
    linie(f, { P(25, 60), P(70, 60) });
    bt_widerstand(f, 90, 60, false, "R1");
    linie(f, { P(110, 60), P(150, 60) });

    // Rückkopplung: R2 und C parallel
    punkt(f, 125, 60);
    punkt(f, 125, 34);
    punkt(f, 225, 34);
    linie(f, { P(125, 60), P(125, 10), P(160, 10) });
    bt_kondensator(f, 180, 10, false, nullptr);
    linie(f, { P(200, 10), P(225, 10), P(225, 70) });
    linie(f, { P(125, 34), P(160, 34) });
    bt_widerstand(f, 180, 34, false, nullptr);
    linie(f, { P(200, 34), P(225, 34) });
    beschriftung(f, "C", 140, 14);
    beschriftung(f, "R2", 204, 14);

    punkt(f, 225, 70);
    linie(f, { P(210, 70), P(255, 70) });
    beschriftung(f, "Ua", 258, 62);

    linie(f, { P(150, 80), P(135, 80), P(135, 88) });
    bt_masse(f, 135, 88);
}

static void b_transimpedanz(lv_obj_t *f)
{
    bt_opv(f, 180, 60, true, nullptr);

    // Fotodiode: Kathode am Minus-Eingang, Anode an Masse
    bt_diode(f, 110, 70, NACH_OBEN, nullptr);
    bt_masse(f, 110, 90);
    pfeil(f, P(84, 58), P(100, 66), 1);
    pfeil(f, P(84, 72), P(100, 80), 1);
    beschriftung(f, "Licht", 36, 56);

    punkt(f, 125, 50);
    linie(f, { P(110, 50), P(150, 50) });
    linie(f, { P(125, 50), P(125, 25), P(160, 25) });
    bt_widerstand(f, 180, 25, false, "Rf 100 kΩ");
    linie(f, { P(200, 25), P(225, 25), P(225, 60) });

    punkt(f, 225, 60);
    linie(f, { P(210, 60), P(255, 60) });
    beschriftung(f, "Ua", 258, 52);

    linie(f, { P(150, 70), P(140, 70), P(140, 90) });
    bt_masse(f, 140, 90);
}

static void b_stromquelle(lv_obj_t *f)
{
    bt_opv(f, 110, 62, false, nullptr);

    // Sollwert auf PLUS
    beschriftung(f, "Uref = 1 V", 2, 34, COLOR_HIGHLIGHT);
    linie(f, { P(30, 52), P(80, 52) });

    // Ausgang steuert die Basis
    linie(f, { P(140, 62), P(150, 62) });
    bt_npn(f, 170, 62, nullptr);

    // Last zwischen +12 V und Kollektor
    beschriftung(f, "+12 V", 126, 0);
    linie(f, { P(170, 2), P(190, 2) });
    bt_widerstand(f, 180, 22, true, "RL");

    // Emitter: Rs nach Masse und Rückführung auf MINUS
    linie(f, { P(180, 82), P(180, 96), P(70, 96), P(70, 72), P(80, 72) });
    punkt(f, 180, 86);
    linie(f, { P(180, 86), P(190, 86) });
    bt_widerstand(f, 210, 86, false, "Rs");
    linie(f, { P(230, 86), P(240, 86) });
    bt_masse(f, 240, 86);
}

static void b_ina(lv_obj_t *f)
{
    // Großes Dreieck mit zwei Anschlüssen für Rg
    linie(f, { P(100, 10), P(100, 100), P(190, 55), P(100, 10) });
    beschriftung(f, "INA", 112, 47);

    linie(f, { P(40, 20), P(100, 20) });
    linie(f, { P(104, 20), P(110, 20) }, 1);
    beschriftung(f, "U-", 16, 12);

    linie(f, { P(40, 90), P(100, 90) });
    linie(f, { P(104, 90), P(110, 90) }, 1);
    linie(f, { P(107, 87), P(107, 93) }, 1);
    beschriftung(f, "U+", 16, 82);

    bt_widerstand(f, 80, 55, true, nullptr);
    linie(f, { P(80, 35), P(100, 35) });
    linie(f, { P(80, 75), P(100, 75) });
    beschriftung(f, "Rg", 52, 47, COLOR_HIGHLIGHT);

    linie(f, { P(190, 55), P(230, 55) });
    beschriftung(f, "Ua", 236, 47);

    // Bezug (Ref) an Masse
    linie(f, { P(150, 75), P(150, 88) });
    bt_masse(f, 150, 88);
    beschriftung(f, "Ref", 160, 82);
}

static void b_offset(lv_obj_t *f)
{
    bt_opv(f, 170, 55, true, nullptr);

    // Beide Eingänge an 0 V, die Offsetspannung als kleine Quelle
    beschriftung(f, "Ue = 0", 4, 47, COLOR_HIGHLIGHT);
    linie(f, { P(140, 45), P(70, 45), P(70, 85) });
    punkt(f, 70, 65);
    bt_masse(f, 70, 85);
    linie(f, { P(70, 65), P(90, 65) });
    bt_batterie(f, 110, 65, false, nullptr);
    beschriftung(f, "Uos", 98, 74);
    linie(f, { P(130, 65), P(140, 65) });

    linie(f, { P(200, 55), P(230, 55) });
    beschriftung(f, "Ua ≠ 0", 204, 32, COLOR_HIGHLIGHT);
}

static void b_gbp(lv_obj_t *f)
{
    // Achsen
    pfeil(f, P(40, 86), P(40, 2));
    pfeil(f, P(40, 86), P(272, 86));
    beschriftung(f, "V", 46, 0);
    beschriftung(f, "f", 262, 66);
    beschriftung(f, "100", 6, 32);
    beschriftung(f, "1", 28, 88);

    // Ohne Gegenkopplung: fällt immer weiter
    linie(f, { P(70, 10), P(240, 86) });
    beschriftung(f, "Leerlauf", 110, 4);

    // Mit Gegenkopplung (V = 100): flach bis fg
    linie(f, { P(40, 40), P(137, 40) }, 4);
    gestrichelt(f, P(137, 40), P(137, 86), 1);
    beschriftung(f, "fg", 130, 88, COLOR_HIGHLIGHT);
    beschriftung(f, "GBP", 226, 88, COLOR_HIGHLIGHT);
}

// Ausgang eines Spannungsfolgers bei einem Sprung am Eingang
static float slew_kurve(float t)
{
    if (t < 0.25f) return -0.8f;
    if (t > 0.6f) return 0.8f;
    return -0.8f + 1.6f * (t - 0.25f) / 0.35f;
}

static void b_slew(lv_obj_t *f)
{
    pfeil(f, P(30, 100), P(272, 100));
    beschriftung(f, "t", 264, 80);

    // Eingang: senkrechter Sprung (gestrichelt)
    gestrichelt(f, P(30, 82), P(88, 82));
    gestrichelt(f, P(88, 82), P(88, 18));
    gestrichelt(f, P(88, 18), P(260, 18));
    beschriftung(f, "Ue", 94, 0);

    // Ausgang: steigt nur mit der Slew Rate (gelb)
    kurve(f, 30, 10, 230, 80, slew_kurve);
    beschriftung(f, "Ua", 190, 26, COLOR_HIGHLIGHT);
    beschriftung(f, "SR = ΔU/Δt", 130, 62, COLOR_HIGHLIGHT);
}

static void b_abblock(lv_obj_t *f)
{
    bt_opv(f, 140, 65, true, nullptr);
    beschriftung(f, "+5 V", 52, 12);
    linie(f, { P(100, 20), P(200, 20) });
    linie(f, { P(140, 20), P(140, 55) });
    punkt(f, 140, 20);

    // 100 nF direkt am Versorgungs-Pin
    bt_kondensator(f, 200, 40, true, "100 nF");
    bt_masse(f, 200, 60);

    linie(f, { P(140, 75), P(140, 90) });
    bt_masse(f, 140, 90);

    linie(f, { P(100, 55), P(110, 55) });
    linie(f, { P(100, 75), P(110, 75) });
    linie(f, { P(170, 65), P(185, 65) });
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
        "Was ist ein OPV?", b_symbol, nullptr,
        "Ein Operationsverstärker (OPV, englisch Op-Amp) hat zwei "
        "Eingänge und einen Ausgang. Minus (U-) heißt invertierender, "
        "Plus (U+) nichtinvertierender Eingang.\n"
        "Er verstärkt den Unterschied UD = U+ - U- sehr stark, "
        "oft 100 000-fach. Strom bekommt er über +Ub und -Ub. "
        "Diese Pins lässt man im Schaltplan oft weg.",
        nullptr
    },
    {
        "Idealer OPV", b_ideal, nullptr,
        "Zum Rechnen nimmt man einen idealen OPV an:\n"
        "• Verstärkung V0 unendlich groß\n"
        "• Eingangswiderstand Re unendlich: Es fließt kein Strom "
        "in die Eingänge.\n"
        "• Ausgangswiderstand Ra = 0: Die Ausgangsspannung bricht "
        "unter Last nicht ein.\n"
        "Echte OPVs kommen dem sehr nahe, darum stimmen die "
        "einfachen Formeln gut.",
        nullptr
    },
    {
        "Die goldenen Regeln", b_regeln, nullptr,
        "Gilt nur MIT Gegenkopplung (Ausgang über ein Bauteil zurück "
        "auf den Minus-Eingang):\n"
        "1. Der OPV regelt seinen Ausgang so, dass zwischen + und - "
        "keine Spannung ist: UD ≈ 0.\n"
        "2. In die Eingänge fließt kein Strom: I = 0.\n"
        "Mit diesen zwei Regeln kannst du fast jede OPV-Schaltung "
        "berechnen.",
        nullptr
    },
    {
        "Symmetrisch ±12 V", b_symmetrisch, nullptr,
        "Klassisch bekommt ein OPV +12 V und -12 V. Die Mitte der "
        "beiden Quellen ist die Masse (0 V). So kann der Ausgang "
        "positiv und negativ werden, z. B. für Audio-Signale.\n"
        "Wichtig: Der Ausgang kommt nie weiter als bis zur "
        "Versorgung, meist sogar 1 bis 2 V weniger.",
        nullptr
    },
    {
        "Einfache Versorgung", b_einfach, nullptr,
        "Viele Schaltungen haben nur eine Spannung, z. B. 9 V und "
        "0 V. Damit ein Wechselsignal nach oben und unten "
        "schwingen kann, erzeugt man eine künstliche Mitte.\n"
        "Wie groß ist sie hier? Wozu ist der Kondensator da?",
        "U = 9 V · 10 kΩ / (10 kΩ + 10 kΩ) = 4,5 V\n"
        "Das Signal schwingt dann um 4,5 V herum.\n"
        "Der Kondensator glättet die Mitte, damit Störungen "
        "nicht in das Signal gelangen."
    },
    {
        "Rail-to-Rail", b_rail, nullptr,
        "\"Rail\" heißt Schiene, gemeint ist die Versorgung. Ein "
        "Rail-to-Rail-OPV kommt am Ausgang fast bis 0 V und fast "
        "bis +Ub (z. B. MCP6002).\n"
        "Der LM358 kommt zwar bis fast 0 V, aber nach oben nur bis "
        "etwa Ub - 1,5 V. An 5 V sind das ca. 3,5 V. Bei 3,3 V "
        "oder 5 V (Mikrocontroller) lohnt sich ein Rail-to-Rail-Typ.",
        nullptr
    },
    {
        "Komparator", b_komparator, nullptr,
        "Ohne Gegenkopplung vergleicht der OPV nur die Eingänge:\n"
        "Ue > Uref → Ausgang springt nach oben (fast +Ub)\n"
        "Ue < Uref → Ausgang springt nach unten\n"
        "Wegen der riesigen Verstärkung gibt es kaum etwas "
        "dazwischen. Beispiel: Licht an, wenn es dunkel wird. "
        "Für schnelle Signale gibt es eigene Komparator-ICs "
        "(z. B. LM393).",
        nullptr
    },
    {
        "Schmitt-Trigger", b_schmitt, nullptr,
        "R2 koppelt auf den PLUS-Eingang zurück (Mitkopplung). "
        "Dadurch gibt es zwei Schaltschwellen (Hysterese), und "
        "ein verrauschtes Signal schaltet nicht ständig hin und her.\n"
        "Aufgabe: R1 = 10 kΩ, R2 = 100 kΩ, der Ausgang ist +10 V "
        "oder -10 V, Minus liegt an 0 V. Bei welchen Ue schaltet er?",
        "Er schaltet, wenn am Plus-Eingang 0 V sind:\n"
        "Ue = -Ua · R1 / R2\n"
        "Ua = -10 V: Ue = +10 V · 0,1 = +1 V\n"
        "Ua = +10 V: Ue = -1 V\n"
        "Er schaltet also bei +1 V nach oben und bei -1 V nach "
        "unten. Hysterese: 2 V."
    },
    {
        "Invertierend", b_invertierend, nullptr,
        "Invertierender Verstärker: V = -R2 / R1. Das Minus heißt: "
        "Der Ausgang ist umgedreht.\n"
        "Aufgabe: R1 = 10 kΩ, R2 = 47 kΩ, Ue = 0,5 V. Wie groß ist "
        "die Verstärkung, wie groß Ua?",
        "V = -R2 / R1 = -47 kΩ / 10 kΩ = -4,7\n"
        "Ua = V · Ue = -4,7 · 0,5 V = -2,35 V\n"
        "Warum? Minus liegt auf 0 V (Regel 1). Durch R1 fließen "
        "0,5 V / 10 kΩ = 50 µA, die müssen durch R2 weiter "
        "(Regel 2): 50 µA · 47 kΩ = 2,35 V."
    },
    {
        "Nichtinvertierend", b_nichtinvertierend, nullptr,
        "Nichtinvertierender Verstärker: Ue geht direkt auf Plus, "
        "der Ausgang hat dasselbe Vorzeichen.\n"
        "V = 1 + R2 / R1 (immer mindestens 1)\n"
        "Aufgabe: R1 = 10 kΩ, R2 = 22 kΩ, Ue = 1 V. Berechne V "
        "und Ua.",
        "V = 1 + 22 kΩ / 10 kΩ = 3,2\n"
        "Ua = 3,2 · 1 V = 3,2 V\n"
        "Vorteil: Der Eingang belastet die Quelle fast nicht, "
        "weil in den Plus-Eingang kein Strom fließt."
    },
    {
        "Spannungsfolger", b_folger, nullptr,
        "Der Ausgang ist direkt mit Minus verbunden. Dann gilt "
        "Ua = Ue, also V = 1.\n"
        "Wozu? Der Eingang braucht fast keinen Strom, der Ausgang "
        "kann viel liefern. Man nennt das Impedanzwandler oder "
        "Puffer. Beispiel: Ein Spannungsteiler mit großen "
        "Widerständen soll eine Last treiben, ohne einzubrechen.",
        nullptr
    },
    {
        "Summierverstärker", b_summierer, nullptr,
        "Mehrere Eingänge werden am Minus-Eingang addiert:\n"
        "Ua = -(Rf/R1 · U1 + Rf/R2 · U2)\n"
        "So arbeitet z. B. ein einfaches Mischpult.\n"
        "Aufgabe: Rf = 20 kΩ, U1 = 1 V, U2 = 2 V. Wie groß ist Ua?",
        "Ua = -(20/10 · 1 V + 20/20 · 2 V)\n"
        "Ua = -(2 V + 2 V) = -4 V\n"
        "Jeder Eingang hat seine eigene Verstärkung. Sie "
        "stören sich nicht, weil Minus auf 0 V liegt."
    },
    {
        "Differenzverstärker", b_differenz, nullptr,
        "Er verstärkt nur den Unterschied von U2 und U1 (Subtrahierer). "
        "Mit R1 = R3 und R2 = R4 gilt:\n"
        "Ua = R2 / R1 · (U2 - U1)\n"
        "Aufgabe: R1 = R3 = 10 kΩ, R2 = R4 = 100 kΩ, U1 = 1,20 V, "
        "U2 = 1,25 V. Wie groß ist Ua?",
        "U2 - U1 = 0,05 V\n"
        "Ua = 100 kΩ / 10 kΩ · 0,05 V = 10 · 0,05 V = 0,5 V\n"
        "Gleiche Anteile in U1 und U2 (z. B. Brummen) fallen weg. "
        "Dafür müssen die Widerstände sehr genau passen."
    },
    {
        "Integrator", b_integrator, nullptr,
        "Statt R2 sitzt ein Kondensator in der Rückkopplung. Bei "
        "konstantem Ue läuft Ua gleichmäßig (wie eine Rampe) weg:\n"
        "Steigung = -Ue / (R · C)\n"
        "Aufgabe: R = 10 kΩ, C = 100 nF, Ue = 1 V, am Anfang "
        "Ua = 0 V. Wo steht Ua nach 2 ms?",
        "R · C = 10 kΩ · 100 nF = 1 ms\n"
        "Steigung = -1 V / 1 ms = -1 V pro ms\n"
        "Nach 2 ms: Ua = -2 V\n"
        "Ua läuft weiter, bis der OPV an seiner Grenze anstößt. "
        "Aus einem Rechteck wird ein Dreieck."
    },
    {
        "Differenzierer", b_differenzierer, nullptr,
        "Kondensator und Widerstand sind getauscht. Ua hängt davon "
        "ab, wie schnell sich Ue ändert:\n"
        "Ua = -R · C · ΔUe/Δt\n"
        "Aufgabe: R = 10 kΩ, C = 100 nF. Ue steigt gleichmäßig um "
        "1 V pro ms. Wie groß ist Ua?",
        "ΔUe/Δt = 1 V / 1 ms = 1000 V/s\n"
        "Ua = -10 kΩ · 100 nF · 1000 V/s\n"
        "Ua = -1 ms · 1000 V/s = -1 V\n"
        "Achtung: Er verstärkt auch Rauschen stark. In der Praxis "
        "kommt ein kleiner Widerstand vor den Kondensator."
    },
    {
        "Aktiver Tiefpass", b_tiefpass, nullptr,
        "C parallel zu R2: Bei tiefen Frequenzen wirkt nur R2 "
        "(V = -R2/R1), bei hohen schließt C die Rückkopplung kurz.\n"
        "Grenzfrequenz: fg = 1 / (2 · π · R2 · C)\n"
        "Aufgabe: R1 = R2 = 10 kΩ, C = 10 nF. Wie groß ist fg?",
        "fg = 1 / (2 · π · 10 kΩ · 10 nF)\n"
        "fg = 1 / (2 · 3,14 · 0,0001 s)\n"
        "fg ≈ 1590 Hz ≈ 1,6 kHz\n"
        "Darunter: V = -1. Darüber fällt die Verstärkung, bei "
        "fg ist sie auf 70 % (-3 dB) gesunken."
    },
    {
        "Strom → Spannung", b_transimpedanz, nullptr,
        "Transimpedanzverstärker: Eine Fotodiode liefert einen "
        "winzigen Strom I. Der Strom fließt über Rf, Minus bleibt "
        "auf 0 V. Am Ausgang: Ua = I · Rf\n"
        "Aufgabe: Die Fotodiode liefert 10 µA, Rf = 100 kΩ. "
        "Wie groß ist Ua?",
        "Ua = I · Rf = 10 µA · 100 kΩ = 1 V\n"
        "Vorteil: An der Diode liegt immer 0 V, sie arbeitet "
        "dadurch sehr gleichmäßig (linear) und schnell."
    },
    {
        "Konstantstromquelle", b_stromquelle, nullptr,
        "Der OPV regelt die Basis so, dass am Emitter genau Uref "
        "liegt (Regel 1). Dann fließt durch Rs: I = Uref / Rs.\n"
        "Fast derselbe Strom fließt durch die Last RL, egal wie "
        "groß RL ist (solange die Spannung reicht).\n"
        "Aufgabe: Uref = 1 V, Rs = 100 Ω. Wie groß ist I?",
        "I = Uref / Rs = 1 V / 100 Ω = 10 mA\n"
        "Der Basisstrom ist winzig, darum fließen auch durch RL "
        "fast genau 10 mA.\n"
        "Bei 12 V darf RL höchstens ca. (12 V - 1 V) / 10 mA "
        "≈ 1 kΩ groß sein, sonst reicht die Spannung nicht."
    },
    {
        "Instrumentenverstärker", b_ina, nullptr,
        "Ein fertiger Differenzverstärker im IC (z. B. INA128, "
        "innen drei OPVs). Er hat sehr hohe Eingangswiderstände "
        "und unterdrückt Störungen sehr gut. Typisch für Sensoren "
        "wie Wägezellen (Messbrücken).\n"
        "Die Verstärkung stellt man mit einem Widerstand Rg ein. "
        "Beim INA128: G = 1 + 50 kΩ / Rg.\n"
        "Welches G ergibt Rg = 1 kΩ?",
        "G = 1 + 50 kΩ / 1 kΩ = 1 + 50 = 51\n"
        "Ua = G · (U+ - U-) (bezogen auf Ref)\n"
        "Bei 20 mV Unterschied: Ua = 51 · 20 mV = 1,02 V"
    },
    {
        "Offset", b_offset, nullptr,
        "Echte OPVs sind nicht perfekt: Auch bei Ue = 0 ist der "
        "Ausgang nicht genau 0 V. Man stellt sich eine kleine "
        "Spannung Uos (Offsetspannung) am Eingang vor, beim LM358 "
        "einige mV (z. B. 2 mV). Außerdem fließen winzige Eingangsströme "
        "Ib (LM358: nA, TL072 mit JFET-Eingang: nur pA).\n"
        "Aufgabe: Ein nichtinvertierender Verstärker mit V = 100 "
        "hat Uos = 2 mV. Welcher Fehler steht am Ausgang?",
        "Fehler = Uos · V = 2 mV · 100 = 200 mV = 0,2 V\n"
        "Bei großer Verstärkung stört der Offset also deutlich. "
        "Abhilfe: OPV mit kleinem Offset (z. B. OP07) oder "
        "Offset abgleichen."
    },
    {
        "Bandbreite (GBP)", b_gbp, nullptr,
        "Die Verstärkung ohne Gegenkopplung fällt mit der "
        "Frequenz. Verstärkung mal Bandbreite bleibt dabei etwa "
        "gleich: das Verstärkungs-Bandbreite-Produkt (GBP).\n"
        "fg = GBP / V\n"
        "Aufgabe: Der LM358 hat GBP ≈ 1 MHz. Bis zu welcher "
        "Frequenz schafft er V = 100? Und der TL072 (3 MHz)?",
        "LM358: fg = 1 MHz / 100 = 10 kHz\n"
        "TL072: fg = 3 MHz / 100 = 30 kHz\n"
        "Für Audio (bis 20 kHz) mit V = 100 reicht der LM358 "
        "also nicht. Tipp: lieber zwei Stufen mit V = 10."
    },
    {
        "Slew Rate", b_slew, nullptr,
        "Die Slew Rate (SR) sagt, wie schnell sich der Ausgang "
        "höchstens ändern kann, in V/µs. Ein Sprung am Eingang "
        "wird zur Rampe.\n"
        "Für einen Sinus mit Spitze Û gilt: fmax = SR / (2 · π · Û)\n"
        "Aufgabe: LM358 mit SR = 0,3 V/µs, Û = 10 V. Wie groß ist "
        "fmax?",
        "fmax = 300 000 V/s / (2 · π · 10 V)\n"
        "fmax = 300 000 / 62,8 Hz ≈ 4,8 kHz\n"
        "Darüber wird der Sinus zum Dreieck verzerrt. Der TL072 "
        "(ca. 13 V/µs) schafft hier über 200 kHz."
    },
    {
        "Typische OPV-ICs", nullptr,
        "Typ      Eingang  Versorgung\n"
        "LM358    bipolar  3...32 V\n"
        "TL072    JFET     ±5...±15 V\n"
        "NE5532   bipolar  ±5...±15 V\n"
        "MCP6002  CMOS     1,8...6 V",
        "Alle vier haben zwei OPVs in einem 8-poligen Gehäuse.\n"
        "• LM358: billig, Allrounder, auch mit nur 5 V\n"
        "• TL072: JFET, winzige Eingangsströme, Audio\n"
        "• NE5532: sehr rauscharm, Audio-Klassiker\n"
        "• MCP6002: Rail-to-Rail, ideal für 3,3 V",
        nullptr
    },
    {
        "Pinbelegung LM358", nullptr,
        "        +--U--+\n"
        "  OUT1 -|1   8|- V+\n"
        "  IN1- -|2   7|- OUT2\n"
        "  IN1+ -|3   6|- IN2-\n"
        "GND/V- -|4   5|- IN2+\n"
        "        +-----+",
        "Die Kerbe (U) zeigt nach oben, Pin 1 ist links oben. "
        "Gezählt wird gegen den Uhrzeigersinn.\n"
        "TL072, NE5532 und MCP6002 haben dieselbe Belegung. "
        "Nicht benutzte OPVs: Ausgang mit Minus verbinden und "
        "Plus auf eine feste Spannung legen.",
        nullptr
    },
    {
        "Fehler und Tipps", b_abblock, nullptr,
        "• 100 nF so nah wie möglich an jeden Versorgungs-Pin\n"
        "• Der Ausgang erreicht die Versorgung (fast) nie\n"
        "• Eingangsspannung nie über die Versorgung hinaus\n"
        "• Regel UD ≈ 0 gilt nur mit Gegenkopplung\n"
        "• Als Komparator ist ein OPV langsam, besser LM393\n"
        "• Minus und Plus vertauscht? Dann kippt der Ausgang "
        "an die Grenze",
        nullptr
    },
// INHALT-THEMEN-ENDE
};

static constexpr int ANZAHL = ANZAHL_VON(THEMEN);


// ------------------------------------------------------------
// Seite
// ------------------------------------------------------------

static Lernstapel stapel = { "OPV", ANZAHL, nullptr, nullptr, 0,
                             "Tippen für die Lösung", 0, THEMEN };

static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

void show_opv()
{
    show_lernkarten(stapel, back_to_elektro);
}

void opv_fortschritt_zuruecksetzen() { stapel.current = 0; }

int anzahl_opv() { return ANZAHL; }


// Für die Suchliste (elektrotechnik.cpp)
static int  liste_anzahl() { return ANZAHL; }
static void liste_text(int i, const char **a, const char **b) { *a = THEMEN[i].titel; *b = "OPV"; }
static void liste_oeffnen(int i, lv_event_cb_t z) { stapel.current = i; show_lernkarten(stapel, z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle OPV_QUELLE = { liste_anzahl, liste_text, liste_oeffnen };
