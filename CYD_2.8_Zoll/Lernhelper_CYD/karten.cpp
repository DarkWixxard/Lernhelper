// ============================================================
// KARTEIKARTEN
//
// Für Vokabeln, Sätze und Python-Befehle.
//
//   +--------------------------------+
//   | <          VOKABELN            |
//   |  +--------------------------+  |
//   |  |         el perro         |  |
//   |  |   Tippen zum Aufdecken   |  |
//   |  +--------------------------+  |
//   | [< Zurück]  1 / 600 [Weiter >] |
//   +--------------------------------+
// ============================================================

#include <stdlib.h>
#include "screens.h"


// Erstellt die Reihenfolge neu, wenn sie noch fehlt oder wenn
// "Zufällige Reihenfolge" inzwischen umgestellt wurde.
//
// "reihenfolge" enthält die Nummern der Karten. Normal ist das
// 0, 1, 2, ... - bei "Zufällige Reihenfolge" wird sie gemischt.
// Die Karten selbst bleiben unverändert.
static void stapel_vorbereiten(Stapel &s)
{
    if (s.bereit && s.gemischt == einstellungen.zufall)
    {
        return;
    }

    for (int i = 0; i < s.anzahl; i++)
    {
        s.reihenfolge[i] = i;
    }

    if (einstellungen.zufall)
    {
        // Mischen nach Fisher-Yates: von hinten nach vorne jede
        // Karte mit einer zufälligen davor tauschen
        for (int i = s.anzahl - 1; i > 0; i--)
        {
            int j = rand() % (i + 1);
            uint16_t tmp = s.reihenfolge[i];
            s.reihenfolge[i] = s.reihenfolge[j];
            s.reihenfolge[j] = tmp;
        }
    }

    s.current  = 0;
    s.gemischt = einstellungen.zufall;
    s.bereit   = true;
}


void stapel_zuruecksetzen(Stapel &s)
{
    // Beim nächsten Öffnen wird neu sortiert bzw. neu gemischt
    // und wieder bei Karte 1 begonnen.
    s.bereit = false;
}


// Der Stapel, der gerade angezeigt wird
static Stapel *stapel = nullptr;

static lv_obj_t *label_vorne   = nullptr;
static lv_obj_t *label_hinten  = nullptr;
static lv_obj_t *label_hint    = nullptr;
static lv_obj_t *label_counter = nullptr;


static void update_card()
{
    const Karte &karte = stapel->karten[stapel->reihenfolge[stapel->current]];

    // Abfragerichtung: Was steht vorne, was ist verdeckt?
    if (stapel->umkehrbar && einstellungen.deutsch_zuerst)
    {
        lv_label_set_text(label_vorne, karte.hinten);
        lv_label_set_text(label_hinten, karte.vorne);
    }
    else
    {
        lv_label_set_text(label_vorne, karte.vorne);
        lv_label_set_text(label_hinten, karte.hinten);
    }

    // Rückseite verstecken, Hinweis zeigen
    lv_obj_add_flag(label_hinten, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(label_hint, LV_OBJ_FLAG_HIDDEN);

    lv_label_set_text_fmt(label_counter, "%d / %d",
                          stapel->current + 1, stapel->anzahl);
}


static void card_clicked(lv_event_t *event)
{
    // Rückseite zeigen, Hinweis verstecken
    lv_obj_remove_flag(label_hinten, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(label_hint, LV_OBJ_FLAG_HIDDEN);
}


static void next_clicked(lv_event_t *event)
{
    // Nach der letzten Karte wieder von vorne anfangen
    stapel->current = (stapel->current + 1) % stapel->anzahl;
    update_card();
}

static void prev_clicked(lv_event_t *event)
{
    // Vor der ersten Karte zur letzten springen.
    // "+ anzahl" verhindert, dass current negativ wird.
    stapel->current = (stapel->current - 1 + stapel->anzahl) % stapel->anzahl;
    update_card();
}


// Label für die Karte: mittig, bricht lange Sätze um.
static lv_obj_t *create_card_label(lv_obj_t *card, const lv_font_t *font, int y)
{
    lv_obj_t *label = lv_label_create(card);
    setze_breite(label, BREITE - 70);
    lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(label, font, 0);
    setze_ausrichtung(label, LV_ALIGN_CENTER, 0, y);
    return label;
}


void show_karten(Stapel &s, lv_event_cb_t on_back)
{
    stapel_vorbereiten(s);
    stapel = &s;

    lv_obj_t *screen = create_page(s.titel, on_back);

    // Die Karte ist ein großer Button, damit man sie antippen kann.
    lv_obj_t *card = lv_button_create(screen);
    setze_groesse(card, BREITE - 40, 140);
    setze_ausrichtung(card, LV_ALIGN_TOP_MID, 0, 46);
    lv_obj_set_style_bg_color(card, lv_color_hex(COLOR_CARD), 0);
    lv_obj_set_style_pad_all(card, px(6), 0);
    lv_obj_set_style_radius(card, px(8), 0);
    lv_obj_add_event_cb(card, card_clicked, LV_EVENT_CLICKED, nullptr);

    label_vorne = create_card_label(card, s.vorne_code ? FONT_CODE : FONT_GROSS, -30);

    // Rückseite und Hinweis liegen an derselben Stelle,
    // es ist immer nur eins von beiden sichtbar.
    label_hinten = create_card_label(card, s.vorne_code ? FONT_NORMAL : FONT_GROSS, 30);
    lv_obj_set_style_text_color(label_hinten, lv_color_hex(COLOR_HIGHLIGHT), 0);

    label_hint = create_card_label(card, FONT_NORMAL, 30);
    lv_label_set_text(label_hint, "Tippen zum Aufdecken");
    lv_obj_set_style_text_color(label_hint, lv_color_hex(COLOR_HINT), 0);

    label_counter = create_nav_bar(screen, prev_clicked, next_clicked);

    update_card();
    show_screen(screen);
}
