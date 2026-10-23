// ============================================================
// ENGLISCH
//
// Untermenü mit vier Bereichen, aufgebaut wie Spanisch:
//
//   +--------------------------------+
//   | <          ENGLISCH       [Q]  |
//   |   +------------------------+   |
//   |   |    VOKABELN (700)      |   |
//   |   +------------------------+   |
//   |   |    SÄTZE (180)         |   |
//   |   +------------------------+   |
//   |   |    GRAMMATIK (35)      |   |
//   |   +------------------------+   |
//   |   |    VOKABEL-QUIZ        |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// Vokabeln und Sätze sind Karteikarten: Die Karte zeigt das
// Englische, Antippen deckt das Deutsche auf (karten.cpp).
// Das Vokabel-Quiz zeigt ein Wort und vier Übersetzungen zur
// Auswahl (auswahl.cpp). Die Lupe oben rechts öffnet eine
// Suchliste mit allen Vokabeln, Sätzen und Grammatik-Themen.
//
// Neue Karten immer HINTEN anfügen: Gespeichert wird pro Karte
// nur ein Bit "gewusst", in der Reihenfolge der Liste.
// ============================================================

#include <stdio.h>
#include "screens.h"


// ------------------------------------------------------------
// Inhalte: Vokabeln
// ------------------------------------------------------------
//
// { "Englisch", "Deutsch" }

static const Karte VOKABELN[] =
{
// INHALT-VOKABELN-ANFANG
    { "hello", "hallo" },
    { "thank you", "danke" },
// INHALT-VOKABELN-ENDE
};


// ------------------------------------------------------------
// Inhalte: Sätze
// ------------------------------------------------------------
//
// Jeder Satz sollte auf der Karte höchstens 2 Zeilen lang sein.

static const Karte SAETZE[] =
{
// INHALT-SAETZE-ANFANG
    { "How are you?", "Wie geht es dir?" },
// INHALT-SAETZE-ENDE
};


// ------------------------------------------------------------
// Inhalte: Grammatik
// ------------------------------------------------------------
//
// Jedes Thema hat einen kurzen Titel (er steht oben in der
// Titelzeile) und einen Text. "\n" beginnt eine neue Zeile.

struct Grammatik
{
    const char *titel;
    const char *text;
};

static const Grammatik GRAMMATIK[] =
{
// INHALT-GRAMMATIK-ANFANG
    {
        "to be",
        "I am = ich bin\n"
        "you are = du bist"
    },
// INHALT-GRAMMATIK-ENDE
};


// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

// Platz für die Reihenfolge der Karten (für das Mischen) und
// für die Gewusst-Markierungen (1 Bit pro Karte)
static uint16_t vokabel_reihenfolge[ANZAHL_VON(VOKABELN)];
static uint16_t satz_reihenfolge[ANZAHL_VON(SAETZE)];
static uint8_t  vokabel_gewusst[(ANZAHL_VON(VOKABELN) + 7) / 8];
static uint8_t  satz_gewusst[(ANZAHL_VON(SAETZE) + 7) / 8];

// Titel, Karten, Anzahl, Reihenfolge, Gewusst, Name im Flash,
// umkehrbar, Vorderseite als Code, dann Startwerte
static Stapel vokabel_stapel = { "VOKABELN", VOKABELN, ANZAHL_VON(VOKABELN),
                                 vokabel_reihenfolge, vokabel_gewusst, "g_en_vok",
                                 true, false, 0, false, false, false };
static Stapel satz_stapel    = { "SÄTZE", SAETZE, ANZAHL_VON(SAETZE),
                                 satz_reihenfolge, satz_gewusst, "g_en_saetze",
                                 true, false, 0, false, false, false };


// Vokabel-Quiz: Frage ist das Wort, Antworten sind Übersetzungen.
// "Zuerst Deutsch" dreht das um.
static void vokabel_frage(lv_obj_t *bereich, int i)
{
    lv_obj_t *label = lv_label_create(bereich);
    lv_label_set_text(label, einstellungen.deutsch_zuerst ? VOKABELN[i].hinten : VOKABELN[i].vorne);
    lv_obj_set_style_text_font(label, FONT_GROSS, 0);
    lv_obj_center(label);
}

static const char *vokabel_antwort(int i)
{
    return einstellungen.deutsch_zuerst ? VOKABELN[i].vorne : VOKABELN[i].hinten;
}

static AuswahlQuiz vokabel_quiz = { "VOKABEL-QUIZ", ANZAHL_VON(VOKABELN),
                                    vokabel_frage, vokabel_antwort, 0, 0 };

