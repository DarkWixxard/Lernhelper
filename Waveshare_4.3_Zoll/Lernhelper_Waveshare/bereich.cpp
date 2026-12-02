// ============================================================
// BEREICH (Untermenü)
//
// Ein Bereich ist ein Knopf im Hauptmenü, z. B. Maschinenelemente.
// Er öffnet ein Untermenü mit einem Knopf pro Stapel:
//
//   +--------------------------------+
//   | <    MASCHINENELEMENTE     [Q] |
//   |   +------------------------+   |
//   |   | ACHSEN UND WELLEN (24) |   |
//   |   +------------------------+   |
//   |   |     FRAGEN (20)        |   |
//   |   +------------------------+   |
//   |   |        QUIZ            |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// Die Inhalte (welche Bereiche, welche Stapel, alle Karten) stehen
// in inhalt.cpp. Diese Datei ist nur die Bedienung und muss sich
// nicht ändern, wenn neue Themen dazukommen.
// ============================================================

#include <stdio.h>
#include <string.h>
#include "screens.h"


static int aktuell = 0;   // welcher Bereich gerade offen ist

static void back_to_bereich(lv_event_t *event) { show_bereich(aktuell); }


// ------------------------------------------------------------
// Quiz zu Karteikarten
// ------------------------------------------------------------
//
// Frage: Vorderseite einer Karte, Antwort: Rückseite. Die drei
// falschen Antworten sind Rückseiten anderer Karten im Stapel.

static const Stapel *quiz_stapel = nullptr;

