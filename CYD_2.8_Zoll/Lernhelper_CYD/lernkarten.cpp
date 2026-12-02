// ============================================================
// LERNKARTEN
//
// Oben der Titel der Karte, darunter ein Bereich, der alles enthält,
// was zur Karte gehört: Bild, Code, Text und Lösung. Ist das
// zusammen zu hoch, kann man den Bereich mit dem Finger nach
// oben schieben (scrollen).
//
// Genutzt von: allen Lernkarten-Stapeln der Bereiche (bereich.cpp)
// ============================================================

#include "screens.h"
#include "zeichnen.h"


static Lernstapel *stapel = nullptr;

static lv_obj_t *label_titel   = nullptr;
static lv_obj_t *bereich       = nullptr;   // scrollbarer Inhalt
static lv_obj_t *label_hint    = nullptr;
static lv_obj_t *label_loesung = nullptr;
static lv_obj_t *label_counter = nullptr;


// Text, der über die ganze Breite geht und umbricht
static lv_obj_t *add_text(const char *text)
{
    lv_obj_t *label = lv_label_create(bereich);
    lv_label_set_text(label, text);
    lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(label, lv_pct(100));
    return label;
}


// Programmcode in einem dunklen Kasten mit gleich breiter Schrift
static void add_code(const char *code)
{
    lv_obj_t *kasten = lv_obj_create(bereich);
    lv_obj_remove_style_all(kasten);
    lv_obj_set_width(kasten, lv_pct(100));
    lv_obj_set_height(kasten, LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(kasten, lv_color_hex(COLOR_CODE), 0);
    lv_obj_set_style_bg_opa(kasten, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(kasten, px(4), 0);
    lv_obj_set_style_pad_all(kasten, px(5), 0);
    lv_obj_remove_flag(kasten, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t *label = lv_label_create(kasten);
    lv_label_set_text(label, code);
    lv_obj_set_style_text_font(label, FONT_CODE, 0);
    lv_obj_set_style_text_color(label, lv_color_hex(0x9CDCFE), 0);
}


static void update_card()
{
    Lernkarte karte;
    const Thema *thema = nullptr;
    if (stapel->themen != nullptr)
    {
        thema = &stapel->themen[stapel->current];
        karte = Lernkarte{ thema->titel, thema->code, thema->text, thema->loesung };
    }
    else
    {
        karte = stapel->karte(stapel->current);
    }

    lv_label_set_text(label_titel, karte.titel);

    // Alten Inhalt entfernen und wieder ganz nach oben scrollen
    lv_obj_clean(bereich);
    lv_obj_scroll_to_y(bereich, 0, LV_ANIM_OFF);
    label_hint    = nullptr;
    label_loesung = nullptr;

    if (thema != nullptr && thema->bild != nullptr)
    {
        // Bild mittig (beim Waveshare ist die Fläche breiter)
        lv_obj_t *flaeche = zeichenflaeche_erstellen(bereich, BREITE - 34, BILD_H);
        zeichnung_verschieben((BREITE - 34 - BILD_W) / 2, 0);
        thema->bild(flaeche);
    }
    else if (stapel->zeichner != nullptr)
    {
        lv_obj_t *flaeche = zeichenflaeche_erstellen(bereich, BREITE - 34, stapel->bild_hoehe);
        stapel->zeichner(flaeche, stapel->current);
    }

    if (karte.code != nullptr)
    {
        add_code(karte.code);
    }

    if (karte.text != nullptr)
    {
        add_text(karte.text);
    }

    if (karte.loesung != nullptr)
    {
        label_hint = add_text(stapel->aufdecken_text);
        lv_obj_set_style_text_color(label_hint, lv_color_hex(COLOR_HINT), 0);
        lv_obj_set_style_text_align(label_hint, LV_TEXT_ALIGN_CENTER, 0);

        label_loesung = add_text(karte.loesung);
        lv_obj_set_style_text_color(label_loesung, lv_color_hex(COLOR_HIGHLIGHT), 0);
        lv_obj_add_flag(label_loesung, LV_OBJ_FLAG_HIDDEN);
    }

    lv_label_set_text_fmt(label_counter, "%d / %d", stapel->current + 1, stapel->anzahl);
}


// Antippen des Bereichs deckt die Lösung auf, nochmal Antippen
// deckt sie wieder zu. Nach dem Schieben mit dem Finger meldet
// LVGL keinen Klick, Scrollen deckt also nicht aus Versehen auf.
static void bereich_clicked(lv_event_t *event)
{
    if (label_loesung == nullptr)
    {
        return;
    }

    if (lv_obj_has_flag(label_loesung, LV_OBJ_FLAG_HIDDEN))
    {
        lv_obj_remove_flag(label_loesung, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(label_hint, LV_OBJ_FLAG_HIDDEN);

        // Damit man die Lösung auch sieht, wenn sie unten ist
        lv_obj_update_layout(bereich);
        lv_obj_scroll_to_view(label_loesung, LV_ANIM_ON);
    }
    else
    {
        lv_obj_add_flag(label_loesung, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(label_hint, LV_OBJ_FLAG_HIDDEN);
    }
}


static void next_clicked(lv_event_t *event)
{
    stapel->current = (stapel->current + 1) % stapel->anzahl;
    update_card();
}

static void prev_clicked(lv_event_t *event)
{
    stapel->current = (stapel->current - 1 + stapel->anzahl) % stapel->anzahl;
    update_card();
}


void show_lernkarten(Lernstapel &s, lv_event_cb_t on_back)
{
    stapel = &s;

    // Oben steht der Titel der Karte, nicht der des Bereichs.
    // So bleibt mehr Platz für den Inhalt.
    lv_obj_t *screen = create_page("", on_back);
    // Der Titel steht links neben dem Zurück-Button und darf bis
    // zum rechten Rand gehen, damit auch längere Titel passen.
    label_titel = page_title(screen);
    lv_obj_set_style_text_color(label_titel, lv_color_hex(COLOR_HIGHLIGHT), 0);
    lv_obj_set_style_text_align(label_titel, LV_TEXT_ALIGN_LEFT, 0);
    setze_breite(label_titel, BREITE - 62);
    setze_ausrichtung(label_titel, LV_ALIGN_TOP_LEFT, 56, 10);

    // Scrollbarer Bereich: Kinder werden automatisch untereinander
    // angeordnet (Flex-Layout, Spalte)
    bereich = lv_obj_create(screen);
    lv_obj_remove_style_all(bereich);
    setze_pos(bereich, 10, 44);
    setze_groesse(bereich, BREITE - 20, HOEHE - 46 - 4 - 44);
    lv_obj_set_flex_flow(bereich, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_hor(bereich, px(5), 0);
    lv_obj_set_style_pad_ver(bereich, px(2), 0);
    lv_obj_set_style_pad_row(bereich, px(6), 0);
    lv_obj_set_scroll_dir(bereich, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(bereich, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_style_bg_color(bereich, lv_color_hex(COLOR_HINT), LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(bereich, LV_OPA_COVER, LV_PART_SCROLLBAR);
    lv_obj_set_style_width(bereich, px(3), LV_PART_SCROLLBAR);
    lv_obj_add_flag(bereich, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(bereich, bereich_clicked, LV_EVENT_CLICKED, nullptr);

    label_counter = create_nav_bar(screen, prev_clicked, next_clicked);

    update_card();
    show_screen(screen);
}
