// ============================================================
// AUSWAHL-QUIZ
//
// Eine Frage und vier Antworten. Eine ist richtig, die anderen
// drei sind zufällige andere Einträge aus derselben Liste,
// möglichst aus der Nähe (dort stehen Wörter zum selben Thema).
//
//   +--------------------------------+
//   | <        VOKABEL-QUIZ          |
//   |            el perro            |
//   |  +-------------+ +-----------+ |
//   |  |  die Katze  | |  der Hund | |
//   |  +-------------+ +-----------+ |
//   |  +-------------+ +-----------+ |
//   |  |  das Pferd  | |  die Kuh  | |
//   |  +-------------+ +-----------+ |
//   |  Richtig: 3 von 4  [Weiter >]  |
//   +--------------------------------+
//
// Richtig angetippt: grün. Falsch: rot, und die richtige wird grün.
// Die übrigen Antworten werden grau.
// Genutzt von: Vokabel-Quiz (spanisch.cpp), Bauteil-Quiz (bauteile.cpp)
// ============================================================

#include <stdlib.h>
#include <string.h>
#include "screens.h"


static AuswahlQuiz *quiz = nullptr;

static lv_obj_t *bereich       = nullptr;   // hier baut frage_zeigen die Frage auf
static lv_obj_t *antworten[4]  = {};
static lv_obj_t *label_punkte  = nullptr;

static int  richtige_stelle = 0;     // welcher der 4 Buttons richtig ist
static bool beantwortet     = false;


// Wählt "anzahl" verschiedene Einträge außer "frage".
// Bevorzugt Einträge in der Nähe, damit die falschen Antworten
// zum selben Thema passen und nicht zu leicht sind.
static void falsche_waehlen(int frage, int *ergebnis, int anzahl)
{
    const char *richtig = quiz->antwort(frage);
    int gefunden = 0;

    for (int versuch = 0; versuch < 200 && gefunden < anzahl; versuch++)
    {
        int nah = (versuch < 100) ? 30 : quiz->anzahl;   // erst nah, dann überall
        int i = frage - nah + rand() % (2 * nah + 1);
        if (i < 0 || i >= quiz->anzahl || i == frage) continue;

        // Keine Antwort doppelt und keine, die gleich wie die richtige lautet
        const char *text = quiz->antwort(i);
        bool doppelt = strcmp(text, richtig) == 0;
        for (int k = 0; k < gefunden; k++)
        {
            if (strcmp(text, quiz->antwort(ergebnis[k])) == 0) doppelt = true;
        }
        if (!doppelt) ergebnis[gefunden++] = i;
    }
}


static void punkte_zeigen()
{
    lv_label_set_text_fmt(label_punkte, "Richtig: %d von %d", quiz->richtige, quiz->gestellt);
}


static void neue_frage()
{
    beantwortet = false;

    int frage = rand() % quiz->anzahl;
    int falsche[3] = { 0, 0, 0 };
    falsche_waehlen(frage, falsche, 3);

    lv_obj_clean(bereich);
    quiz->frage_zeigen(bereich, frage);

    // Die richtige Antwort kommt auf einen zufälligen der 4 Buttons
    richtige_stelle = rand() % 4;
    int f = 0;
    for (int i = 0; i < 4; i++)
    {
        int eintrag = (i == richtige_stelle) ? frage : falsche[f++];
        lv_label_set_text(lv_obj_get_child(antworten[i], 0), quiz->antwort(eintrag));
        lv_obj_set_style_bg_color(antworten[i], lv_color_hex(button_farbe()), 0);
    }

    punkte_zeigen();
}


static void antwort_clicked(lv_event_t *event)
{
    if (beantwortet) return;   // erst "Weiter" drücken
    beantwortet = true;

    lv_obj_t *button = (lv_obj_t *)lv_event_get_target(event);
    int gewaehlt = 0;
    for (int i = 0; i < 4; i++)
    {
        if (antworten[i] == button) gewaehlt = i;
    }

    quiz->gestellt++;
    if (gewaehlt == richtige_stelle)
    {
        quiz->richtige++;
    }

    // Alle anderen grau, damit man Rot auch bei roten Buttons sieht
    for (int i = 0; i < 4; i++)
    {
        lv_obj_set_style_bg_color(antworten[i], lv_color_hex(0x546E7A), 0);
    }
    lv_obj_set_style_bg_color(button, lv_color_hex(COLOR_FALSCH), 0);
    lv_obj_set_style_bg_color(antworten[richtige_stelle], lv_color_hex(COLOR_RICHTIG), 0);

    punkte_zeigen();
}


static void weiter_clicked(lv_event_t *event)
{
    neue_frage();
}


void show_auswahl_quiz(AuswahlQuiz &q, lv_event_cb_t on_back)
{
    quiz = &q;

    lv_obj_t *screen = create_page(q.titel, on_back);

    // Bereich für die Frage (Wort oder Schaltzeichen)
    bereich = lv_obj_create(screen);
    lv_obj_remove_style_all(bereich);
    setze_pos(bereich, 10, 44);
    setze_groesse(bereich, BREITE - 20, 62);
    lv_obj_remove_flag(bereich, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(bereich, LV_OBJ_FLAG_CLICKABLE);

    // 4 Antworten, 2 x 2. Lange Antworten brechen um.
    constexpr int GAP = 8;
    constexpr int W = (BREITE - 20 - GAP) / 2;
    constexpr int H = 40;
    for (int i = 0; i < 4; i++)
    {
        int x = 10 + (i % 2) * (W + GAP);
        int y = 108 + (i / 2) * (H + GAP - 2);
        antworten[i] = create_button(screen, "", x, y, W, H, antwort_clicked);
        lv_obj_set_style_pad_hor(antworten[i], px(4), 0);
        lv_obj_set_style_pad_ver(antworten[i], px(1), 0);

        lv_obj_t *label = lv_obj_get_child(antworten[i], 0);
        lv_obj_set_width(label, lv_pct(100));
        lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
    }

    label_punkte = lv_label_create(screen);
    setze_ausrichtung(label_punkte, LV_ALIGN_BOTTOM_LEFT, 12, -19);

    create_button(screen, "Weiter " LV_SYMBOL_RIGHT,
                  BREITE - 120, HOEHE - 46, 110, 38, weiter_clicked);

    neue_frage();
    show_screen(screen);
}