static Lernkarte grammatik_karte(int i)
{
    return Lernkarte{ GRAMMATIK[i].titel, nullptr, GRAMMATIK[i].text, nullptr };
}

static Lernstapel grammatik_stapel = { "GRAMMATIK", ANZAHL_VON(GRAMMATIK), grammatik_karte,
                                       nullptr, 0, nullptr, 0, nullptr };


// ------------------------------------------------------------
// Suchliste: Vokabeln, Sätze und Grammatik
// ------------------------------------------------------------

static int  vok_anzahl() { return ANZAHL_VON(VOKABELN); }
static void vok_text(int i, const char **a, const char **b) { *a = VOKABELN[i].vorne; *b = VOKABELN[i].hinten; }
static void vok_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(vokabel_stapel, i, z); }

static int  satz_anzahl() { return ANZAHL_VON(SAETZE); }
static void satz_text(int i, const char **a, const char **b) { *a = SAETZE[i].vorne; *b = SAETZE[i].hinten; }
static void satz_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(satz_stapel, i, z); }

static int  gram_anzahl() { return ANZAHL_VON(GRAMMATIK); }
static void gram_text(int i, const char **a, const char **b) { *a = GRAMMATIK[i].titel; *b = "Grammatik"; }
static void gram_oeffnen(int i, lv_event_cb_t z)
{
    grammatik_stapel.current = i;
    show_lernkarten(grammatik_stapel, z);
}

static const ListenQuelle ENGLISCH_QUELLEN[] =
{
    { vok_anzahl,  vok_text,  vok_oeffnen },
    { satz_anzahl, satz_text, satz_oeffnen },
    { gram_anzahl, gram_text, gram_oeffnen },
};


// Zurück-Button der Unterseiten: zurück ins Englisch-Menü
static void back_to_englisch(lv_event_t *event) { show_englisch(); }

static void vokabeln_clicked(lv_event_t *event)  { show_karten(vokabel_stapel, back_to_englisch); }
static void saetze_clicked(lv_event_t *event)    { show_karten(satz_stapel, back_to_englisch); }
static void grammatik_clicked(lv_event_t *event) { show_lernkarten(grammatik_stapel, back_to_englisch); }
static Liste englisch_liste = { "ENGLISCH", ENGLISCH_QUELLEN, ANZAHL_VON(ENGLISCH_QUELLEN),
                                back_to_englisch, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(englisch_liste); }

static void quiz_clicked(lv_event_t *event)
{
    // Jedes Öffnen beginnt eine neue Runde
    vokabel_quiz.richtige = 0;
    vokabel_quiz.gestellt = 0;
    show_auswahl_quiz(vokabel_quiz, back_to_englisch);
}


void show_englisch()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("ENGLISCH");

    // lv_label_set_text kopiert den Text, deshalb reichen
    // kurzlebige Puffer für die Beschriftung mit Anzahl.
    char text[3][32];
    snprintf(text[0], sizeof(text[0]), "VOKABELN (%d)", ANZAHL_VON(VOKABELN));
    snprintf(text[1], sizeof(text[1]), "SÄTZE (%d)", ANZAHL_VON(SAETZE));
    snprintf(text[2], sizeof(text[2]), "GRAMMATIK (%d)", ANZAHL_VON(GRAMMATIK));

    const MenuEintrag eintraege[] =
    {
        { text[0], vokabeln_clicked },
        { text[1], saetze_clicked },
        { text[2], grammatik_clicked },
        { "VOKABEL-QUIZ", quiz_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void englisch_fortschritt_zuruecksetzen()
{
    // Beim nächsten Öffnen wird neu sortiert bzw. neu gemischt
    // und wieder bei Karte 1 begonnen.
    stapel_zuruecksetzen(vokabel_stapel);
    stapel_zuruecksetzen(satz_stapel);
    grammatik_stapel.current = 0;
}

void englisch_gewusst_loeschen()
{
    stapel_gewusst_loeschen(vokabel_stapel);
    stapel_gewusst_loeschen(satz_stapel);
}

int englisch_anzahl_gewusst()
{
    return stapel_anzahl_gewusst(vokabel_stapel) + stapel_anzahl_gewusst(satz_stapel);
}

int anzahl_englisch_vokabeln()  { return ANZAHL_VON(VOKABELN); }
int anzahl_englisch_saetze()    { return ANZAHL_VON(SAETZE); }
int anzahl_englisch_grammatik() { return ANZAHL_VON(GRAMMATIK); }
