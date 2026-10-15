// ============================================================
// ELEKTROTECHNIK: BAUTEILE
//
// Jede Karte zeigt ein Bauteil mit Schaltzeichen,
// Formelzeichen, Einheit, Formel und einer kurzen Erklärung.
//
//   +--------------------------------+
//   | <       ELEKTROTECHNIK         |
//   |  Widerstand        --[___]--   |
//   |  Formelzeichen: R              |
//   |  Einheit: Ohm (Ω)              |
//   |  U = R * I                     |
//   |  Begrenzt den Strom im         |
//   |  Stromkreis. ...               |
//   | [< Zurück]   1 / 28 [Weiter >] |
//   +--------------------------------+
// ============================================================

#include <math.h>
#include "screens.h"


// ------------------------------------------------------------
// Bauteile
// ------------------------------------------------------------

// Welches Schaltzeichen gezeichnet werden soll
enum class Symbol
{
    Widerstand,
    Potentiometer,
    NTC,
    PTC,
    LDR,
    Kondensator,
    Elko,
    Spule,
    Diode,
    ZDiode,
    Freilaufdiode,
    LED,
    Transistor,
    PNP,
    Lampe,
    Batterie,
    Wechselspannung,
    Schalter,
    Taster,
    Relais,
    Sicherung,
    Motor,
    Generator,
    Transformator,
    Lautsprecher,
    Voltmeter,
    Amperemeter,
    Masse
};

struct Bauteil
{
    const char *name;
    Symbol      symbol;
    const char *formelzeichen;
    const char *einheit;
    const char *formel;
    const char *erklaerung;   // höchstens 3 Zeilen auf dem Display
};

