// ============================================================
// MIKROCONTROLLER
//
// Untermenü mit vier Bereichen:
//
//   +--------------------------------+
//   | <      MIKROCONTROLLER     [Q]  |
//   |   +------------------------+   |
//   |   |    GRUNDLAGEN (25)     |   |
//   |   +------------------------+   |
//   |   |      ARDUINO (30)      |   |
//   |   +------------------------+   |
//   |   |       ESP32 (30)       |   |
//   |   +------------------------+   |
//   |   |   RASPBERRY PI (30)    |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// Alle Bereiche sind Lernkarten mit Titel, optional einem Bild
// (280 x 110 Punkte), Code-Kasten, Text und Lösung zum Aufdecken
// (lernkarten.cpp). Die Lupe öffnet eine Suchliste über alles.
// ============================================================

#include <stdio.h>
#include "screens.h"
#include "zeichnen.h"

static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }


// ------------------------------------------------------------
// Bilder
// ------------------------------------------------------------

// INHALT-BILDER-ANFANG
// LED an einem Pin mit Vorwiderstand
static void b_led(lv_obj_t *f)
{
    rechteck(f, 20, 30, 60, 50);
    beschriftung(f, "µC", 38, 46);
    linie(f, { P(80, 40), P(110, 40) });
    beschriftung(f, "Pin", 84, 20);
    bt_widerstand(f, 130, 40, false, "220 Ω");
    linie(f, { P(150, 40), P(190, 40) });
    bt_led(f, 190, 60, NACH_UNTEN, nullptr);
    bt_masse(f, 190, 80);
}
// INHALT-BILDER-ENDE

// Bilder für ESP32 und Raspberry Pi
// INHALT-BILDER2-ANFANG
// INHALT-BILDER2-ENDE


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------
//
// Titel, Bild, Code, Text, Lösung

static const Thema GRUNDLAGEN[] =
{
// INHALT-GRUNDLAGEN-ANFANG
    {
        "Was ist ein µC?", b_led, nullptr,
        "Ein Mikrocontroller ist ein kleiner Computer auf einem Chip.",
        nullptr
    },
// INHALT-GRUNDLAGEN-ENDE
};

static const Thema ARDUINO[] =
{
// INHALT-ARDUINO-ANFANG
    {
        "Blink", nullptr,
        "void setup() {\n"
        "  pinMode(13, OUTPUT);\n"
        "}",
        "Das erste Programm: eine LED blinkt.",
        nullptr
    },
// INHALT-ARDUINO-ENDE
};

static const Thema ESP32[] =
{
// INHALT-ESP32-ANFANG
    {
        "Was ist der ESP32?", nullptr, nullptr,
        "Ein Mikrocontroller mit WLAN und Bluetooth.",
        nullptr
    },
// INHALT-ESP32-ENDE
};

static const Thema RASPI[] =
{
// INHALT-RASPI-ANFANG
    {
        "Was ist ein Raspi?", nullptr, nullptr,
        "Ein kleiner Computer mit Linux.",
        nullptr
    },
// INHALT-RASPI-ENDE
};


// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

static const char *const AUFDECKEN = "Tippen für die Lösung";

static Lernstapel stapel[] =
{
    { "GRUNDLAGEN",   ANZAHL_VON(GRUNDLAGEN), nullptr, nullptr, 0, AUFDECKEN, 0, GRUNDLAGEN },
    { "ARDUINO",      ANZAHL_VON(ARDUINO),    nullptr, nullptr, 0, AUFDECKEN, 0, ARDUINO },
    { "ESP32",        ANZAHL_VON(ESP32),      nullptr, nullptr, 0, AUFDECKEN, 0, ESP32 },
    { "RASPBERRY PI", ANZAHL_VON(RASPI),      nullptr, nullptr, 0, AUFDECKEN, 0, RASPI },
};

// Kurzer Name des Bereichs rechts in der Suchliste
static const char *const KURZ[] = { "Grundlagen", "Arduino", "ESP32", "Raspberry Pi" };

constexpr int BEREICHE = ANZAHL_VON(stapel);

static void back_to_mikro(lv_event_t *event) { show_mikrocontroller(); }

// Alle Buttons teilen sich diese Funktion, die Nummer sagt welcher
static void bereich_clicked(lv_event_t *event)
{
    show_lernkarten(stapel[menu_nummer(event)], back_to_mikro);
}


// ------------------------------------------------------------
// Suchliste über alle Bereiche
// ------------------------------------------------------------
//
// Eine ListenQuelle bekommt nur die Nummer des Eintrags, nicht den
// Bereich. Das "template" erzeugt deshalb für jeden Bereich N eigene
// Funktionen (der Compiler schreibt sie viermal hin).

template <int N> static int  q_anzahl() { return stapel[N].anzahl; }
template <int N> static void q_text(int i, const char **a, const char **b)
{
    *a = stapel[N].themen[i].titel;
    *b = KURZ[N];
}
template <int N> static void q_oeffnen(int i, lv_event_cb_t z)
{
    stapel[N].current = i;
    show_lernkarten(stapel[N], z);
}

#define QUELLE(N) { q_anzahl<N>, q_text<N>, q_oeffnen<N> }

static const ListenQuelle QUELLEN[] =
{
    QUELLE(0), QUELLE(1), QUELLE(2), QUELLE(3),
};
static_assert(ANZAHL_VON(QUELLEN) == BEREICHE, "Für jeden Bereich eine Quelle");

static Liste mikro_liste = { "µC", QUELLEN, ANZAHL_VON(QUELLEN),
                                  back_to_mikro, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(mikro_liste); }


void show_mikrocontroller()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("µCONTROLLER");

    // lv_label_set_text kopiert den Text, kurzlebige Puffer reichen
    char text[BEREICHE][40];
    MenuEintrag eintraege[BEREICHE];
    for (int i = 0; i < BEREICHE; i++)
    {
        snprintf(text[i], sizeof(text[i]), "%s (%d)", stapel[i].titel, stapel[i].anzahl);
        eintraege[i] = MenuEintrag{ text[i], bereich_clicked };
    }
    create_menu_buttons(screen, eintraege, BEREICHE);
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void mikro_fortschritt_zuruecksetzen()
{
    for (int i = 0; i < BEREICHE; i++)
    {
        stapel[i].current = 0;
    }
}

int anzahl_mikrocontroller()
{
    int summe = 0;
    for (int i = 0; i < BEREICHE; i++)
    {
        summe += stapel[i].anzahl;
    }
    return summe;
}
