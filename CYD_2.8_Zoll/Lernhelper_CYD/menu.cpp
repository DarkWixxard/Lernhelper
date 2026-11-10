// ============================================================
// HAUPTMENÜ UND GEMEINSAME HILFSFUNKTIONEN
// ============================================================

#include "screens.h"


// ------------------------------------------------------------
// Koordinaten in Punkten (siehe screens.h)
// ------------------------------------------------------------

void setze_pos(lv_obj_t *obj, int x, int y)
{
    lv_obj_set_pos(obj, px(x), px(y));
}

void setze_groesse(lv_obj_t *obj, int w, int h)
{
    lv_obj_set_size(obj, px(w), px(h));
}

void setze_breite(lv_obj_t *obj, int w)
{
    lv_obj_set_width(obj, px(w));
}

void setze_ausrichtung(lv_obj_t *obj, lv_align_t align, int x, int y)
{
    lv_obj_align(obj, align, px(x), px(y));
}


// ------------------------------------------------------------
// Seiten und Buttons
// ------------------------------------------------------------

static lv_obj_t *create_screen()
{
    // "nullptr" als Eltern-Objekt bedeutet: Das wird eine
    // eigene Seite, kein Element auf einer anderen Seite.
    lv_obj_t *screen = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(screen, lv_color_hex(COLOR_BACKGROUND), 0);

    // Textfarbe und Schrift werden an alle Labels auf der Seite
    // vererbt, auch an die Texte in Buttons.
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
    setze_groesse(button, w, h);
    setze_pos(button, x, y);
    lv_obj_set_style_radius(button, px(6), 0);

    // Farbe für alle Buttons, einstellbar unter Einstellungen > Gerät.
    // Beim Drücken dunkelt LVGL sie automatisch ab.
    lv_obj_set_style_bg_color(button, lv_color_hex(button_farbe()), 0);

    lv_obj_t *label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(label);

    lv_obj_add_event_cb(button, on_click, LV_EVENT_CLICKED, nullptr);

    return button;
}


static void back_clicked(lv_event_t *event)
{
    show_menu();
}