// Umlaute und Ω sind erlaubt, die eigene Schrift (lernfont)
// enthält sie. "-" bei der Einheit heißt: Das Bauteil hat keinen eigenen
// Kennwert mit Einheit.
static const Bauteil BAUTEILE[] =
{
    {
        "Widerstand", Symbol::Widerstand,
        "R", "Ohm (Ω)",
        "U = R * I",
        "Begrenzt den Strom im Stromkreis. Je größer R, "
        "desto kleiner der Strom bei gleicher Spannung."
    },
    {
        "Potentiometer", Symbol::Potentiometer,
        "R", "Ohm (Ω)",
        "U2 = U * R2 / R",
        "Einstellbarer Widerstand mit Schleifer. Damit kann "
        "man eine Teilspannung abgreifen, z. B. für Lautstärke."
    },
    {
        "NTC", Symbol::NTC,
        "R", "Ohm (Ω)",
        "warm: R kleiner",
        "Heißleiter: Sein Widerstand sinkt, wenn er wärmer "
        "wird. Wird oft als Temperatursensor verwendet."
    },
    {
        "PTC", Symbol::PTC,
        "R", "Ohm (Ω)",
        "warm: R größer",
        "Kaltleiter: Sein Widerstand steigt mit der Temperatur. "
        "Dient z. B. als selbst rückstellende Sicherung."
    },
    {
        "LDR", Symbol::LDR,
        "R", "Ohm (Ω)",
        "hell: R kleiner",
        "Fotowiderstand: Je mehr Licht auf ihn fällt, desto "
        "kleiner ist sein Widerstand."
    },
    {
        "Kondensator", Symbol::Kondensator,
        "C", "Farad (F)",
        "Q = C * U",
        "Speichert Ladung zwischen zwei Platten. Gleichstrom "
        "sperrt er, Wechselstrom lässt er durch."
    },
    {
        "Elko", Symbol::Elko,
        "C", "Farad (F)",
        "Q = C * U",
        "Elektrolytkondensator mit großer Kapazität. Er ist "
        "gepolt: Plus an Plus, sonst kann er platzen."
    },
    {
        "Spule", Symbol::Spule,
        "L", "Henry (H)",
        "U = L * dI/dt",
        "Gewickelter Draht. Speichert Energie im Magnetfeld "
        "und wehrt sich gegen schnelle Stromänderungen."
    },
    {
        "Diode", Symbol::Diode,
        "D", "-",
        "UF = ca. 0,7 V",
        "Lässt Strom nur in Pfeilrichtung durch. Bei Silizium "
        "fallen in Durchlassrichtung etwa 0,7 V ab."
    },
    {
        "Z-Diode", Symbol::ZDiode,
        "UZ", "Volt (V)",
        "Rv = (U - UZ) / I",
        "Wird in Sperrrichtung betrieben. Ab der Z-Spannung UZ "
        "leitet sie und hält die Spannung fast konstant."
    },
    {
        "Freilaufdiode", Symbol::Freilaufdiode,
        "D", "-",
        "U = -L * dI/dt",
        "Parallel zu Spule oder Relais, Strich an Plus. Fängt "
        "beim Abschalten die hohe Induktionsspannung ab."
    },
    {
        "LED", Symbol::LED,
        "D", "-",
        "Rv = (U - UF) / I",
        "Leuchtdiode: leuchtet, wenn Strom in Durchlassrichtung "
        "fließt. Braucht immer einen Vorwiderstand Rv."
    },
    {
        "NPN-Transistor", Symbol::Transistor,
        "T", "-",
        "IC = B * IB",
        "Verstärker und Schalter. Ein kleiner Basisstrom IB "
        "steuert einen großen Kollektorstrom IC (hier NPN)."
    },
    {
        "PNP-Transistor", Symbol::PNP,
        "T", "-",
        "IC = B * IB",
        "Wie NPN, aber umgekehrt gepolt: Emitter an Plus, "
        "der Pfeil zeigt hinein. Leitet bei negativer Basis."
    },
    {
        "Lampe", Symbol::Lampe,
        "P", "Watt (W)",
        "P = U * I",
        "Wandelt elektrische Energie in Licht und Wärme um. "
        "P sagt, wie viel Energie pro Sekunde umgesetzt wird."
    },
    {
        "Batterie", Symbol::Batterie,
        "U", "Volt (V)",
        "Q = I * t",
        "Liefert Gleichspannung aus chemischer Energie. Langer "
        "Strich = Pluspol, kurzer dicker Strich = Minuspol."
    },
    {
        "AC-Quelle", Symbol::Wechselspannung,
        "U", "Volt (V)",
        "f = 1 / T",
        "Wechselspannungsquelle: Die Spannung wechselt ständig "
        "die Richtung. Steckdose: 230 V mit 50 Hz."
    },
    {
        "Schalter", Symbol::Schalter,
        "S", "-",
        "offen: I = 0",
        "Öffnet oder schließt den Stromkreis. Er wird immer "
        "im Ruhezustand gezeichnet, hier also offen."
    },
    {
        "Taster", Symbol::Taster,
        "S", "-",
        "nur gedrückt: zu",
        "Schließt nur, solange man drückt. Beim Loslassen "
        "öffnet eine Feder den Kontakt wieder."
    },
    {
        "Relais", Symbol::Relais,
        "K", "-",
        "Spule an: Kontakt zu",
        "Ein Elektromagnet betätigt den Schalter. Ein kleiner "
        "Steuerstrom schaltet einen getrennten Laststrom."
    },
    {
        "Sicherung", Symbol::Sicherung,
        "F", "Ampere (A)",
        "I > IN: aus",
        "Schützt Leitungen. Ist der Strom zu groß (über IN), "
        "schmilzt der Draht und trennt den Kreis."
    },
    {
        "Motor", Symbol::Motor,
        "M", "Watt (W)",
        "P = U * I",
        "Wandelt elektrische Energie in Bewegung um. Grundlage: "
        "Kraft auf einen Leiter mit Strom im Magnetfeld."
    },
    {
        "Generator", Symbol::Generator,
        "G", "Watt (W)",
        "P = U * I",
        "Wandelt Bewegung in elektrische Energie um: Eine Spule "
        "dreht sich im Magnetfeld (Induktion)."
    },
    {
        "Transformator", Symbol::Transformator,
        "T", "-",
        "U1 / U2 = N1 / N2",
        "Wandelt Wechselspannung um, z. B. 230 V in 12 V. "
        "Die Windungszahlen N geben das Verhältnis vor."
    },
    {
        "Lautsprecher", Symbol::Lautsprecher,
        "B", "Ohm (Ω)",
        "P = U * I",
        "Wandelt elektrische Schwingungen in Schall um. Eine "
        "Spule im Magnetfeld bewegt die Membran."
    },
    {
        "Voltmeter", Symbol::Voltmeter,
        "U", "Volt (V)",
        "parallel messen",
        "Misst die Spannung. Wird parallel zum Bauteil "
        "angeschlossen und hat einen sehr großen Innenwiderstand."
    },
    {
        "Amperemeter", Symbol::Amperemeter,
        "I", "Ampere (A)",
        "in Reihe messen",
        "Misst den Strom. Wird in Reihe geschaltet und hat "
        "einen sehr kleinen Innenwiderstand."
    },
    {
        "Masse / Erde", Symbol::Masse,
        "-", "Volt (V)",
        "U = 0 V",
        "Bezugspunkt mit 0 V für alle Spannungen. Alle "
        "Masse-Zeichen im Schaltplan sind verbunden."
    },
};

static constexpr int ANZAHL = sizeof(BAUTEILE) / sizeof(BAUTEILE[0]);


// ------------------------------------------------------------
// Schaltzeichen zeichnen
// ------------------------------------------------------------
//
// Die Zeichenfläche ist 120 x 60 Pixel groß, die Leitung
// verläuft in der Mitte (y = 30). Alle Zeichen nach
// DIN EN 60617.
//
// LVGL merkt sich nur einen Zeiger auf die Punkte, deshalb
// müssen sie "static" sein und dauerhaft im Speicher bleiben.

