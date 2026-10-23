// ============================================================
// ELEKTROTECHNIK: MOSFET
//
// Lernkarten mit Schaltplan, Erklärung und oft einer Aufgabe.
// Antippen deckt die Lösung auf (lernkarten.cpp).
//
//   +--------------------------------+
//   | <  Low-Side-Schalter           |
//   |        (Schaltplan)            |
//   |  Text ...                      |
//   |  Tippen für die Lösung         |
//   | [< Zurück]   3 / 20 [Weiter >] |
//   +--------------------------------+
//
// Jede Karte hat eine eigene Zeichenfunktion (oder nullptr).
// Die Fläche ist BILD_W x BILD_H = 280 x 110 Punkte groß.
// Bauteile und MOSFET: siehe zeichnen.h.
// ============================================================

#include "screens.h"
#include "zeichnen.h"

static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }


// ------------------------------------------------------------
// Bilder
// ------------------------------------------------------------

// INHALT-BILDER-ANFANG
static void b_symbol(lv_obj_t *f)
{
    bt_mosfet(f, 140, 55, false, false, nullptr);
    beschriftung(f, "G", 104, 36);
    beschriftung(f, "D", 156, 26);
    beschriftung(f, "S", 156, 68);
}
// INHALT-BILDER-ENDE


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------

// Titel, Bild, Code, Text, Lösung
static const Thema THEMEN[] =
{
// INHALT-THEMEN-ANFANG
    {
        "Was ist ein MOSFET?", b_symbol, nullptr,
        "Ein MOSFET ist ein Transistor, der über die Spannung am "
        "Gate (G) schaltet. Zwischen Drain (D) und Source (S) "
        "fließt dann der Strom.",
        nullptr
    },
// INHALT-THEMEN-ENDE
};

static constexpr int ANZAHL = ANZAHL_VON(THEMEN);


// ------------------------------------------------------------
// Seite
// ------------------------------------------------------------

static Lernstapel stapel = { "MOSFET", ANZAHL, nullptr, nullptr, 0,
                             "Tippen für die Lösung", 0, THEMEN };

static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

void show_mosfet()
{
    show_lernkarten(stapel, back_to_elektro);
}

void mosfet_fortschritt_zuruecksetzen() { stapel.current = 0; }

int anzahl_mosfet() { return ANZAHL; }


// Für die Suchliste (elektrotechnik.cpp)
static int  liste_anzahl() { return ANZAHL; }
static void liste_text(int i, const char **a, const char **b) { *a = THEMEN[i].titel; *b = "MOSFET"; }
static void liste_oeffnen(int i, lv_event_cb_t z) { stapel.current = i; show_lernkarten(stapel, z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle MOSFET_QUELLE = { liste_anzahl, liste_text, liste_oeffnen };
