// ============================================================
// HAUPTMENÜ UND GEMEINSAME HILFSFUNKTIONEN
// ============================================================

#include <Arduino.h>
#include "screens.h"


// ------------------------------------------------------------
// Hilfsfunktionen
// ------------------------------------------------------------

static lv_obj_t *create_screen()
{
    // "nullptr" als Eltern-Objekt bedeutet: Das wird eine
    // eigene Seite, kein Element auf einer anderen Seite.
    lv_obj_t *screen = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(screen, lv_color_hex(COLOR_BACKGROUND), 0);

    // Textfarbe und Schrift werden an alle Labels auf der
    // Seite vererbt, auch an die Texte in Buttons.
    lv_obj_set_style_text_color(screen, lv_color_white(), 0);
    lv_obj_set_style_text_font(screen, FONT_NORMAL, 0);

    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    return screen;
}


void show_screen(lv_obj_t *screen)
{
    lv_obj_t *old_screen = lv_screen_active();

    lv_screen_load(screen);

    // Die alte Seite löschen, damit der Speicher nicht vollläuft.
    // "async" heißt: erst nach dem aktuellen Durchlauf. Wir sind
    // gerade noch im Klick-Callback eines Buttons auf der alten
    // Seite, sofortiges Löschen wäre hier riskant.
    if (old_screen != nullptr)
    {
        lv_obj_delete_async(old_screen);
    }
}


lv_obj_t *create_button(
    lv_obj_t *parent,
    const char *text,
    int x, int y,
    int w, int h,
    lv_event_cb_t on_click
)
{
    lv_obj_t *button = lv_button_create(parent);
    lv_obj_set_size(button, w, h);
    lv_obj_set_pos(button, x, y);

    lv_obj_t *label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_font(label, FONT_GROSS, 0);
    lv_obj_center(label);

    lv_obj_add_event_cb(button, on_click, LV_EVENT_CLICKED, nullptr);

    return button;
}


static void back_clicked(lv_event_t *event)
{
    show_menu();
}


lv_obj_t *create_page(const char *title)
{
    lv_obj_t *screen = create_screen();

    create_button(screen, LV_SYMBOL_LEFT, 15, 15, 90, 60, back_clicked);

    lv_obj_t *label = lv_label_create(screen);
    lv_label_set_text(label, title);
    lv_obj_set_style_text_font(label, FONT_GROSS, 0);
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 28);

    return screen;
}


// ------------------------------------------------------------
// Hauptmenü
// ------------------------------------------------------------

static void spanisch_clicked(lv_event_t *event)
{
    show_spanisch();
}

static void elektrotechnik_clicked(lv_event_t *event)
{
    show_elektrotechnik();
}

static void einstellungen_clicked(lv_event_t *event)
{
    Serial.println("Einstellungen: kommt noch");
}


// Aufteilung (800 x 480):
//
//   +------------------------------------------------+
//   |                MEIN LERNGERAET                 |
//   |                                                |
//   |   +------------------+  +------------------+   |
//   |   |                  |  |                  |   |
//   |   |     SPANISCH     |  |  ELEKTROTECHNIK  |   |
//   |   |                  |  |                  |   |
//   |   +------------------+  +------------------+   |
//   |                                                |
//   |           +------------------------+           |
//   |           |     EINSTELLUNGEN      |           |
//   |           +------------------------+           |
//   +------------------------------------------------+
//
// Die Umlaute fehlen absichtlich: Die eingebauten LVGL-Schriften
// enthalten kein ä, ö, ü.
void show_menu()
{
    lv_obj_t *screen = create_screen();

    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "MEIN LERNGERAET");
    lv_obj_set_style_text_font(title, FONT_RIESIG, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 30);

    constexpr int MARGIN = 40;
    constexpr int GAP    = 40;
    constexpr int BTN_W  = (SCREEN_W - 2 * MARGIN - GAP) / 2;  // 340
    constexpr int BTN_H  = 150;

    create_button(screen, "SPANISCH",
                  MARGIN, 115, BTN_W, BTN_H, spanisch_clicked);

    create_button(screen, "ELEKTROTECHNIK",
                  MARGIN + BTN_W + GAP, 115, BTN_W, BTN_H, elektrotechnik_clicked);

    create_button(screen, "EINSTELLUNGEN",
                  (SCREEN_W - 400) / 2, 315, 400, 100, einstellungen_clicked);

    show_screen(screen);
}
