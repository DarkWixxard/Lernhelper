// ============================================================
// BILDER: OPV
//
// Automatisch erzeugt von SD_Version/Werkzeuge/aus_altem_projekt.py
// aus opv.cpp des alten Projekts. Die Textdateien auf der SD-Karte
// rufen die Bilder über ihren Namen auf, z. B.
//   bild: opv.b_symbol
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
// Namen der Bilder
// ------------------------------------------------------------

extern const BildEintrag BILDER_OPV[] =
{
    { "opv.b_symbol", b_symbol },
    { "opv.b_ideal", b_ideal },
    { "opv.b_regeln", b_regeln },
    { "opv.b_symmetrisch", b_symmetrisch },
    { "opv.b_einfach", b_einfach },
    { "opv.b_rail", b_rail },
    { "opv.b_komparator", b_komparator },
    { "opv.b_schmitt", b_schmitt },
    { "opv.b_invertierend", b_invertierend },
    { "opv.b_nichtinvertierend", b_nichtinvertierend },
    { "opv.b_folger", b_folger },
    { "opv.b_summierer", b_summierer },
    { "opv.b_differenz", b_differenz },
    { "opv.b_integrator", b_integrator },
    { "opv.b_differenzierer", b_differenzierer },
    { "opv.b_tiefpass", b_tiefpass },
    { "opv.b_transimpedanz", b_transimpedanz },
    { "opv.b_stromquelle", b_stromquelle },
    { "opv.b_ina", b_ina },
    { "opv.b_offset", b_offset },
    { "opv.b_gbp", b_gbp },
    { "opv.b_slew", b_slew },
    { "opv.b_abblock", b_abblock },
};

extern const int ANZAHL_BILDER_OPV = ANZAHL_VON(BILDER_OPV);
