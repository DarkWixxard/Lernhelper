// ============================================================
// ELEKTROTECHNIK: OPERATIONSVERSTÄRKER (OPV)
//
// Lernkarten mit Schaltplan, Erklärung und oft einer Aufgabe.
// Antippen deckt die Lösung auf (lernkarten.cpp).
//
//   +--------------------------------+
//   | <  Invertierender Verstärker   |
//   |        (Schaltplan)            |
//   |  Text ...                      |
//   |  Tippen für die Lösung         |
//   | [< Zurück]   3 / 20 [Weiter >] |
//   +--------------------------------+
//
// Jede Karte hat eine eigene Zeichenfunktion (oder nullptr).
// Die Fläche ist BILD_W x BILD_H = 280 x 110 Punkte groß.
// Bauteile und OPV-Dreieck: siehe zeichnen.h.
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
    bt_opv(f, 140, 55, true, nullptr);
    beschriftung(f, "U-", 80, 34);
    beschriftung(f, "U+", 80, 56);
    beschriftung(f, "Ua", 176, 36);
    linie(f, { P(100, 45), P(110, 45) });
    linie(f, { P(100, 65), P(110, 65) });
    linie(f, { P(170, 55), P(185, 55) });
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
        "Was ist ein OPV?", b_symbol, nullptr,
        "Ein Operationsverstärker hat zwei Eingänge (+ und -) und "
        "einen Ausgang. Er verstärkt den Unterschied zwischen den "
        "Eingängen sehr stark.",
        nullptr
    },
// INHALT-THEMEN-ENDE
};

static constexpr int ANZAHL = ANZAHL_VON(THEMEN);


// ------------------------------------------------------------
// Seite
// ------------------------------------------------------------

static Lernstapel stapel = { "OPV", ANZAHL, nullptr, nullptr, 0,
                             "Tippen für die Lösung", 0, THEMEN };

static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

void show_opv()
{
    show_lernkarten(stapel, back_to_elektro);
}

void opv_fortschritt_zuruecksetzen() { stapel.current = 0; }

int anzahl_opv() { return ANZAHL; }


// Für die Suchliste (elektrotechnik.cpp)
static int  liste_anzahl() { return ANZAHL; }
static void liste_text(int i, const char **a, const char **b) { *a = THEMEN[i].titel; *b = "OPV"; }
static void liste_oeffnen(int i, lv_event_cb_t z) { stapel.current = i; show_lernkarten(stapel, z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle OPV_QUELLE = { liste_anzahl, liste_text, liste_oeffnen };
