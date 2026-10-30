// ============================================================
// BILDER NACH NAMEN SUCHEN
//
// Automatisch erzeugt von SD_Version/Werkzeuge/aus_altem_projekt.py.
// Kommt eine neue bilder_*.cpp dazu, hier ihre Tabelle eintragen.
// ============================================================

#include <string.h>
#include "bilder.h"

extern const BildEintrag BILDER_SCHALTUNG[];
extern const int ANZAHL_BILDER_SCHALTUNG;
extern const BildEintrag BILDER_OPV[];
extern const int ANZAHL_BILDER_OPV;
extern const BildEintrag BILDER_MOSFET[];
extern const int ANZAHL_BILDER_MOSFET;
extern const BildEintrag BILDER_OSZI[];
extern const int ANZAHL_BILDER_OSZI;
extern const BildEintrag BILDER_INFORMATIK[];
extern const int ANZAHL_BILDER_INFORMATIK;
extern const BildEintrag BILDER_MIKRO[];
extern const int ANZAHL_BILDER_MIKRO;

struct Tabelle
{
    const BildEintrag *eintraege;
    const int         *anzahl;
};

static const Tabelle TABELLEN[] =
{
    { BILDER_SCHALTUNG, &ANZAHL_BILDER_SCHALTUNG },
    { BILDER_OPV, &ANZAHL_BILDER_OPV },
    { BILDER_MOSFET, &ANZAHL_BILDER_MOSFET },
    { BILDER_OSZI, &ANZAHL_BILDER_OSZI },
    { BILDER_INFORMATIK, &ANZAHL_BILDER_INFORMATIK },
    { BILDER_MIKRO, &ANZAHL_BILDER_MIKRO },
};

BildFunktion bild_suchen(const char *name)
{
    if (name == nullptr) return nullptr;
    for (const Tabelle &t : TABELLEN)
    {
        for (int i = 0; i < *t.anzahl; i++)
        {
            if (strcmp(t.eintraege[i].name, name) == 0) return t.eintraege[i].funktion;
        }
    }
    return nullptr;
}
