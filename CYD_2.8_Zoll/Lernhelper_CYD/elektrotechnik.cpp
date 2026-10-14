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
//   | [< Zurück]   1 / 14 [Weiter >] |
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
    Kondensator,
    Spule,
    Diode,
    LED,
    Transistor,
    Lampe,
    Batterie,
    Schalter,
    Sicherung,
    Motor,
    Voltmeter,
    Amperemeter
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
        "Kondensator", Symbol::Kondensator,
        "C", "Farad (F)",
        "Q = C * U",
        "Speichert Ladung zwischen zwei Platten. Gleichstrom "
        "sperrt er, Wechselstrom lässt er durch."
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
        "LED", Symbol::LED,
        "D", "-",
        "Rv = (U - UF) / I",
        "Leuchtdiode: leuchtet, wenn Strom in Durchlassrichtung "
        "fließt. Braucht immer einen Vorwiderstand Rv."
    },
    {
        "Transistor", Symbol::Transistor,
        "T", "-",
        "IC = B * IB",
        "Verstärker und Schalter. Ein kleiner Basisstrom IB "
        "steuert einen großen Kollektorstrom IC (hier NPN)."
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
        "Schalter", Symbol::Schalter,
        "S", "-",
        "offen: I = 0",
        "Öffnet oder schließt den Stromkreis. Er wird immer "
        "im Ruhezustand gezeichnet, hier also offen."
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


// Kreis um den Mittelpunkt (60, 30), optional mit Buchstabe
// (M = Motor, V = Voltmeter, A = Amperemeter)
static void add_circle(lv_obj_t *parent, int radius, const char *letter)
{
    lv_obj_t *circle = lv_obj_create(parent);
    lv_obj_remove_style_all(circle);
    lv_obj_set_size(circle, 2 * radius, 2 * radius);
    lv_obj_set_pos(circle, 60 - radius, 30 - radius);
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


// Berechnet die vier Halbkreise der Spule (einmalig)
static void berechne_spule()
{
    static bool fertig = false;
    if (fertig) return;

    const float PI_F = 3.14159265f;
    int i = 0;
    for (int bogen = 0; bogen < 4; bogen++)
    {
        float mitte_x = 24 + 9 + 18 * bogen;
        for (int schritt = 0; schritt <= 8; schritt++)
        {
            float winkel = PI_F * schritt / 8;
            SPULE_BOEGEN[i].x = (lv_value_precise_t)(mitte_x - 9 * cosf(winkel));
            SPULE_BOEGEN[i].y = (lv_value_precise_t)(30 - 9 * sinf(winkel));
            i++;
        }
    }
    fertig = true;
}


static void draw_symbol(lv_obj_t *canvas, Symbol symbol)
{
    // Altes Schaltzeichen entfernen
    lv_obj_clean(canvas);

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
            berechne_spule();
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

        case Symbol::Motor:
        case Symbol::Voltmeter:
        case Symbol::Amperemeter:
        {
            const char *letter = (symbol == Symbol::Motor)     ? "M"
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