// Anzahl der Punkte in einem Array
#define PUNKTE(arr) (sizeof(arr) / sizeof(arr[0]))

// Gemeinsame Anschlussleitungen
static const lv_point_precise_t WIRE_L_30[] = { {  0, 30 }, {  30, 30 } };
static const lv_point_precise_t WIRE_R_90[] = { { 90, 30 }, { 120, 30 } };
static const lv_point_precise_t WIRE_L_40[] = { {  0, 30 }, {  40, 30 } };
static const lv_point_precise_t WIRE_R_80[] = { { 80, 30 }, { 120, 30 } };
static const lv_point_precise_t WIRE_L_44[] = { {  0, 30 }, {  44, 30 } };
static const lv_point_precise_t WIRE_R_68[] = { { 68, 30 }, { 120, 30 } };
static const lv_point_precise_t WIRE_FULL[] = { {  0, 30 }, { 120, 30 } };

// Potentiometer: Schleifer-Pfeil von oben
static const lv_point_precise_t POTI_STIEL[] = { { 60, 0 }, { 60, 16 } };
static const lv_point_precise_t POTI_SPITZE[] = { { 55, 10 }, { 60, 16 }, { 65, 10 } };

// Kondensator
static const lv_point_precise_t C_WIRE_LEFT[]   = { {  0, 30 }, {  52, 30 } };
static const lv_point_precise_t C_PLATE_LEFT[]  = { { 52,  8 }, {  52, 52 } };
static const lv_point_precise_t C_PLATE_RIGHT[] = { { 68,  8 }, {  68, 52 } };
static const lv_point_precise_t C_WIRE_RIGHT[]  = { { 68, 30 }, { 120, 30 } };

// Spule: wird beim ersten Gebrauch berechnet (4 Halbkreise)
static lv_point_precise_t SPULE_BOEGEN[4 * 9];
static const lv_point_precise_t SPULE_WIRE_L[] = { {  0, 30 }, {  24, 30 } };
static const lv_point_precise_t SPULE_WIRE_R[] = { { 96, 30 }, { 120, 30 } };

// Diode: Dreieck zeigt in Durchlassrichtung, Strich = Kathode
static const lv_point_precise_t DIODE_DREIECK[] = { { 44, 16 }, { 44, 44 }, { 68, 30 }, { 44, 16 } };
static const lv_point_precise_t DIODE_STRICH[]  = { { 68, 16 }, { 68, 44 } };

// LED: zwei Pfeile für das ausgestrahlte Licht
static const lv_point_precise_t LED_PFEIL1[]  = { { 64, 16 }, { 74,  6 } };
static const lv_point_precise_t LED_SPITZE1[] = { { 68,  7 }, { 74,  6 }, { 73, 12 } };
static const lv_point_precise_t LED_PFEIL2[]  = { { 72, 18 }, { 82,  8 } };
static const lv_point_precise_t LED_SPITZE2[] = { { 76,  9 }, { 82,  8 }, { 81, 14 } };

// Transistor (NPN): Basis links, Kollektor oben, Emitter unten
static const lv_point_precise_t T_BASIS[]     = { {  0, 30 }, { 48, 30 } };
static const lv_point_precise_t T_BALKEN[]    = { { 48, 12 }, { 48, 48 } };
static const lv_point_precise_t T_KOLLEKTOR[] = { { 48, 22 }, { 72,  8 }, { 72, 0 } };
static const lv_point_precise_t T_EMITTER[]   = { { 48, 38 }, { 72, 52 }, { 72, 60 } };
static const lv_point_precise_t T_PFEIL[]     = { { 61, 50 }, { 70, 51 }, { 65, 43 } };

// Lampe: Kreis mit Kreuz
static const lv_point_precise_t LAMPE_WIRE_L[] = { {  0, 30 }, {  42, 30 } };
static const lv_point_precise_t LAMPE_WIRE_R[] = { { 78, 30 }, { 120, 30 } };
static const lv_point_precise_t LAMPE_X1[]     = { { 47, 17 }, { 73, 43 } };
static const lv_point_precise_t LAMPE_X2[]     = { { 47, 43 }, { 73, 17 } };

// Batterie: langer Strich = Plus, kurzer dicker Strich = Minus
static const lv_point_precise_t BAT_WIRE_L[] = { {  0, 30 }, {  52, 30 } };
static const lv_point_precise_t BAT_PLUS[]   = { { 52, 10 }, {  52, 50 } };
static const lv_point_precise_t BAT_MINUS[]  = { { 64, 20 }, {  64, 40 } };
static const lv_point_precise_t BAT_WIRE_R[] = { { 64, 30 }, { 120, 30 } };

