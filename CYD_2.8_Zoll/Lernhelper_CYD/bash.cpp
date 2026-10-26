// ============================================================
// BASH
//
// Untermenü mit drei Bereichen, aufgebaut wie Python:
//
//   +--------------------------------+
//   | <            BASH         [Q]  |
//   |   +------------------------+   |
//   |   |     BEFEHLE (120)      |   |
//   |   +------------------------+   |
//   |   |     SKRIPTE (40)       |   |
//   |   +------------------------+   |
//   |   |       QUIZ (30)        |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// BEFEHLE: Karteikarten, vorne der Befehl, hinten was er tut
// SKRIPTE: Lernkarten mit Beispiel und Erklärung
// QUIZ:    Was gibt das aus? Antippen zeigt die Lösung.
//
// Code steht in der Code-Schrift (lerncode). Eine Code-Zeile darf
// höchstens 32 Zeichen lang sein, sonst wird sie auf dem CYD
// umgebrochen. Neue Befehle immer HINTEN anfügen: Gespeichert
// wird pro Karte nur ein Bit "gewusst", in der Reihenfolge der Liste.
// ============================================================

#include <stdio.h>
#include "screens.h"


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------

// { "Befehl", "was er tut" }
static const Karte BEFEHLE[] =
{
// INHALT-BEFEHLE-ANFANG
    { "ls -l",
      "zeigt die Dateien im Ordner mit Details" },
// INHALT-BEFEHLE-ENDE
};

// Titel, Bild (keins), Code, Text, Lösung
static const Thema SKRIPTE[] =
{
// INHALT-SKRIPTE-ANFANG
    {
        "Erstes Skript", nullptr,
        "#!/bin/bash\n"
        "echo \"Hallo Welt\"",
        "Die erste Zeile sagt, welches Programm das Skript "
        "ausführt.",
        nullptr
    },
// INHALT-SKRIPTE-ENDE
};

static const Thema QUIZ[] =
{
// INHALT-QUIZ-ANFANG
    {
        "Was gibt das aus?", nullptr,
        "x=5\n"
        "echo \"x ist $x\"",
        nullptr,
        "Ausgabe:\n"
        "x ist 5"
    },
// INHALT-QUIZ-ENDE
};


// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

static uint16_t befehle_reihenfolge[ANZAHL_VON(BEFEHLE)];
static uint8_t  befehle_gewusst[(ANZAHL_VON(BEFEHLE) + 7) / 8];

// Titel, Karten, Anzahl, Reihenfolge, Gewusst, Name im Flash,
// umkehrbar, Vorderseite als Code, dann Startwerte
static Stapel befehle_stapel = { "BEFEHLE", BEFEHLE, ANZAHL_VON(BEFEHLE),
                                 befehle_reihenfolge, befehle_gewusst, "g_bash",
                                 false, true, 0, false, false, false };

static Lernstapel skripte_stapel = { "SKRIPTE", ANZAHL_VON(SKRIPTE), nullptr,
                                     nullptr, 0, "Tippen für die Lösung", 0, SKRIPTE };
static Lernstapel quiz_stapel    = { "QUIZ", ANZAHL_VON(QUIZ), nullptr,
                                     nullptr, 0, "Tippen für die Lösung", 0, QUIZ };

static void back_to_bash(lv_event_t *event) { show_bash(); }

static void befehle_clicked(lv_event_t *event) { show_karten(befehle_stapel, back_to_bash); }
static void skripte_clicked(lv_event_t *event) { show_lernkarten(skripte_stapel, back_to_bash); }
static void quiz_clicked(lv_event_t *event)    { show_lernkarten(quiz_stapel, back_to_bash); }


// ------------------------------------------------------------
// Suchliste: Befehle, Skripte und Quiz
// ------------------------------------------------------------

static int  bef_anzahl() { return ANZAHL_VON(BEFEHLE); }
static void bef_text(int i, const char **a, const char **b) { *a = BEFEHLE[i].vorne; *b = BEFEHLE[i].hinten; }
static void bef_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(befehle_stapel, i, z); }

static int  skript_anzahl() { return ANZAHL_VON(SKRIPTE); }
static void skript_text(int i, const char **a, const char **b) { *a = SKRIPTE[i].titel; *b = "Skript"; }
static void skript_oeffnen(int i, lv_event_cb_t z)
{
    skripte_stapel.current = i;
    show_lernkarten(skripte_stapel, z);
}

// Beim Quiz steht in der Liste die erste Zeile des Codes.
// Die Liste benutzt den Text sofort, ein Puffer reicht also.
static int  quiz_anzahl() { return ANZAHL_VON(QUIZ); }
static void quiz_text(int i, const char **a, const char **b)
{
    static char zeile[48];
    const char *code = QUIZ[i].code;
    int n = 0;
    while (code[n] != '\0' && code[n] != '\n' && n < (int)sizeof(zeile) - 1)
    {
        zeile[n] = code[n];
        n++;
    }
    zeile[n] = '\0';
    *a = zeile;
    *b = "Quiz";
}
static void quiz_oeffnen(int i, lv_event_cb_t z)
{
    quiz_stapel.current = i;
    show_lernkarten(quiz_stapel, z);
}

static const ListenQuelle BASH_QUELLEN[] =
{
    { bef_anzahl,    bef_text,    bef_oeffnen },
    { skript_anzahl, skript_text, skript_oeffnen },
    { quiz_anzahl,   quiz_text,   quiz_oeffnen },
};

static Liste bash_liste = { "BASH", BASH_QUELLEN, ANZAHL_VON(BASH_QUELLEN),
                            back_to_bash, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(bash_liste); }


void show_bash()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("BASH");

    char text[3][32];
    snprintf(text[0], sizeof(text[0]), "BEFEHLE (%d)", ANZAHL_VON(BEFEHLE));
    snprintf(text[1], sizeof(text[1]), "SKRIPTE (%d)", ANZAHL_VON(SKRIPTE));
    snprintf(text[2], sizeof(text[2]), "QUIZ (%d)", ANZAHL_VON(QUIZ));

    const MenuEintrag eintraege[] =
    {
        { text[0], befehle_clicked },
        { text[1], skripte_clicked },
        { text[2], quiz_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void bash_fortschritt_zuruecksetzen()
{
    stapel_zuruecksetzen(befehle_stapel);
    skripte_stapel.current = 0;
    quiz_stapel.current    = 0;
}

void bash_gewusst_loeschen()
{
    stapel_gewusst_loeschen(befehle_stapel);
}

int bash_anzahl_gewusst()
{
    return stapel_anzahl_gewusst(befehle_stapel);
}

int anzahl_bash()
{
    return ANZAHL_VON(BEFEHLE) + ANZAHL_VON(SKRIPTE) + ANZAHL_VON(QUIZ);
}
