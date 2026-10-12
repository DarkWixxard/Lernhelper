// ============================================================
// ELEKTROTECHNIK: BAUTEILE
//
// Jede Karte zeigt ein Bauteil mit Schaltzeichen,
// Formelzeichen, Einheit und einer kurzen Erklärung.
//
//   +------------------------------------------------+
//   | [<]            ELEKTROTECHNIK                  |
//   |                                                |
//   |  Widerstand                  ────[▭▭▭]────     |
//   |  Formelzeichen: R                              |
//   |  Einheit: Ohm                                  |
//   |                                                |
//   |  Begrenzt den Strom im Stromkreis.             |
//   |  U = R * I                                     |
//   |                                                |
//   |  1 / 2                          [ Weiter > ]   |
//   +------------------------------------------------+
// ============================================================

#include "screens.h"


// ------------------------------------------------------------
// Bauteile
// ------------------------------------------------------------

// Welches Schaltzeichen gezeichnet werden soll
enum class Symbol
{
    Widerstand,
    Kondensator
};

struct Bauteil
{
    const char *name;
    Symbol      symbol;
    const char *formelzeichen;
    const char *einheit;
    const char *erklaerung;
    const char *formel;
};

// Ohne Umlaute und ohne Sonderzeichen wie Omega, weil die
// eingebaute Schrift diese Zeichen nicht enthält.
static const Bauteil BAUTEILE[] =
{
    {
        "Widerstand",
        Symbol::Widerstand,
        "R",
        "Ohm",
        "Begrenzt den Strom im Stromkreis.",
        "U = R * I"
    },
    {
        "Kondensator",
        Symbol::Kondensator,
        "C",
        "Farad (F)",
        "Speichert elektrische Ladung.",
        "Q = C * U"
    },
};

static constexpr int ANZAHL = sizeof(BAUTEILE) / sizeof(BAUTEILE[0]);


// ------------------------------------------------------------
// Schaltzeichen zeichnen
// ------------------------------------------------------------
//
// Die Zeichenfläche ist 240 x 120 Pixel groß, die Leitung
// verläuft in der Mitte (y = 60).
//
// LVGL merkt sich nur einen Zeiger auf die Punkte, deshalb
// müssen sie "static" sein und dauerhaft im Speicher bleiben.

static const lv_point_precise_t R_WIRE_LEFT[]   = { {   0, 60 }, {  60, 60 } };
static const lv_point_precise_t R_WIRE_RIGHT[]  = { { 180, 60 }, { 240, 60 } };

static const lv_point_precise_t C_WIRE_LEFT[]   = { {   0, 60 }, { 104, 60 } };
static const lv_point_precise_t C_PLATE_LEFT[]  = { { 104, 16 }, { 104, 104 } };
static const lv_point_precise_t C_PLATE_RIGHT[] = { { 136, 16 }, { 136, 104 } };
static const lv_point_precise_t C_WIRE_RIGHT[]  = { { 136, 60 }, { 240, 60 } };

constexpr int LINE_WIDTH = 5;


static void add_line(lv_obj_t *parent, const lv_point_precise_t *points)
{
    lv_obj_t *line = lv_line_create(parent);
    lv_line_set_points(line, points, 2);
    lv_obj_set_style_line_width(line, LINE_WIDTH, 0);
    lv_obj_set_style_line_color(line, lv_color_white(), 0);
}


static void draw_symbol(lv_obj_t *canvas, Symbol symbol)
{
    // Altes Schaltzeichen entfernen
    lv_obj_clean(canvas);

    switch (symbol)
    {
        case Symbol::Widerstand:
        {
            // Nach DIN EN 60617: ein Rechteck mit zwei Anschlüssen
            add_line(canvas, R_WIRE_LEFT);
            add_line(canvas, R_WIRE_RIGHT);

            lv_obj_t *body = lv_obj_create(canvas);
            lv_obj_remove_style_all(body);
            lv_obj_set_size(body, 120, 48);
            lv_obj_set_pos(body, 60, 36);
            lv_obj_set_style_border_width(body, LINE_WIDTH, 0);
            lv_obj_set_style_border_color(body, lv_color_white(), 0);
            break;
        }

        case Symbol::Kondensator:
        {
            // Zwei parallele Platten mit Anschlüssen
            add_line(canvas, C_WIRE_LEFT);
            add_line(canvas, C_PLATE_LEFT);
            add_line(canvas, C_PLATE_RIGHT);
            add_line(canvas, C_WIRE_RIGHT);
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
    lv_label_set_text(label_erklaerung, bauteil.erklaerung);
    lv_label_set_text(label_formel, bauteil.formel);
    lv_label_set_text_fmt(label_counter, "%d / %d", current + 1, ANZAHL);

    draw_symbol(symbol_canvas, bauteil.symbol);
}


static void next_clicked(lv_event_t *event)
{
    current = (current + 1) % ANZAHL;
    update_card();
}


// ------------------------------------------------------------
// Seite aufbauen
// ------------------------------------------------------------

void show_elektrotechnik()
{
    lv_obj_t *screen = create_page("ELEKTROTECHNIK");

    label_name = lv_label_create(screen);
    lv_obj_set_style_text_font(label_name, FONT_RIESIG, 0);
    lv_obj_set_style_text_color(label_name, lv_color_hex(COLOR_HIGHLIGHT), 0);
    lv_obj_set_pos(label_name, 40, 105);

    // Leere Fläche ohne Rahmen und Abstände, auf der das
    // Schaltzeichen gezeichnet wird
    symbol_canvas = lv_obj_create(screen);
    lv_obj_remove_style_all(symbol_canvas);
    lv_obj_set_size(symbol_canvas, 240, 120);
    lv_obj_set_pos(symbol_canvas, SCREEN_W - 290, 100);
    lv_obj_remove_flag(symbol_canvas, LV_OBJ_FLAG_SCROLLABLE);

    label_details = lv_label_create(screen);
    lv_obj_set_style_text_font(label_details, FONT_GROSS, 0);
    lv_obj_set_pos(label_details, 40, 165);

    label_erklaerung = lv_label_create(screen);
    lv_obj_set_style_text_font(label_erklaerung, FONT_GROSS, 0);
    lv_label_set_long_mode(label_erklaerung, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(label_erklaerung, SCREEN_W - 80);
    lv_obj_set_pos(label_erklaerung, 40, 250);

    label_formel = lv_label_create(screen);
    lv_obj_set_style_text_font(label_formel, FONT_RIESIG, 0);
    lv_obj_set_pos(label_formel, 40, 300);

    label_counter = lv_label_create(screen);
    lv_obj_set_style_text_font(label_counter, FONT_GROSS, 0);
    lv_obj_align(label_counter, LV_ALIGN_BOTTOM_LEFT, 40, -40);

    create_button(screen, "Weiter " LV_SYMBOL_RIGHT,
                  SCREEN_W - 260, SCREEN_H - 95, 220, 70, next_clicked);

    update_card();
    show_screen(screen);
}