lv_obj_t *create_page(const char *title, lv_event_cb_t on_back)
{
    lv_obj_t *screen = create_screen();

    create_button(screen, LV_SYMBOL_LEFT, 5, 5, 44, 32,
                  on_back != nullptr ? on_back : back_clicked);

    // Titel mittig. Zu lange Titel enden mit "...", damit sie
    // nicht unter den Zurück-Button laufen.
    lv_obj_t *label = lv_label_create(screen);
    lv_label_set_text(label, title);
    lv_obj_set_style_text_font(label, FONT_GROSS, 0);
    lv_label_set_long_mode(label, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    setze_breite(label, BREITE - 110);
    setze_ausrichtung(label, LV_ALIGN_TOP_MID, 0, 10);

    // Damit Seiten den Titel später ändern können (page_title)
    lv_obj_set_user_data(screen, label);

    return screen;
}


lv_obj_t *page_title(lv_obj_t *screen)
{
    return (lv_obj_t *)lv_obj_get_user_data(screen);
}


void create_menu_buttons(lv_obj_t *screen, const MenuEintrag *eintraege, int anzahl)
{
    // Platz zwischen Titelzeile (bis y = 45) und unterem Rand
    constexpr int OBEN   = 50;
    constexpr int UNTEN  = HOEHE - 12;
    constexpr int ABSTAND = 10;

    int h = (UNTEN - OBEN - (anzahl - 1) * ABSTAND) / anzahl;
    if (h > 60) h = 60;

    // Zu viele Einträge: Buttons in normaler Höhe in eine Liste,
    // die man mit dem Finger nach oben schieben kann
    if (h < 36)
    {
        lv_obj_t *liste = lv_obj_create(screen);
        lv_obj_remove_style_all(liste);
        setze_pos(liste, 0, 44);
        setze_groesse(liste, BREITE, HOEHE - 44);
        lv_obj_set_flex_flow(liste, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_flex_align(liste, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_row(liste, px(8), 0);
        lv_obj_set_style_pad_ver(liste, px(6), 0);
        lv_obj_set_scroll_dir(liste, LV_DIR_VER);
        lv_obj_set_style_bg_color(liste, lv_color_hex(COLOR_HINT), LV_PART_SCROLLBAR);
        lv_obj_set_style_bg_opa(liste, LV_OPA_COVER, LV_PART_SCROLLBAR);
        lv_obj_set_style_width(liste, px(3), LV_PART_SCROLLBAR);

        for (int i = 0; i < anzahl; i++)
        {
            // 36 hoch: Der nächste Button schaut unten etwas heraus,
            // so sieht man, dass es weitergeht
            lv_obj_t *button = create_button(liste, eintraege[i].text, 0, 0, BREITE - 60, 36,
                                             eintraege[i].on_click);
            lv_obj_set_user_data(button, (void *)(intptr_t)i);
        }
        return;
    }

    // Die Buttons zusammen mittig in den freien Platz setzen
    int gesamt = anzahl * h + (anzahl - 1) * ABSTAND;
    int y = OBEN + (UNTEN - OBEN - gesamt) / 2;

    for (int i = 0; i < anzahl; i++)
    {
        lv_obj_t *button = create_button(screen, eintraege[i].text, 30, y, BREITE - 60, h,
                                         eintraege[i].on_click);
        lv_obj_set_user_data(button, (void *)(intptr_t)i);
        y += h + ABSTAND;
    }
}


int menu_nummer(lv_event_t *event)
{
    lv_obj_t *button = (lv_obj_t *)lv_event_get_current_target(event);
    return (int)(intptr_t)lv_obj_get_user_data(button);
}


lv_obj_t *create_nav_bar(lv_obj_t *screen, lv_event_cb_t on_prev, lv_event_cb_t on_next)
{
    create_button(screen, LV_SYMBOL_LEFT " Zurück",
                  10, HOEHE - 46, 110, 38, on_prev);

    create_button(screen, "Weiter " LV_SYMBOL_RIGHT,
                  BREITE - 120, HOEHE - 46, 110, 38, on_next);

    lv_obj_t *counter = lv_label_create(screen);
    setze_ausrichtung(counter, LV_ALIGN_BOTTOM_MID, 0, -19);
    return counter;
}


// ------------------------------------------------------------
// Hauptmenü
// ------------------------------------------------------------

// Die Bereiche im Hauptmenü, in dieser Reihenfolge
static const MenuEintrag BEREICHE[] =
{
    { "SPANISCH",              [](lv_event_t *) { show_spanisch(); } },
    { "ENGLISCH",              [](lv_event_t *) { show_englisch(); } },
    { "ELEKTRO-\nTECHNIK",     [](lv_event_t *) { show_elektrotechnik(); } },
    { "INFORMATIK",            [](lv_event_t *) { show_informatik(); } },
    { "PYTHON",                [](lv_event_t *) { show_python(); } },
    { "BASH",                  [](lv_event_t *) { show_bash(); } },
    { "MIKRO-\nCONTROLLER",    [](lv_event_t *) { show_mikrocontroller(); } },
    { "JAVA",                  [](lv_event_t *) { show_java(); } },
    { "EINSTELLUNGEN",         [](lv_event_t *) { show_einstellungen(); } },
};


// Aufteilung (CYD 320 x 240, Waveshare 400 x 240 Punkte):
//
//   +--------------------------------+
//   |        MEIN LERNGERÄT          |
//   |  +-----------+ +-----------+   |
//   |  | SPANISCH  | | ENGLISCH  |   |
//   |  +-----------+ +-----------+   |
//   |  +-----------+ +-----------+   |
//   |  | ELEKTRO-  | |INFORMATIK |   |
//   |  | TECHNIK   | |           |   |
//   |  +-----------+ +-----------+   |
//   |  +-----------+ +-----------+   |
//   |  |  PYTHON   | |   BASH    |   |
//   |  +-----------+ +-----------+   |
//   |  +-----------+ +-----------+   |
//   |  |  MIKRO-   | |   JAVA    |   |
//   |  +-----------+ +-----------+   |
//   |  +-----------+                 |  <- nach oben schieben
//   |  |EINSTELLUNG|                 |
//   +--------------------------------+
//
// Es sind mehr Knöpfe, als auf eine Seite passen. Deshalb liegen
// sie in einem Raster, das man mit dem Finger nach oben schieben
// kann (wie in der SD-Karten-Version).
void show_menu()
{
    lv_obj_t *screen = create_screen();

    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "MEIN LERNGERÄT");
    lv_obj_set_style_text_font(title, FONT_GROSS, 0);
    setze_ausrichtung(title, LV_ALIGN_TOP_MID, 0, 12);

    constexpr int MARGIN = 10;
    constexpr int GAP    = 6;
    constexpr int BTN_W  = (BREITE - 2 * MARGIN - GAP) / 2;
    constexpr int BTN_H  = 44;

    lv_obj_t *raster = lv_obj_create(screen);
    lv_obj_remove_style_all(raster);
    setze_pos(raster, 0, 42);
    setze_groesse(raster, BREITE, HOEHE - 42);
    lv_obj_set_flex_flow(raster, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_hor(raster, px(MARGIN), 0);
    lv_obj_set_style_pad_bottom(raster, px(6), 0);
    lv_obj_set_style_pad_row(raster, px(GAP), 0);
    lv_obj_set_style_pad_column(raster, px(GAP), 0);
    lv_obj_set_scroll_dir(raster, LV_DIR_VER);
    lv_obj_set_style_bg_color(raster, lv_color_hex(COLOR_HINT), LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(raster, LV_OPA_COVER, LV_PART_SCROLLBAR);
    lv_obj_set_style_width(raster, px(3), LV_PART_SCROLLBAR);

    for (const MenuEintrag &e : BEREICHE)
    {
        create_button(raster, e.text, 0, 0, BTN_W, BTN_H, e.on_click);
    }

    // Akkustand oben rechts (nur wenn AKKU_PIN in board.h gesetzt ist)
    create_akku_anzeige(screen);

    show_screen(screen);
}
