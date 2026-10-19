// ============================================================
// ELEKTROTECHNIK (Untermenü)
//
//   +--------------------------------+
//   | <       ELEKTROTECHNIK         |
//   |   +------------------------+   |
//   |   |     BAUTEILE (44)      |   |
//   |   +------------------------+   |
//   |   |     BAUTEIL-QUIZ       |   |
//   |   +------------------------+   |
//   |   |  SCHNITTSTELLEN (23)   |   |
//   |   +------------------------+   |
//   |   |   SCHALTUNGEN (18)     |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// Die Bereiche stehen in eigenen Dateien:
//   bauteile.cpp        Schaltzeichen mit Formel und Erklärung, Quiz
//   schnittstellen.cpp  USB, UART, I2C, SPI, CAN, ...
//   schaltungen.cpp     Übungsschaltungen mit Aufgabe und Lösung
//
// Die Lupe oben rechts öffnet eine Suchliste über alle drei.
// ============================================================

#include <stdio.h>
#include "screens.h"


// In bauteile.cpp, schnittstellen.cpp und schaltungen.cpp
void bauteile_fortschritt_zuruecksetzen();
void schnittstellen_fortschritt_zuruecksetzen();
void schaltungen_fortschritt_zuruecksetzen();
extern const ListenQuelle BAUTEILE_QUELLE;
extern const ListenQuelle SCHNITTSTELLEN_QUELLE;
extern const ListenQuelle SCHALTUNGEN_QUELLE;


// Suchliste über alle drei Bereiche. Die Quellen werden erst beim
// Öffnen eingetragen, weil sie in anderen Dateien stehen.
static ListenQuelle elektro_quellen[3];

static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

static Liste elektro_liste = { "ELEKTRO", elektro_quellen, 3, back_to_elektro, "", 0 };

static void suche_clicked(lv_event_t *event)
{
    elektro_quellen[0] = BAUTEILE_QUELLE;
    elektro_quellen[1] = SCHNITTSTELLEN_QUELLE;
    elektro_quellen[2] = SCHALTUNGEN_QUELLE;
    show_liste(elektro_liste);
}


static void bauteile_clicked(lv_event_t *event)       { show_bauteile(); }
static void quiz_clicked(lv_event_t *event)           { show_bauteil_quiz(); }
static void schnittstellen_clicked(lv_event_t *event) { show_schnittstellen(); }
static void schaltungen_clicked(lv_event_t *event)    { show_schaltungen(); }


void show_elektrotechnik()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("ELEKTROTECHNIK");

    // lv_label_set_text kopiert den Text, deshalb reichen
    // kurzlebige Puffer für die Beschriftung mit Anzahl.
    char text[3][40];
    snprintf(text[0], sizeof(text[0]), "BAUTEILE (%d)", anzahl_bauteile());
    snprintf(text[1], sizeof(text[1]), "SCHNITTSTELLEN (%d)", anzahl_schnittstellen());
    snprintf(text[2], sizeof(text[2]), "SCHALTUNGEN (%d)", anzahl_schaltungen());

    const MenuEintrag eintraege[] =
    {
        { text[0], bauteile_clicked },
        { "BAUTEIL-QUIZ", quiz_clicked },
        { text[1], schnittstellen_clicked },
        { text[2], schaltungen_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


void elektro_fortschritt_zuruecksetzen()
{
    bauteile_fortschritt_zuruecksetzen();
    schnittstellen_fortschritt_zuruecksetzen();
    schaltungen_fortschritt_zuruecksetzen();
}
