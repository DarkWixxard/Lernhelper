// ============================================================
// INFORMATIK
//
// Untermenü mit sieben Bereichen (die Liste kann man mit dem
// Finger nach oben schieben):
//
//   +--------------------------------+
//   | <         INFORMATIK      [Q]  |
//   |   +------------------------+   |
//   |   |   ZAHLENSYSTEME (20)   |   |
//   |   +------------------------+   |
//   |   |     REGISTER (12)      |   |
//   |   +------------------------+   |
//   |   |  NETZWERK-TOPOLOGIEN   |   |
//   |   +------------------------+   |
//   |   | IPV4, IPV6, MAC, GRUND-|   |
//   |   | LAGEN ...              |   |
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
// Stern: ein Switch in der Mitte, Rechner außen herum
static void b_stern(lv_obj_t *f)
{
    rechteck(f, 125, 43, 30, 24);
    beschriftung(f, "SW", 129, 46);
    const int x[] = { 50, 230, 50, 230 };
    const int y[] = { 20, 20, 90, 90 };
    for (int i = 0; i < 4; i++)
    {
        linie(f, { P(140, 55), P(x[i], y[i]) });
        kreis(f, x[i], y[i], 10);
    }
}
// INHALT-BILDER-ENDE


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------
//
// Titel, Bild, Code, Text, Lösung

static const Thema ZAHLEN[] =
{
// INHALT-ZAHLEN-ANFANG
    {
        "Zahlensysteme", nullptr,
        "dez  bin   hex\n"
        " 10  1010  A",
        "Dieselbe Zahl kann man verschieden schreiben.",
        nullptr
    },
// INHALT-ZAHLEN-ENDE
};

static const Thema REGISTER[] =
{
// INHALT-REGISTER-ANFANG
    {
        "Was ist ein Register?", nullptr, nullptr,
        "Ein Register ist ein sehr kleiner, sehr schneller Speicher "
        "direkt im Prozessor.",
        nullptr
    },
// INHALT-REGISTER-ENDE
};

static const Thema NETZWERK[] =
{
// INHALT-NETZWERK-ANFANG
    {
        "Stern-Topologie", b_stern, nullptr,
        "Alle Geräte hängen an einem Switch in der Mitte.",
        nullptr
    },
// INHALT-NETZWERK-ENDE
};

static const Thema IPV4[] =
{
// INHALT-IPV4-ANFANG
    {
        "IPv4-Adresse", nullptr,
        "192.168.1.20",
        "Eine IPv4-Adresse besteht aus 4 Zahlen von 0 bis 255.",
        nullptr
    },
// INHALT-IPV4-ENDE
};

static const Thema IPV6[] =
{
// INHALT-IPV6-ANFANG
    {
        "IPv6-Adresse", nullptr,
        "2001:db8::1",
        "Eine IPv6-Adresse ist 128 Bit lang.",
        nullptr
    },
// INHALT-IPV6-ENDE
};

static const Thema MAC[] =
{
// INHALT-MAC-ANFANG
    {
        "MAC-Adresse", nullptr,
        "3C:71:BF:12:34:56",
        "Die MAC-Adresse ist die Hardware-Adresse einer Netzwerkkarte.",
        nullptr
    },
// INHALT-MAC-ENDE
};

static const Thema GRUNDLAGEN[] =
{
// INHALT-GRUNDLAGEN-ANFANG
    {
        "Bit und Byte", nullptr, nullptr,
        "Ein Bit ist 0 oder 1. 8 Bit sind ein Byte.",
        nullptr
    },
// INHALT-GRUNDLAGEN-ENDE
};


// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

static const char *const AUFDECKEN = "Tippen für die Lösung";

static Lernstapel stapel[] =
{
    { "ZAHLENSYSTEME", ANZAHL_VON(ZAHLEN),     nullptr, nullptr, 0, AUFDECKEN, 0, ZAHLEN },
    { "REGISTER",      ANZAHL_VON(REGISTER),   nullptr, nullptr, 0, AUFDECKEN, 0, REGISTER },
    { "NETZWERK-TOPOLOGIEN", ANZAHL_VON(NETZWERK), nullptr, nullptr, 0, AUFDECKEN, 0, NETZWERK },
    { "IPV4-ADRESSEN", ANZAHL_VON(IPV4),       nullptr, nullptr, 0, AUFDECKEN, 0, IPV4 },
    { "IPV6-ADRESSEN", ANZAHL_VON(IPV6),       nullptr, nullptr, 0, AUFDECKEN, 0, IPV6 },
    { "MAC-ADRESSEN",  ANZAHL_VON(MAC),        nullptr, nullptr, 0, AUFDECKEN, 0, MAC },
    { "GRUNDLAGEN",    ANZAHL_VON(GRUNDLAGEN), nullptr, nullptr, 0, AUFDECKEN, 0, GRUNDLAGEN },
};

// Kurzer Name des Bereichs rechts in der Suchliste
static const char *const KURZ[] = { "Zahlen", "Register", "Netzwerk", "IPv4", "IPv6", "MAC", "Grundlagen" };

constexpr int BEREICHE = ANZAHL_VON(stapel);

static void back_to_informatik(lv_event_t *event) { show_informatik(); }

// Alle Buttons teilen sich diese Funktion, die Nummer sagt welcher
static void bereich_clicked(lv_event_t *event)
{
    show_lernkarten(stapel[menu_nummer(event)], back_to_informatik);
}


// ------------------------------------------------------------
// Suchliste über alle Bereiche
// ------------------------------------------------------------
//
// Eine ListenQuelle bekommt nur die Nummer des Eintrags, nicht den
// Bereich. Das "template" erzeugt deshalb für jeden Bereich N eigene
// Funktionen (der Compiler schreibt sie siebenmal hin).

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
    QUELLE(0), QUELLE(1), QUELLE(2), QUELLE(3), QUELLE(4), QUELLE(5), QUELLE(6),
};
static_assert(ANZAHL_VON(QUELLEN) == BEREICHE, "Für jeden Bereich eine Quelle");

static Liste informatik_liste = { "INFORMATIK", QUELLEN, ANZAHL_VON(QUELLEN),
                                  back_to_informatik, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(informatik_liste); }


void show_informatik()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("INFORMATIK");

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

void informatik_fortschritt_zuruecksetzen()
{
    for (int i = 0; i < BEREICHE; i++)
    {
        stapel[i].current = 0;
    }
}

int anzahl_informatik()
{
    int summe = 0;
    for (int i = 0; i < BEREICHE; i++)
    {
        summe += stapel[i].anzahl;
    }
    return summe;
}