// Schalter (Schliesser), im Ruhezustand offen
static const lv_point_precise_t SCHALTER_HEBEL[] = { { 40, 30 }, { 76, 12 } };

// NTC / PTC: Schräger Strich durch den Widerstand mit Knick
static const lv_point_precise_t THERMO_STRICH[] = { { 14, 52 }, { 26, 52 }, { 96, 8 } };

// LDR: zwei Pfeile, die auf den Widerstand zeigen (Licht fällt ein)
static const lv_point_precise_t LDR_PFEIL1[]  = { { 36,  0 }, { 48, 14 } };
static const lv_point_precise_t LDR_SPITZE1[] = { { 42, 11 }, { 48, 14 }, { 46,  7 } };
static const lv_point_precise_t LDR_PFEIL2[]  = { { 50,  0 }, { 62, 14 } };
static const lv_point_precise_t LDR_SPITZE2[] = { { 56, 11 }, { 62, 14 }, { 60,  7 } };

// Elko: Plus-Platte als Rechteck, Minus-Platte gefüllt
static const lv_point_precise_t ELKO_WIRE_L[] = { {  0, 30 }, {  48, 30 } };
static const lv_point_precise_t ELKO_MINUS[]  = { { 68,  8 }, {  68, 52 } };

// Z-Diode: Kathodenstrich mit abgeknickten Enden
static const lv_point_precise_t ZDIODE_STRICH[] = { { 63, 12 }, { 68, 16 }, { 68, 44 }, { 73, 48 } };

// Freilaufdiode: Spule oben, Diode (Strich links = Plus) unten
static lv_point_precise_t FREILAUF_BOEGEN[4 * 9];
static const lv_point_precise_t FL_WIRE_L[]   = { {   0, 30 }, {  16, 30 } };
static const lv_point_precise_t FL_WIRE_R[]   = { { 104, 30 }, { 120, 30 } };
static const lv_point_precise_t FL_LINKS[]    = { {  16, 14 }, {  16, 46 } };
static const lv_point_precise_t FL_RECHTS[]   = { { 104, 14 }, { 104, 46 } };
static const lv_point_precise_t FL_OBEN_L[]   = { {  16, 14 }, {  36, 14 } };
static const lv_point_precise_t FL_OBEN_R[]   = { {  84, 14 }, { 104, 14 } };
static const lv_point_precise_t FL_UNTEN_L[]  = { {  16, 46 }, {  52, 46 } };
static const lv_point_precise_t FL_UNTEN_R[]  = { {  68, 46 }, { 104, 46 } };
static const lv_point_precise_t FL_DREIECK[]  = { {  68, 37 }, {  68, 55 }, { 52, 46 }, { 68, 37 } };
static const lv_point_precise_t FL_STRICH[]   = { {  52, 37 }, {  52, 55 } };

// PNP: Emitter oben, Pfeil zeigt zur Basis hin
static const lv_point_precise_t PNP_EMITTER[]   = { { 48, 22 }, { 72,  8 }, { 72,  0 } };
static const lv_point_precise_t PNP_PFEIL[]     = { { 64, 17 }, { 55, 18 }, { 60, 10 } };
static const lv_point_precise_t PNP_KOLLEKTOR[] = { { 48, 38 }, { 72, 52 }, { 72, 60 } };

// Wechselspannungsquelle: Sinuskurve im Kreis (wird berechnet)
static lv_point_precise_t SINUS[13];

// Taster: Hebel wie beim Schalter, dazu der Druckknopf
static const lv_point_precise_t TASTER_STOESSEL[] = { { 58, 21 }, { 58,  4 } };
static const lv_point_precise_t TASTER_KNOPF[]    = { { 50,  4 }, { 66,  4 } };

// Relais: Spule links (eigener Steuerkreis), Kontakt rechts
static const lv_point_precise_t REL_SPULE_O[]  = { { 15,  0 }, {  15, 16 } };
static const lv_point_precise_t REL_SPULE_U[]  = { { 15, 44 }, {  15, 60 } };
static const lv_point_precise_t REL_WIRKLINIE[]= { { 26, 30 }, {  83, 38 } };
static const lv_point_precise_t REL_WIRE_L[]   = { { 50, 46 }, {  66, 46 } };
static const lv_point_precise_t REL_HEBEL[]    = { { 66, 46 }, { 100, 30 } };
static const lv_point_precise_t REL_WIRE_R[]   = { { 102, 46 }, { 120, 46 } };

// Transformator: zwei sich überlappende Kreise
static const lv_point_precise_t TRAFO_WIRE_L[] = { {  0, 30 }, {  36, 30 } };
static const lv_point_precise_t TRAFO_WIRE_R[] = { { 84, 30 }, { 120, 30 } };

