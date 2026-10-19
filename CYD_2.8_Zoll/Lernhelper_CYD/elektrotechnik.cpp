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
// ============================================================

#include <stdio.h>
#include "screens.h"


// In bauteile.cpp, schnittstellen.cpp und schaltungen.cpp
void bauteile_fortschritt_zuruecksetzen();
void schnittstellen_fortschritt_zuruecksetzen();
void schaltungen_fortschritt_zuruecksetzen();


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

    show_screen(screen);
}


void elektro_fortschritt_zuruecksetzen()
{
    bauteile_fortschritt_zuruecksetzen();
    schnittstellen_fortschritt_zuruecksetzen();
    schaltungen_fortschritt_zuruecksetzen();
}
