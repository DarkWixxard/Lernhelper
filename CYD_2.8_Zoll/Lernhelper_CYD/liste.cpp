// ============================================================
// SUCHLISTE
//
// Alle Einträge eines Bereichs in einer Liste, mit Suchfeld.
//
//   Ohne Tastatur:                      Beim Tippen:
//   +--------------------------------+  +--------------------------------+
//   | <          SUCHEN              |  | <          SUCHEN              |
//   |  [Suchen ...               ]   |  |  [haus                     ]   |
//   |  hola             hallo        |  |  la casa          das Haus     |
//   |  gracias          danke        |  |  +--------------------------+  |
//   |  ...                           |  |  | q w e r t z u i o p      |  |
//   |  ...                           |  |  | a s d f g h j k l ñ      |  |
//   |  [ < ]     1 / 24      [ > ]   |  |  | y x c v b n m  <x        |  |
//   +--------------------------------+  +--------------------------------+
//
// - Suchfeld antippen: Tastatur erscheint, die Liste filtert bei
//   jedem Buchstaben. Der Haken auf der Tastatur blendet sie aus.
// - Gesucht wird in beiden Spalten, ohne Groß/klein und ohne
//   Akzente: "nino" findet "el niño", "uber" findet "über".
// - Es werden immer höchstens SEITE Einträge gleichzeitig angezeigt,
//   sonst würde der LVGL-Speicher bei sehr vielen Karten nicht reichen.
//   Mit < und > blättert man durch die Seiten.
// ============================================================

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "screens.h"


constexpr int SEITE = 15;          // Einträge pro Seite (mehr reicht neben
                                   // einer offenen Karte nicht für den Speicher)
constexpr int ZEILE = 26;          // Höhe einer Zeile in Punkten
constexpr int TASTATUR_H = 110;    // Höhe der Tastatur in Punkten

static Liste *liste = nullptr;

static lv_obj_t *suchfeld   = nullptr;
static lv_obj_t *bereich    = nullptr;   // scrollbare Liste
static lv_obj_t *tastatur   = nullptr;
static lv_obj_t *seitenzeile = nullptr;  // < 1 / 24 >
static lv_obj_t *label_seite = nullptr;


// ------------------------------------------------------------
// Suchen ohne Akzente und ohne Groß/klein
// ------------------------------------------------------------

// Macht aus "El Niño" -> "el nino", aus "Größe" -> "grose".
// Die Texte sind UTF-8: Umlaute und Akzente bestehen aus zwei
// Bytes, das erste ist 0xC3.
static void normalisieren(const char *ein, char *aus, int max)
{
    int n = 0;
    const unsigned char *p = (const unsigned char *)ein;

    while (*p && n < max - 1)
    {
        unsigned char c = *p++;
        char neu = 0;

        if (c < 0x80)
        {
            neu = (char)tolower(c);
        }
        else if (c == 0xC3 && *p)
        {
            unsigned char d = *p++;
            switch (d)
            {
                case 0xA0: case 0xA1: case 0xA2: case 0xA4:
                case 0x80: case 0x81: case 0x82: case 0x84: neu = 'a'; break;
                case 0xA8: case 0xA9: case 0xAA:
                case 0x88: case 0x89: case 0x8A:             neu = 'e'; break;
                case 0xAD: case 0x8D:                        neu = 'i'; break;
                case 0xB3: case 0xB6: case 0x93: case 0x96:  neu = 'o'; break;
                case 0xBA: case 0xBC: case 0x9A: case 0x9C:  neu = 'u'; break;
                case 0xB1: case 0x91:                        neu = 'n'; break;
                case 0x9F:                                   neu = 's'; break;
                default: break;
            }
        }
        else
        {
            // anderes Sonderzeichen (z. B. ¿ ¡ Ω): restliche Bytes überspringen
            while ((*p & 0xC0) == 0x80) p++;
        }

        if (neu) aus[n++] = neu;
    }
    aus[n] = '\0';
}

static bool passt(const char *text, const char *suche_norm)
{
    if (suche_norm[0] == '\0') return true;
    if (text == nullptr) return false;

    char norm[160];
    normalisieren(text, norm, sizeof(norm));
    return strstr(norm, suche_norm) != nullptr;
}


// ------------------------------------------------------------
// Liste aufbauen
// ------------------------------------------------------------

static void zurueck_zur_liste(lv_event_t *event)
{
    show_liste(*liste);
}

static void eintrag_clicked(lv_event_t *event)
{
    // In user_data steht: Quelle * 65536 + Nummer
    lv_obj_t *zeile = (lv_obj_t *)lv_event_get_current_target(event);
    uintptr_t wert = (uintptr_t)lv_obj_get_user_data(zeile);
    int quelle = (int)(wert >> 16);
    int nummer = (int)(wert & 0xFFFF);

    liste->quellen[quelle].oeffnen(nummer, zurueck_zur_liste);
}