// Lautsprecher: Rechteck mit Trichter (Membran)
static const lv_point_precise_t LS_WIRE_O[]   = { {  0, 24 }, { 42, 24 } };
static const lv_point_precise_t LS_WIRE_U[]   = { {  0, 36 }, { 42, 36 } };
static const lv_point_precise_t LS_TRICHTER[] = { { 52, 18 }, { 68,  4 }, { 68, 56 }, { 52, 42 } };

// Masse / Erde: senkrechter Strich und drei kürzer werdende Striche
static const lv_point_precise_t MASSE_STIEL[] = { { 60,  0 }, { 60, 30 } };
static const lv_point_precise_t MASSE_1[]     = { { 40, 30 }, { 80, 30 } };
static const lv_point_precise_t MASSE_2[]     = { { 47, 39 }, { 73, 39 } };
static const lv_point_precise_t MASSE_3[]     = { { 54, 48 }, { 66, 48 } };


static void add_line(lv_obj_t *parent, const lv_point_precise_t *points,
                     uint32_t count, int width = 3)
{
    lv_obj_t *line = lv_line_create(parent);
    lv_line_set_points(line, points, count);
    lv_obj_set_style_line_width(line, width, 0);
    lv_obj_set_style_line_color(line, lv_color_white(), 0);
}


// Rechteck ohne Füllung (Widerstand, Sicherung)
static void add_rect(lv_obj_t *parent, int x, int y, int w, int h)
{
    lv_obj_t *rect = lv_obj_create(parent);
    lv_obj_remove_style_all(rect);
    lv_obj_set_size(rect, w, h);
    lv_obj_set_pos(rect, x, y);
    lv_obj_set_style_border_width(rect, 3, 0);
    lv_obj_set_style_border_color(rect, lv_color_white(), 0);
}


// Gestrichelte Linie (mechanische Verbindung bei Relais und Taster)
static void add_dashed_line(lv_obj_t *parent, const lv_point_precise_t *points)
{
    lv_obj_t *line = lv_line_create(parent);
    lv_line_set_points(line, points, 2);
    lv_obj_set_style_line_width(line, 2, 0);
    lv_obj_set_style_line_color(line, lv_color_white(), 0);
    lv_obj_set_style_line_dash_width(line, 4, 0);
    lv_obj_set_style_line_dash_gap(line, 3, 0);
}


// Kleine Beschriftung im Schaltzeichen, z. B. "+" oder "-t°"
static void add_small_text(lv_obj_t *parent, const char *text, int x, int y)
{
    lv_obj_t *label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_pos(label, x, y);
}


