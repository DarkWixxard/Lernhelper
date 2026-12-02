// ============================================================
// KARTEIKARTEN
//
// Für Begriffe und Fragen mit kurzer Antwort.
//
//   Zugedeckt:                          Aufgedeckt:
//   +--------------------------------+  +--------------------------------+
//   | <          VOKABELN    ✓ 12    |  | <          VOKABELN    ✓ 12    |
//   |  +--------------------------+  |  |  +--------------------------+  |
//   |  |         el perro         |  |  |  |         el perro         |  |
//   |  |   Tippen zum Aufdecken   |  |  |  |         der Hund         |  |
//   |  +--------------------------+  |  |  +--------------------------+  |
//   | [< Zurück]  1 / 693 [Weiter >] |  | [✗ Nochmal] 1 / 693 [✓ Gewusst]|
//   +--------------------------------+  +--------------------------------+
//
// - Karte antippen: aufdecken, nochmal antippen: wieder zudecken
// - "Gewusst" merkt sich die Karte (grüner Rahmen) und geht weiter
// - "Nochmal" nimmt die Markierung weg und geht weiter
// - Oben rechts steht, wie viele Karten man schon gewusst hat
//
// Was gewusst ist, steht als 1 Bit pro Karte im Flash, unter dem
// Namen speicher_name des Stapels (hw_daten_speichern).
// ============================================================

#include <stdlib.h>
#include <string.h>
#include "screens.h"


// ------------------------------------------------------------
// Gewusst-Markierungen (1 Bit pro Karte)
// ------------------------------------------------------------

static int bytes_fuer(const Stapel &s) { return (s.anzahl + 7) / 8; }

static bool ist_gewusst(const Stapel &s, int karte)
{
    return (s.gewusst[karte / 8] >> (karte % 8)) & 1;
}

static void setze_gewusst(Stapel &s, int karte, bool gewusst)
{
    if (gewusst)
        s.gewusst[karte / 8] |= (uint8_t)(1 << (karte % 8));
    else
        s.gewusst[karte / 8] &= (uint8_t)~(1 << (karte % 8));
}

// Beim ersten Öffnen die gespeicherten Markierungen holen
static void gewusst_laden(Stapel &s)
{
    if (s.geladen) return;
    if (!hw_daten_laden(s.speicher_name, s.gewusst, bytes_fuer(s)))
    {
        memset(s.gewusst, 0, bytes_fuer(s));
    }
    s.geladen = true;
}

static void gewusst_speichern(Stapel &s)
{
    hw_daten_speichern(s.speicher_name, s.gewusst, bytes_fuer(s));
}

int stapel_anzahl_gewusst(Stapel &s)
{
    gewusst_laden(s);
    int anzahl = 0;
    for (int i = 0; i < s.anzahl; i++)
    {
        if (ist_gewusst(s, i)) anzahl++;
    }
    return anzahl;
}

void stapel_gewusst_loeschen(Stapel &s)
{
    memset(s.gewusst, 0, bytes_fuer(s));
    s.geladen = true;
    gewusst_speichern(s);
}


// ------------------------------------------------------------
// Reihenfolge
// ------------------------------------------------------------