// Eine Zeile: links (weiß) und rechts (grau), zu lange Texte enden mit "..."
static void zeile_erstellen(int quelle, int nummer, const char *links, const char *rechts)
{
    lv_obj_t *zeile = lv_obj_create(bereich);
    lv_obj_remove_style_all(zeile);
    lv_obj_set_width(zeile, lv_pct(100));
    lv_obj_set_height(zeile, px(ZEILE));
    lv_obj_set_style_bg_color(zeile, lv_color_hex(COLOR_CARD), LV_STATE_PRESSED);
    lv_obj_set_style_bg_opa(zeile, LV_OPA_COVER, LV_STATE_PRESSED);
    lv_obj_set_style_border_side(zeile, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(zeile, 1, 0);
    lv_obj_set_style_border_color(zeile, lv_color_hex(COLOR_CARD), 0);
    lv_obj_remove_flag(zeile, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(zeile, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_user_data(zeile, (void *)(uintptr_t)((quelle << 16) | nummer));
    lv_obj_add_event_cb(zeile, eintrag_clicked, LV_EVENT_CLICKED, nullptr);

    int breite = BREITE - 34;    // Platz in der Zeile
    int links_w = breite * 52 / 100;

    lv_obj_t *a = lv_label_create(zeile);
    lv_label_set_text(a, links);
    lv_label_set_long_mode(a, LV_LABEL_LONG_DOT);
    setze_breite(a, links_w - 4);
    lv_obj_set_height(a, lv_font_get_line_height(FONT_NORMAL));   // nur eine Zeile
    setze_ausrichtung(a, LV_ALIGN_LEFT_MID, 2, 0);

    lv_obj_t *b = lv_label_create(zeile);
    lv_label_set_text(b, rechts);
    lv_label_set_long_mode(b, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_color(b, lv_color_hex(COLOR_HINT), 0);
    setze_breite(b, breite - links_w - 4);
    lv_obj_set_height(b, lv_font_get_line_height(FONT_NORMAL));
    setze_ausrichtung(b, LV_ALIGN_LEFT_MID, links_w, 0);
}


static void liste_fuellen()
{
    lv_obj_clean(bereich);
    lv_obj_scroll_to_y(bereich, 0, LV_ANIM_OFF);

    char suche_norm[40];
    normalisieren(liste->suche, suche_norm, sizeof(suche_norm));

    // Erst zählen, dann nur die Einträge der aktuellen Seite anlegen
    int treffer = 0;
    int von = liste->seite * SEITE;

    for (int q = 0; q < liste->anzahl_quellen; q++)
    {
        const ListenQuelle &quelle = liste->quellen[q];
        int n = quelle.anzahl();
        for (int i = 0; i < n; i++)
        {
            const char *links = nullptr;
            const char *rechts = nullptr;
            quelle.text(i, &links, &rechts);
            if (!passt(links, suche_norm) && !passt(rechts, suche_norm)) continue;

            if (treffer >= von && treffer < von + SEITE)
            {
                zeile_erstellen(q, i, links, rechts ? rechts : "");
            }
            treffer++;
        }
    }

    // Seite zu weit (z. B. nach neuer Suche): auf die erste zurück
    if (treffer > 0 && von >= treffer)
    {
        liste->seite = 0;
        liste_fuellen();
        return;
    }

    if (treffer == 0)
    {
        lv_obj_t *nichts = lv_label_create(bereich);
        lv_label_set_text(nichts, "Nichts gefunden.");
        lv_obj_set_style_text_color(nichts, lv_color_hex(COLOR_HINT), 0);
    }

    int seiten = (treffer + SEITE - 1) / SEITE;
    if (seiten < 1) seiten = 1;
    lv_label_set_text_fmt(label_seite, "%d / %d  (%d)", liste->seite + 1, seiten, treffer);
}


// ------------------------------------------------------------
// Bedienung
// ------------------------------------------------------------

static void tastatur_zeigen(bool zeigen)
{
    // Die Tastatur liegt unten über der Seitenzeile.
    // Die Liste wird so lang, dass sie bis dahin reicht.
    int unten = zeigen ? HOEHE - TASTATUR_H : HOEHE - 40;
    setze_groesse(bereich, BREITE - 20, unten - 80);

    if (zeigen)
    {
        lv_obj_remove_flag(tastatur, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(seitenzeile, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_state(suchfeld, LV_STATE_FOCUSED);
    }
    else
    {
        lv_obj_add_flag(tastatur, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(seitenzeile, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_state(suchfeld, LV_STATE_FOCUSED);
    }
}

static void suchfeld_clicked(lv_event_t *event)
{
    tastatur_zeigen(true);
}

static void tastatur_fertig(lv_event_t *event)
{
    tastatur_zeigen(false);
}

static void suche_geaendert(lv_event_t *event)
{
    strncpy(liste->suche, lv_textarea_get_text(suchfeld), sizeof(liste->suche) - 1);
    liste->suche[sizeof(liste->suche) - 1] = '\0';
    liste->seite = 0;
    liste_fuellen();
}

static void seite_zurueck(lv_event_t *event)
{
    if (liste->seite > 0)
    {
        liste->seite--;
        liste_fuellen();
    }
}

static void seite_weiter(lv_event_t *event)
{
    liste->seite++;
    liste_fuellen();   // ist es zu weit, springt liste_fuellen auf Seite 1
}


// Tastatur: nur Kleinbuchstaben (beim Suchen ist Groß/klein egal),
// ñ, Leerzeichen, Löschen und der Haken zum Ausblenden
static const char *const TASTEN[] =
{
    "q", "w", "e", "r", "t", "z", "u", "i", "o", "p", "\n",
    "a", "s", "d", "f", "g", "h", "j", "k", "l", "ñ", "\n",
    "y", "x", "c", "v", "b", "n", "m", LV_SYMBOL_BACKSPACE, "\n",
    " ", LV_SYMBOL_OK, ""
};

// Breite der Tasten: normale Tasten 1, Löschen 3, Leertaste 7, Haken 3.
// In C++ muss die Zahl in den Typ lv_buttonmatrix_ctrl_t umgewandelt werden.
#define BREIT(n) ((lv_buttonmatrix_ctrl_t)(n))
static const lv_buttonmatrix_ctrl_t TASTEN_BREITE[] =
{
    BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1),
    BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1),
    BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(1), BREIT(3),
    BREIT(7), BREIT(3)
};


void show_liste(Liste &l)
{
    liste = &l;

    lv_obj_t *screen = create_page(l.titel, l.zurueck);

    // Suchfeld
    suchfeld = lv_textarea_create(screen);
    lv_textarea_set_one_line(suchfeld, true);
    lv_textarea_set_placeholder_text(suchfeld, SYMBOL_SUCHEN "  Suchen ...");
    lv_textarea_set_text(suchfeld, l.suche);
    setze_breite(suchfeld, BREITE - 20);
    setze_pos(suchfeld, 10, 42);
    lv_obj_set_style_pad_ver(suchfeld, px(5), 0);
    lv_obj_add_event_cb(suchfeld, suchfeld_clicked, LV_EVENT_CLICKED, nullptr);
    lv_obj_add_event_cb(suchfeld, suche_geaendert, LV_EVENT_VALUE_CHANGED, nullptr);

    // Liste (scrollbar, Einträge untereinander)
    bereich = lv_obj_create(screen);
    lv_obj_remove_style_all(bereich);
    setze_pos(bereich, 10, 80);
    lv_obj_set_flex_flow(bereich, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_right(bereich, px(6), 0);
    lv_obj_set_scroll_dir(bereich, LV_DIR_VER);
    lv_obj_set_style_bg_color(bereich, lv_color_hex(COLOR_HINT), LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(bereich, LV_OPA_COVER, LV_PART_SCROLLBAR);
    lv_obj_set_style_width(bereich, px(3), LV_PART_SCROLLBAR);

    // Seitenzeile unten: [<]  1 / 24 (693)  [>]
    seitenzeile = lv_obj_create(screen);
    lv_obj_remove_style_all(seitenzeile);
    setze_groesse(seitenzeile, BREITE, 40);
    setze_pos(seitenzeile, 0, HOEHE - 40);
    lv_obj_remove_flag(seitenzeile, LV_OBJ_FLAG_SCROLLABLE);
    create_button(seitenzeile, LV_SYMBOL_LEFT, 10, 2, 60, 34, seite_zurueck);
    create_button(seitenzeile, LV_SYMBOL_RIGHT, BREITE - 70, 2, 60, 34, seite_weiter);
    label_seite = lv_label_create(seitenzeile);
    setze_ausrichtung(label_seite, LV_ALIGN_CENTER, 0, 0);

    // Tastatur, erst beim Antippen des Suchfelds sichtbar
    tastatur = lv_keyboard_create(screen);
    lv_keyboard_set_map(tastatur, LV_KEYBOARD_MODE_USER_1, TASTEN, TASTEN_BREITE);
    lv_keyboard_set_mode(tastatur, LV_KEYBOARD_MODE_USER_1);
    lv_keyboard_set_textarea(tastatur, suchfeld);
    lv_obj_set_style_text_font(tastatur, FONT_NORMAL, 0);
    setze_groesse(tastatur, BREITE, TASTATUR_H);
    lv_obj_align(tastatur, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_event_cb(tastatur, tastatur_fertig, LV_EVENT_READY, nullptr);
    lv_obj_add_event_cb(tastatur, tastatur_fertig, LV_EVENT_CANCEL, nullptr);

    tastatur_zeigen(false);
    liste_fuellen();
    show_screen(screen);
}


void create_such_button(lv_obj_t *screen, lv_event_cb_t on_click)
{
    create_button(screen, SYMBOL_SUCHEN, BREITE - 49, 5, 44, 32, on_click);
}
