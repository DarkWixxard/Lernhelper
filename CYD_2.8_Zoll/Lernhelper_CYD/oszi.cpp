// ============================================================
// ELEKTROTECHNIK: OSZILLOSKOP
//
// Untermenü mit zwei Bereichen:
//
//   +--------------------------------+
//   | <        OSZILLOSKOP           |
//   |   +------------------------+   |
//   |   |    GRUNDLAGEN (25)     |   |
//   |   +------------------------+   |
//   |   |  BAUTEILE MESSEN (20)  |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// GRUNDLAGEN: Bedienung, Einstellungen, Messwerte ablesen
// MESSEN:     Welche Bauteile und Signale man messen kann und wie
//
// Viele Karten zeigen einen Oszi-Bildschirm mit Raster und Kurve
// (oszi_raster und kurve in zeichnen.h). Die Fläche ist
// BILD_W x BILD_H = 280 x 110 Punkte groß.
// ============================================================

#include <math.h>
#include <stdio.h>
#include "screens.h"
#include "zeichnen.h"

static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }

static const float PI_F = 3.14159265f;


// ------------------------------------------------------------
// Bilder
// ------------------------------------------------------------

// INHALT-BILDER-ANFANG
// Zwei Schwingungen Sinus
static float f_sinus(float t) { return 0.8f * sinf(2 * PI_F * 2 * t); }

static void b_sinus(lv_obj_t *f)
{
    oszi_raster(f, 40, 5, 200, 100);
    kurve(f, 40, 5, 200, 100, f_sinus);
    linie(f, { P(30, 15), P(30, 95) }, 1);
    beschriftung(f, "U", 14, 46);
    beschriftung(f, "t", 244, 82);
}
// INHALT-BILDER-ENDE


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------

// Titel, Bild, Code, Text, Lösung
static const Thema GRUNDLAGEN[] =
{
// INHALT-GRUNDLAGEN-ANFANG
    {
        "Was zeigt ein Oszi?", b_sinus, nullptr,
        "Ein Oszilloskop zeichnet eine Spannung über der Zeit. "
        "Nach rechts läuft die Zeit, nach oben die Spannung.",
        nullptr
    },
// INHALT-GRUNDLAGEN-ENDE
};

static const Thema MESSEN[] =
{
// INHALT-MESSEN-ANFANG
    {
        "Sinus messen", b_sinus, nullptr,
        "Tastkopf an das Signal, Masseklemme an GND.",
        nullptr
    },
// INHALT-MESSEN-ENDE
};


// ------------------------------------------------------------
// Untermenü und Seiten
// ------------------------------------------------------------

static Lernstapel grundlagen_stapel = { "GRUNDLAGEN", ANZAHL_VON(GRUNDLAGEN), nullptr, nullptr, 0,
                                        "Tippen für die Lösung", 0, GRUNDLAGEN };
static Lernstapel messen_stapel     = { "MESSEN", ANZAHL_VON(MESSEN), nullptr, nullptr, 0,
                                        "Tippen für die Lösung", 0, MESSEN };

static void back_to_oszi(lv_event_t *event)    { show_oszi(); }
static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

static void grundlagen_clicked(lv_event_t *event) { show_lernkarten(grundlagen_stapel, back_to_oszi); }
static void messen_clicked(lv_event_t *event)     { show_lernkarten(messen_stapel, back_to_oszi); }

void show_oszi()
{
    lv_obj_t *screen = create_page("OSZILLOSKOP", back_to_elektro);

    char text[2][40];
    snprintf(text[0], sizeof(text[0]), "GRUNDLAGEN (%d)", ANZAHL_VON(GRUNDLAGEN));
    snprintf(text[1], sizeof(text[1]), "BAUTEILE MESSEN (%d)", ANZAHL_VON(MESSEN));

    const MenuEintrag eintraege[] =
    {
        { text[0], grundlagen_clicked },
        { text[1], messen_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));

    show_screen(screen);
}

void oszi_fortschritt_zuruecksetzen()
{
    grundlagen_stapel.current = 0;
    messen_stapel.current = 0;
}

int anzahl_oszi() { return ANZAHL_VON(GRUNDLAGEN) + ANZAHL_VON(MESSEN); }


// Für die Suchliste (elektrotechnik.cpp)
static int  grund_anzahl() { return ANZAHL_VON(GRUNDLAGEN); }
static void grund_text(int i, const char **a, const char **b) { *a = GRUNDLAGEN[i].titel; *b = "Oszi"; }
static void grund_oeffnen(int i, lv_event_cb_t z) { grundlagen_stapel.current = i; show_lernkarten(grundlagen_stapel, z); }

static int  messen_anzahl() { return ANZAHL_VON(MESSEN); }
static void messen_text(int i, const char **a, const char **b) { *a = MESSEN[i].titel; *b = "Messen"; }
static void messen_oeffnen(int i, lv_event_cb_t z) { messen_stapel.current = i; show_lernkarten(messen_stapel, z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle OSZI_QUELLE   = { grund_anzahl, grund_text, grund_oeffnen };
extern const ListenQuelle MESSEN_QUELLE = { messen_anzahl, messen_text, messen_oeffnen };