// Erstellt die Reihenfolge neu, wenn sie noch fehlt oder wenn
// "Zufällige Reihenfolge" inzwischen umgestellt wurde.
//
// "reihenfolge" enthält die Nummern der Karten. Normal ist das
// 0, 1, 2, ... - bei "Zufällige Reihenfolge" wird sie gemischt.
// Die Karten selbst bleiben unverändert.
static void stapel_vorbereiten(Stapel &s)
{
    gewusst_laden(s);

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


// ------------------------------------------------------------
// Seite
// ------------------------------------------------------------

// Der Stapel, der gerade angezeigt wird
static Stapel *stapel = nullptr;

static lv_obj_t *card          = nullptr;
static lv_obj_t *label_vorne   = nullptr;
static lv_obj_t *label_hinten  = nullptr;
static lv_obj_t *label_hint    = nullptr;
static lv_obj_t *label_counter = nullptr;
static lv_obj_t *label_gewusst = nullptr;   // oben rechts: "✓ 12"
static lv_obj_t *button_links  = nullptr;   // Zurück bzw. Nochmal
static lv_obj_t *button_rechts = nullptr;   // Weiter bzw. Gewusst

static bool aufgedeckt   = false;
static bool alle_gewusst = false;   // nichts mehr zu lernen (beim Überspringen)
static bool direkt       = false;   // aus der Suchliste geöffnet: nicht überspringen


static int aktuelle_karte()
{
    return stapel->reihenfolge[stapel->current];
}


// Die zwei Buttons unten passend zum Zustand beschriften
static void buttons_anpassen()
{
    lv_obj_t *text_links  = lv_obj_get_child(button_links, 0);
    lv_obj_t *text_rechts = lv_obj_get_child(button_rechts, 0);

    if (aufgedeckt)
    {
        lv_label_set_text(text_links, LV_SYMBOL_CLOSE " Nochmal");
        lv_label_set_text(text_rechts, LV_SYMBOL_OK " Gewusst");
        lv_obj_set_style_bg_color(button_links, lv_color_hex(COLOR_FALSCH), 0);
        lv_obj_set_style_bg_color(button_rechts, lv_color_hex(COLOR_RICHTIG), 0);
    }
    else
    {
        lv_label_set_text(text_links, LV_SYMBOL_LEFT " Zurück");
        lv_label_set_text(text_rechts, "Weiter " LV_SYMBOL_RIGHT);
        lv_obj_set_style_bg_color(button_links, lv_color_hex(button_farbe()), 0);
        lv_obj_set_style_bg_color(button_rechts, lv_color_hex(button_farbe()), 0);
    }
}


static void update_card()
{
    aufgedeckt = false;

    lv_label_set_text_fmt(label_gewusst, LV_SYMBOL_OK " %d", stapel_anzahl_gewusst(*stapel));
    lv_label_set_text_fmt(label_counter, "%d / %d", stapel->current + 1, stapel->anzahl);

    if (alle_gewusst)
    {
        lv_label_set_text(label_vorne, "Alles gewusst!");
        lv_label_set_text(label_hint, "Zum Wiederholen: Einstellungen > Lernen > Gewusst löschen");
        lv_obj_add_flag(label_hinten, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(label_hint, LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_style_border_width(card, 0, 0);
        buttons_anpassen();
        return;
    }

    const Karte &karte = stapel->karten[aktuelle_karte()];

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
    lv_label_set_text(label_hint, "Tippen zum Aufdecken");
    lv_obj_add_flag(label_hinten, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(label_hint, LV_OBJ_FLAG_HIDDEN);

    // Gewusste Karten haben einen grünen Rahmen
    bool gewusst = ist_gewusst(*stapel, aktuelle_karte());
    lv_obj_set_style_border_width(card, gewusst ? px(3) : 0, 0);
    lv_obj_set_style_border_color(card, lv_color_hex(COLOR_RICHTIG), 0);

    buttons_anpassen();
}


// Geht "schritt" Karten weiter (+1) oder zurück (-1). Mit
// "Gewusste überspringen" werden gewusste Karten ausgelassen.
static void gehe(int schritt)
{
    int n = stapel->anzahl;
    int pos = stapel->current;

    for (int versuch = 0; versuch < n; versuch++)
    {
        // "+ n" verhindert, dass pos negativ wird
        pos = (pos + schritt + n) % n;

        if (!einstellungen.gewusste_ueberspringen ||
            !ist_gewusst(*stapel, stapel->reihenfolge[pos]))
        {
            stapel->current = pos;
            alle_gewusst = false;
            update_card();
            return;
        }
    }

    // Alle Karten sind gewusst
    alle_gewusst = true;
    update_card();
}


static void card_clicked(lv_event_t *event)
{
    if (alle_gewusst) return;

    // Abwechselnd aufdecken und wieder zudecken
    aufgedeckt = !aufgedeckt;
    if (aufgedeckt)
    {
        lv_obj_remove_flag(label_hinten, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(label_hint, LV_OBJ_FLAG_HIDDEN);
    }
    else
    {
        lv_obj_add_flag(label_hinten, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(label_hint, LV_OBJ_FLAG_HIDDEN);
    }
    buttons_anpassen();
}


// Linker Button: zugedeckt "Zurück", aufgedeckt "Nochmal"
static void links_clicked(lv_event_t *event)
{
    if (aufgedeckt)
    {
        setze_gewusst(*stapel, aktuelle_karte(), false);
        gewusst_speichern(*stapel);
        gehe(+1);
    }
    else
    {
        gehe(-1);
    }
}

// Rechter Button: zugedeckt "Weiter", aufgedeckt "Gewusst"
static void rechts_clicked(lv_event_t *event)
{
    if (aufgedeckt)
    {
        setze_gewusst(*stapel, aktuelle_karte(), true);
        gewusst_speichern(*stapel);
    }
    gehe(+1);
}


// Label für die Karte: mittig, bricht lange Sätze um.
static lv_obj_t *create_card_label(lv_obj_t *parent, const lv_font_t *font, int y)
{
    lv_obj_t *label = lv_label_create(parent);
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
    alle_gewusst = false;

    lv_obj_t *screen = create_page(s.titel, on_back);

    // Oben rechts: wie viele Karten schon gewusst sind
    label_gewusst = lv_label_create(screen);
    lv_obj_set_style_text_color(label_gewusst, lv_color_hex(COLOR_RICHTIG), 0);
    setze_ausrichtung(label_gewusst, LV_ALIGN_TOP_RIGHT, -6, 14);

    // Die Karte ist ein großer Button, damit man sie antippen kann.
    card = lv_button_create(screen);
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
    lv_obj_set_style_text_color(label_hint, lv_color_hex(COLOR_HINT), 0);

    label_counter = create_nav_bar(screen, links_clicked, rechts_clicked);

    // Die zwei Buttons der Leiste sind die letzten beiden vor dem Zähler
    uint32_t n = lv_obj_get_child_count(screen);
    button_links  = lv_obj_get_child(screen, n - 3);
    button_rechts = lv_obj_get_child(screen, n - 2);

    // Ist die aktuelle Karte schon gewusst und soll übersprungen
    // werden, gleich zur nächsten ungewussten gehen
    if (!direkt && einstellungen.gewusste_ueberspringen && ist_gewusst(s, aktuelle_karte()))
    {
        gehe(+1);
    }
    else
    {
        update_card();
    }
    direkt = false;
    show_screen(screen);
}


// Öffnet den Stapel bei einer bestimmten Karte (aus der Suchliste).
// "karte" ist die Nummer in der Liste, nicht die Position in der
// (vielleicht gemischten) Reihenfolge.
void show_karten_bei(Stapel &s, int karte, lv_event_cb_t on_back)
{
    stapel_vorbereiten(s);
    for (int pos = 0; pos < s.anzahl; pos++)
    {
        if (s.reihenfolge[pos] == karte) s.current = pos;
    }
    direkt = true;
    show_karten(s, on_back);
}
