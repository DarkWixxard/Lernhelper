// ============================================================
// SPANISCH: VOKABEL-KARTEIKARTEN
//
// Die Karte zeigt ein spanisches Wort. Antippen deckt die
// deutsche Übersetzung auf, "Weiter" zeigt die nächste Karte.
//
//   +------------------------------------------------+
//   | [<]               SPANISCH                     |
//   |                                                |
//   |   +----------------------------------------+   |
//   |   |                                        |   |
//   |   |               el perro                 |   |
//   |   |                                        |   |
//   |   |          Tippen zum Aufdecken          |   |
//   |   +----------------------------------------+   |
//   |                                                |
//   |  3 / 6                          [ Weiter > ]   |
//   +------------------------------------------------+
// ============================================================

#include "screens.h"


// ------------------------------------------------------------
// Vokabeln
// ------------------------------------------------------------

struct Vokabel
{
    const char *spanisch;
    const char *deutsch;
};

// Vorerst nur Wörter ohne Akzente und ohne ñ, weil die
// eingebaute Schrift diese Zeichen nicht enthält.
static const Vokabel VOKABELN[] =
{
    { "hola",     "hallo"     },
    { "gracias",  "danke"     },
    { "el perro", "der Hund"  },
    { "el gato",  "die Katze" },
    { "la casa",  "das Haus"  },
    { "el libro", "das Buch"  },
};

static constexpr int ANZAHL = sizeof(VOKABELN) / sizeof(VOKABELN[0]);


// ------------------------------------------------------------
// Zustand der Seite
// ------------------------------------------------------------

// "static" außerhalb einer Funktion heißt: nur in dieser Datei
// sichtbar. Die aktuelle Karte bleibt auch erhalten, wenn man
// zwischendurch ins Menü wechselt.
static int current = 0;

// Labels, die beim Umblättern geändert werden
static lv_obj_t *label_spanisch = nullptr;
static lv_obj_t *label_deutsch  = nullptr;
static lv_obj_t *label_hint     = nullptr;
static lv_obj_t *label_counter  = nullptr;


static void update_card()
{
    const Vokabel &vokabel = VOKABELN[current];

    lv_label_set_text(label_spanisch, vokabel.spanisch);
    lv_label_set_text(label_deutsch, vokabel.deutsch);

    // Übersetzung verstecken, Hinweis zeigen
    lv_obj_add_flag(label_deutsch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(label_hint, LV_OBJ_FLAG_HIDDEN);

    lv_label_set_text_fmt(label_counter, "%d / %d", current + 1, ANZAHL);
}


static void card_clicked(lv_event_t *event)
{
    // Übersetzung zeigen, Hinweis verstecken
    lv_obj_remove_flag(label_deutsch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(label_hint, LV_OBJ_FLAG_HIDDEN);
}


static void next_clicked(lv_event_t *event)
{
    // Nach der letzten Karte wieder von vorne anfangen
    current = (current + 1) % ANZAHL;
    update_card();
}


// ------------------------------------------------------------
// Seite aufbauen
// ------------------------------------------------------------

void show_spanisch()
{
    lv_obj_t *screen = create_page("SPANISCH");

    // Die Karte ist ein großer Button, damit man sie antippen kann.
    lv_obj_t *card = lv_button_create(screen);
    lv_obj_set_size(card, 680, 260);
    lv_obj_align(card, LV_ALIGN_TOP_MID, 0, 100);
    lv_obj_set_style_bg_color(card, lv_color_hex(COLOR_CARD), 0);
    lv_obj_add_event_cb(card, card_clicked, LV_EVENT_CLICKED, nullptr);

    label_spanisch = lv_label_create(card);
    lv_obj_set_style_text_font(label_spanisch, FONT_RIESIG, 0);
    lv_obj_align(label_spanisch, LV_ALIGN_CENTER, 0, -40);

    // Übersetzung und Hinweis liegen an derselben Stelle,
    // es ist immer nur eins von beiden sichtbar.
    label_deutsch = lv_label_create(card);
    lv_obj_set_style_text_font(label_deutsch, FONT_GROSS, 0);
    lv_obj_set_style_text_color(label_deutsch, lv_color_hex(COLOR_HIGHLIGHT), 0);
    lv_obj_align(label_deutsch, LV_ALIGN_CENTER, 0, 50);

    label_hint = lv_label_create(card);
    lv_label_set_text(label_hint, "Tippen zum Aufdecken");
    lv_obj_set_style_text_color(label_hint, lv_color_hex(COLOR_HINT), 0);
    lv_obj_align(label_hint, LV_ALIGN_CENTER, 0, 50);

    label_counter = lv_label_create(screen);
    lv_obj_set_style_text_font(label_counter, FONT_GROSS, 0);
    lv_obj_align(label_counter, LV_ALIGN_BOTTOM_LEFT, 40, -40);

    create_button(screen, "Weiter " LV_SYMBOL_RIGHT,
                  SCREEN_W - 260, SCREEN_H - 95, 220, 70, next_clicked);

    update_card();
    show_screen(screen);
}