// Kreis um den Mittelpunkt (cx, 30), optional mit Buchstabe
// (M = Motor, G = Generator, V = Voltmeter, A = Amperemeter)
static void add_circle(lv_obj_t *parent, int radius, const char *letter, int cx = 60)
{
    lv_obj_t *circle = lv_obj_create(parent);
    lv_obj_remove_style_all(circle);
    lv_obj_set_size(circle, 2 * radius, 2 * radius);
    lv_obj_set_pos(circle, cx - radius, 30 - radius);
    lv_obj_set_style_radius(circle, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(circle, 3, 0);
    lv_obj_set_style_border_color(circle, lv_color_white(), 0);

    if (letter != nullptr)
    {
        lv_obj_t *label = lv_label_create(circle);
        lv_label_set_text(label, letter);
        lv_obj_set_style_text_font(label, FONT_GROSS, 0);
        lv_obj_center(label);
    }
}


static const float PI_F = 3.14159265f;

// Berechnet 4 Halbkreise (Spule) ab x_start auf Höhe y.
// Jeder Bogen besteht aus 9 Punkten.
static void berechne_boegen(lv_point_precise_t *punkte, float x_start, float y, float radius)
{
    int i = 0;
    for (int bogen = 0; bogen < 4; bogen++)
    {
        float mitte_x = x_start + radius + 2 * radius * bogen;
        for (int schritt = 0; schritt <= 8; schritt++)
        {
            float winkel = PI_F * schritt / 8;
            punkte[i].x = (lv_value_precise_t)(mitte_x - radius * cosf(winkel));
            punkte[i].y = (lv_value_precise_t)(y - radius * sinf(winkel));
            i++;
        }
    }
}


// Alle berechneten Punkte einmalig beim ersten Gebrauch anlegen
static void berechne_kurven()
{
    static bool fertig = false;
    if (fertig) return;

    berechne_boegen(SPULE_BOEGEN, 24, 30, 9);      // Spule: 72 px breit
    berechne_boegen(FREILAUF_BOEGEN, 36, 14, 6);   // kleine Spule oben

    // Eine volle Sinus-Schwingung von x = 48 bis 72
    for (int i = 0; i < 13; i++)
    {
        SINUS[i].x = (lv_value_precise_t)(48 + 2 * i);
        SINUS[i].y = (lv_value_precise_t)(30 - 7 * sinf(2 * PI_F * i / 12));
    }
    fertig = true;
}


static void draw_symbol(lv_obj_t *canvas, Symbol symbol)
{
    // Altes Schaltzeichen entfernen
    lv_obj_clean(canvas);
    berechne_kurven();

    switch (symbol)
    {
        case Symbol::Widerstand:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            break;

        case Symbol::Potentiometer:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            add_line(canvas, POTI_STIEL, PUNKTE(POTI_STIEL));
            add_line(canvas, POTI_SPITZE, PUNKTE(POTI_SPITZE));
            break;

        case Symbol::Kondensator:
            add_line(canvas, C_WIRE_LEFT, PUNKTE(C_WIRE_LEFT));
            add_line(canvas, C_PLATE_LEFT, PUNKTE(C_PLATE_LEFT));
            add_line(canvas, C_PLATE_RIGHT, PUNKTE(C_PLATE_RIGHT));
            add_line(canvas, C_WIRE_RIGHT, PUNKTE(C_WIRE_RIGHT));
            break;

        case Symbol::Spule:
            add_line(canvas, SPULE_WIRE_L, PUNKTE(SPULE_WIRE_L));
            add_line(canvas, SPULE_BOEGEN, PUNKTE(SPULE_BOEGEN));
            add_line(canvas, SPULE_WIRE_R, PUNKTE(SPULE_WIRE_R));
            break;

        case Symbol::Diode:
        case Symbol::LED:
            add_line(canvas, WIRE_L_44, PUNKTE(WIRE_L_44));
            add_line(canvas, DIODE_DREIECK, PUNKTE(DIODE_DREIECK));
            add_line(canvas, DIODE_STRICH, PUNKTE(DIODE_STRICH));
            add_line(canvas, WIRE_R_68, PUNKTE(WIRE_R_68));
            if (symbol == Symbol::LED)
            {
                add_line(canvas, LED_PFEIL1, PUNKTE(LED_PFEIL1), 2);
                add_line(canvas, LED_SPITZE1, PUNKTE(LED_SPITZE1), 2);
                add_line(canvas, LED_PFEIL2, PUNKTE(LED_PFEIL2), 2);
                add_line(canvas, LED_SPITZE2, PUNKTE(LED_SPITZE2), 2);
            }
            break;

        case Symbol::Transistor:
            add_line(canvas, T_BASIS, PUNKTE(T_BASIS));
            add_line(canvas, T_BALKEN, PUNKTE(T_BALKEN), 5);
            add_line(canvas, T_KOLLEKTOR, PUNKTE(T_KOLLEKTOR));
            add_line(canvas, T_EMITTER, PUNKTE(T_EMITTER));
            add_line(canvas, T_PFEIL, PUNKTE(T_PFEIL));
            break;

        case Symbol::Lampe:
            add_line(canvas, LAMPE_WIRE_L, PUNKTE(LAMPE_WIRE_L));
            add_line(canvas, LAMPE_WIRE_R, PUNKTE(LAMPE_WIRE_R));
            add_circle(canvas, 18, nullptr);
            add_line(canvas, LAMPE_X1, PUNKTE(LAMPE_X1));
            add_line(canvas, LAMPE_X2, PUNKTE(LAMPE_X2));
            break;

        case Symbol::Batterie:
            add_line(canvas, BAT_WIRE_L, PUNKTE(BAT_WIRE_L));
            add_line(canvas, BAT_PLUS, PUNKTE(BAT_PLUS));
            add_line(canvas, BAT_MINUS, PUNKTE(BAT_MINUS), 7);
            add_line(canvas, BAT_WIRE_R, PUNKTE(BAT_WIRE_R));
            break;

        case Symbol::Schalter:
            add_line(canvas, WIRE_L_40, PUNKTE(WIRE_L_40));
            add_line(canvas, SCHALTER_HEBEL, PUNKTE(SCHALTER_HEBEL));
            add_line(canvas, WIRE_R_80, PUNKTE(WIRE_R_80));
            break;

        case Symbol::Sicherung:
            add_line(canvas, WIRE_FULL, PUNKTE(WIRE_FULL));
            add_rect(canvas, 38, 21, 44, 18);
            break;

        case Symbol::NTC:
        case Symbol::PTC:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            add_line(canvas, THERMO_STRICH, PUNKTE(THERMO_STRICH), 2);
            add_small_text(canvas, symbol == Symbol::NTC ? "-t°" : "+t°", 92, 40);
            break;

        case Symbol::LDR:
            add_line(canvas, WIRE_L_30, PUNKTE(WIRE_L_30));
            add_line(canvas, WIRE_R_90, PUNKTE(WIRE_R_90));
            add_rect(canvas, 30, 18, 60, 24);
            add_line(canvas, LDR_PFEIL1, PUNKTE(LDR_PFEIL1), 2);
            add_line(canvas, LDR_SPITZE1, PUNKTE(LDR_SPITZE1), 2);
            add_line(canvas, LDR_PFEIL2, PUNKTE(LDR_PFEIL2), 2);
            add_line(canvas, LDR_SPITZE2, PUNKTE(LDR_SPITZE2), 2);
            break;

        case Symbol::Elko:
            add_line(canvas, ELKO_WIRE_L, PUNKTE(ELKO_WIRE_L));
            add_rect(canvas, 48, 8, 9, 44);
            add_line(canvas, ELKO_MINUS, PUNKTE(ELKO_MINUS), 6);
            add_line(canvas, C_WIRE_RIGHT, PUNKTE(C_WIRE_RIGHT));
            add_small_text(canvas, "+", 34, 0);
            break;

        case Symbol::ZDiode:
            add_line(canvas, WIRE_L_44, PUNKTE(WIRE_L_44));
            add_line(canvas, DIODE_DREIECK, PUNKTE(DIODE_DREIECK));
            add_line(canvas, ZDIODE_STRICH, PUNKTE(ZDIODE_STRICH));
            add_line(canvas, WIRE_R_68, PUNKTE(WIRE_R_68));
            break;

        case Symbol::Freilaufdiode:
            add_line(canvas, FL_WIRE_L, PUNKTE(FL_WIRE_L));
            add_line(canvas, FL_WIRE_R, PUNKTE(FL_WIRE_R));
            add_line(canvas, FL_LINKS, PUNKTE(FL_LINKS));
            add_line(canvas, FL_RECHTS, PUNKTE(FL_RECHTS));
            add_line(canvas, FL_OBEN_L, PUNKTE(FL_OBEN_L));
            add_line(canvas, FREILAUF_BOEGEN, PUNKTE(FREILAUF_BOEGEN));
            add_line(canvas, FL_OBEN_R, PUNKTE(FL_OBEN_R));
            add_line(canvas, FL_UNTEN_L, PUNKTE(FL_UNTEN_L));
            add_line(canvas, FL_DREIECK, PUNKTE(FL_DREIECK));
            add_line(canvas, FL_STRICH, PUNKTE(FL_STRICH));
            add_line(canvas, FL_UNTEN_R, PUNKTE(FL_UNTEN_R));
            add_small_text(canvas, "+", 2, 6);
            break;

        case Symbol::PNP:
            add_line(canvas, T_BASIS, PUNKTE(T_BASIS));
            add_line(canvas, T_BALKEN, PUNKTE(T_BALKEN), 5);
            add_line(canvas, PNP_EMITTER, PUNKTE(PNP_EMITTER));
            add_line(canvas, PNP_PFEIL, PUNKTE(PNP_PFEIL));
            add_line(canvas, PNP_KOLLEKTOR, PUNKTE(PNP_KOLLEKTOR));
            break;

        case Symbol::Wechselspannung:
            add_line(canvas, LAMPE_WIRE_L, PUNKTE(LAMPE_WIRE_L));
            add_line(canvas, LAMPE_WIRE_R, PUNKTE(LAMPE_WIRE_R));
            add_circle(canvas, 18, nullptr);
            add_line(canvas, SINUS, PUNKTE(SINUS), 2);
            break;

        case Symbol::Taster:
            add_line(canvas, WIRE_L_40, PUNKTE(WIRE_L_40));
            add_line(canvas, SCHALTER_HEBEL, PUNKTE(SCHALTER_HEBEL));
            add_line(canvas, WIRE_R_80, PUNKTE(WIRE_R_80));
            add_dashed_line(canvas, TASTER_STOESSEL);
            add_line(canvas, TASTER_KNOPF, PUNKTE(TASTER_KNOPF));
            break;

        case Symbol::Relais:
            add_rect(canvas, 4, 16, 22, 28);
            add_line(canvas, REL_SPULE_O, PUNKTE(REL_SPULE_O));
            add_line(canvas, REL_SPULE_U, PUNKTE(REL_SPULE_U));
            add_dashed_line(canvas, REL_WIRKLINIE);
            add_line(canvas, REL_WIRE_L, PUNKTE(REL_WIRE_L));
            add_line(canvas, REL_HEBEL, PUNKTE(REL_HEBEL));
            add_line(canvas, REL_WIRE_R, PUNKTE(REL_WIRE_R));
            break;

        case Symbol::Transformator:
            add_line(canvas, TRAFO_WIRE_L, PUNKTE(TRAFO_WIRE_L));
            add_line(canvas, TRAFO_WIRE_R, PUNKTE(TRAFO_WIRE_R));
            add_circle(canvas, 14, nullptr, 50);
            add_circle(canvas, 14, nullptr, 70);
            break;

        case Symbol::Lautsprecher:
            add_line(canvas, LS_WIRE_O, PUNKTE(LS_WIRE_O));
            add_line(canvas, LS_WIRE_U, PUNKTE(LS_WIRE_U));
            add_rect(canvas, 42, 18, 10, 24);
            add_line(canvas, LS_TRICHTER, PUNKTE(LS_TRICHTER));
            break;

        case Symbol::Masse:
            add_line(canvas, MASSE_STIEL, PUNKTE(MASSE_STIEL));
            add_line(canvas, MASSE_1, PUNKTE(MASSE_1));
            add_line(canvas, MASSE_2, PUNKTE(MASSE_2));
            add_line(canvas, MASSE_3, PUNKTE(MASSE_3));
            break;

        case Symbol::Motor:
        case Symbol::Generator:
        case Symbol::Voltmeter:
        case Symbol::Amperemeter:
        {
            const char *letter = (symbol == Symbol::Motor)     ? "M"
                               : (symbol == Symbol::Generator) ? "G"
                               : (symbol == Symbol::Voltmeter) ? "V"
                                                               : "A";
            add_line(canvas, WIRE_L_40, PUNKTE(WIRE_L_40));
            add_line(canvas, WIRE_R_80, PUNKTE(WIRE_R_80));
            add_circle(canvas, 20, letter);
            break;
        }
    }
}


// ------------------------------------------------------------
// Zustand der Seite
// ------------------------------------------------------------

static int current = 0;

static lv_obj_t *label_name       = nullptr;
static lv_obj_t *label_details    = nullptr;
static lv_obj_t *label_erklaerung = nullptr;
static lv_obj_t *label_formel     = nullptr;
static lv_obj_t *label_counter    = nullptr;
static lv_obj_t *symbol_canvas    = nullptr;


static void update_card()
{
    const Bauteil &bauteil = BAUTEILE[current];

    lv_label_set_text(label_name, bauteil.name);
    lv_label_set_text_fmt(label_details,
                          "Formelzeichen: %s\nEinheit: %s",
                          bauteil.formelzeichen, bauteil.einheit);
    lv_label_set_text(label_formel, bauteil.formel);
    lv_label_set_text(label_erklaerung, bauteil.erklaerung);
    lv_label_set_text_fmt(label_counter, "%d / %d", current + 1, ANZAHL);

    draw_symbol(symbol_canvas, bauteil.symbol);
}


static void next_clicked(lv_event_t *event)
{
    current = (current + 1) % ANZAHL;
    update_card();
}

static void prev_clicked(lv_event_t *event)
{
    // Vor der ersten Karte zur letzten springen.
    // "+ ANZAHL" verhindert, dass current negativ wird.
    current = (current - 1 + ANZAHL) % ANZAHL;
    update_card();
}


// ------------------------------------------------------------
// Seite aufbauen
// ------------------------------------------------------------

void show_elektrotechnik()
{
    lv_obj_t *screen = create_page("ELEKTROTECHNIK");

    label_name = lv_label_create(screen);
    lv_obj_set_style_text_font(label_name, FONT_GROSS, 0);
    lv_obj_set_style_text_color(label_name, lv_color_hex(COLOR_HIGHLIGHT), 0);
    lv_obj_set_pos(label_name, 15, 46);

    // Leere Fläche ohne Rahmen und Abstände, auf der das
    // Schaltzeichen gezeichnet wird
    symbol_canvas = lv_obj_create(screen);
    lv_obj_remove_style_all(symbol_canvas);
    lv_obj_set_size(symbol_canvas, 120, 60);
    lv_obj_set_pos(symbol_canvas, SCREEN_W - 135, 44);
    lv_obj_remove_flag(symbol_canvas, LV_OBJ_FLAG_SCROLLABLE);

    label_details = lv_label_create(screen);
    lv_obj_set_pos(label_details, 15, 69);

    label_formel = lv_label_create(screen);
    lv_obj_set_style_text_font(label_formel, FONT_GROSS, 0);
    lv_obj_set_pos(label_formel, 15, 104);

    // Die Erklärung darf bis zu 3 Zeilen lang sein
    label_erklaerung = lv_label_create(screen);
    lv_label_set_long_mode(label_erklaerung, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(label_erklaerung, SCREEN_W - 30);
    lv_obj_set_pos(label_erklaerung, 15, 130);

    // Zähler in der Mitte, links "Zurueck", rechts "Weiter"
    label_counter = lv_label_create(screen);
    lv_obj_align(label_counter, LV_ALIGN_BOTTOM_MID, 0, -22);

    create_button(screen, LV_SYMBOL_LEFT " Zurück",
                  10, SCREEN_H - 50, 110, 40, prev_clicked);

    create_button(screen, "Weiter " LV_SYMBOL_RIGHT,
                  SCREEN_W - 120, SCREEN_H - 50, 110, 40, next_clicked);

    update_card();
    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void elektro_fortschritt_zuruecksetzen()
{
    current = 0;
}

int anzahl_bauteile() { return ANZAHL; }