static void quiz_frage(lv_obj_t *flaeche, int i)
{
    lv_obj_t *label = lv_label_create(flaeche);
    const char *frage = quiz_stapel->karten[i].vorne;
    lv_label_set_text(label, frage);
    // Kurze Fragen (z. B. Abkürzungen) groß, lange Fragen normal
    lv_obj_set_style_text_font(label, strlen(frage) <= 20 ? FONT_GROSS : FONT_NORMAL, 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(label, lv_pct(100));
    lv_obj_center(label);
}

static const char *quiz_antwort(int i)
{
    return quiz_stapel->karten[i].hinten;
}


// ------------------------------------------------------------
// Einen Eintrag öffnen
// ------------------------------------------------------------

static void oeffnen(const BereichEintrag &e, int karte, lv_event_cb_t zurueck)
{
    switch (e.art)
    {
        case E_LERNKARTEN:
            if (karte >= 0) e.lern->current = karte;
            show_lernkarten(*e.lern, zurueck);
            break;

        case E_KARTEIKARTEN:
            if (karte >= 0) show_karten_bei(*e.stapel, karte, zurueck);
            else            show_karten(*e.stapel, zurueck);
            break;

        case E_QUIZ:
            quiz_stapel = e.stapel;
            e.quiz->anzahl       = e.stapel->anzahl;
            e.quiz->frage_zeigen = quiz_frage;
            e.quiz->antwort      = quiz_antwort;
            show_auswahl_quiz(*e.quiz, zurueck);
            break;
    }
}

static int karten_in(const BereichEintrag &e)
{
    switch (e.art)
    {
        case E_LERNKARTEN:   return e.lern->anzahl;
        case E_KARTEIKARTEN: return e.stapel->anzahl;
        default:             return 0;   // Quiz: keine eigenen Karten
    }
}

static void eintrag_clicked(lv_event_t *event)
{
    oeffnen(BEREICHE[aktuell].eintraege[menu_nummer(event)], -1, back_to_bereich);
}


// ------------------------------------------------------------
// Suchliste über alle Karten des Bereichs
// ------------------------------------------------------------
//
// Eine einzige Quelle: Nummer i zählt durch alle Stapel des
// Bereichs hintereinander (Quiz-Einträge haben keine Karten).

static bool finden(int i, const BereichEintrag **e, int *karte)
{
    const Bereich &b = BEREICHE[aktuell];
    for (int k = 0; k < b.anzahl; k++)
    {
        int n = karten_in(b.eintraege[k]);
        if (i < n)
        {
            *e = &b.eintraege[k];
            *karte = i;
            return true;
        }
        i -= n;
    }
    return false;
}

static int q_anzahl() { return bereich_anzahl_karten(aktuell); }

static void q_text(int i, const char **links, const char **rechts)
{
    const BereichEintrag *e;
    int karte;
    *links = "";
    *rechts = "";
    if (!finden(i, &e, &karte)) return;

    *links  = (e->art == E_LERNKARTEN) ? e->lern->themen[karte].titel
                                       : e->stapel->karten[karte].vorne;
    *rechts = e->kurz;
}

static void q_oeffnen(int i, lv_event_cb_t zurueck)
{
    const BereichEintrag *e;
    int karte;
    if (finden(i, &e, &karte)) oeffnen(*e, karte, zurueck);
}

static const ListenQuelle QUELLE[] = { { q_anzahl, q_text, q_oeffnen } };

static Liste such_liste = { "", QUELLE, 1, back_to_bereich, "", 0 };
static int   such_bereich = -1;   // für welchen Bereich die Suche zuletzt galt

static void suche_clicked(lv_event_t *event)
{
    // Anderer Bereich als beim letzten Mal: Suche leeren
    if (such_bereich != aktuell)
    {
        such_bereich = aktuell;
        such_liste.suche[0] = '\0';
        such_liste.seite = 0;
    }
    such_liste.titel = BEREICHE[aktuell].titel;
    show_liste(such_liste);
}


// ------------------------------------------------------------
// Untermenü
// ------------------------------------------------------------

constexpr int MAX_EINTRAEGE = 24;

void show_bereich(int nummer)
{
    if (nummer < 0 || nummer >= ANZAHL_BEREICHE) nummer = 0;
    aktuell = nummer;
    const Bereich &b = BEREICHE[nummer];

    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page(b.titel);

    // lv_label_set_text kopiert den Text, kurzlebige Puffer reichen
    static char text[MAX_EINTRAEGE][48];
    MenuEintrag eintraege[MAX_EINTRAEGE];
    int anzahl = b.anzahl < MAX_EINTRAEGE ? b.anzahl : MAX_EINTRAEGE;
    for (int i = 0; i < anzahl; i++)
    {
        const BereichEintrag &e = b.eintraege[i];
        if (e.art == E_QUIZ) snprintf(text[i], sizeof(text[i]), "%s", e.knopf);
        else                 snprintf(text[i], sizeof(text[i]), "%s (%d)", e.knopf, karten_in(e));
        eintraege[i] = MenuEintrag{ text[i], eintrag_clicked };
    }
    create_menu_buttons(screen, eintraege, anzahl);
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void bereiche_fortschritt_zuruecksetzen()
{
    for (int i = 0; i < ANZAHL_BEREICHE; i++)
    {
        for (int k = 0; k < BEREICHE[i].anzahl; k++)
        {
            const BereichEintrag &e = BEREICHE[i].eintraege[k];
            if (e.art == E_LERNKARTEN)   e.lern->current = 0;
            if (e.art == E_KARTEIKARTEN) stapel_zuruecksetzen(*e.stapel);
        }
    }
}

void bereiche_gewusst_loeschen()
{
    for (int i = 0; i < ANZAHL_BEREICHE; i++)
    {
        for (int k = 0; k < BEREICHE[i].anzahl; k++)
        {
            const BereichEintrag &e = BEREICHE[i].eintraege[k];
            if (e.art == E_KARTEIKARTEN) stapel_gewusst_loeschen(*e.stapel);
        }
    }
}

int bereiche_anzahl_gewusst()
{
    int summe = 0;
    for (int i = 0; i < ANZAHL_BEREICHE; i++)
    {
        for (int k = 0; k < BEREICHE[i].anzahl; k++)
        {
            const BereichEintrag &e = BEREICHE[i].eintraege[k];
            if (e.art == E_KARTEIKARTEN) summe += stapel_anzahl_gewusst(*e.stapel);
        }
    }
    return summe;
}

int bereich_anzahl_karten(int nummer)
{
    int summe = 0;
    for (int k = 0; k < BEREICHE[nummer].anzahl; k++)
    {
        summe += karten_in(BEREICHE[nummer].eintraege[k]);
    }
    return summe;
}
