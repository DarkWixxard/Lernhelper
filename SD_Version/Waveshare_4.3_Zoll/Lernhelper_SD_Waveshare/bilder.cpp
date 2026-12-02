// ============================================================
// BILDER NACH NAMEN SUCHEN
//
// Kommt eine neue bilder_*.cpp dazu, hier ihre Tabelle eintragen.
// ============================================================

#include <string.h>
#include "bilder.h"

extern const BildEintrag BILDER_MECHATRONIK[];
extern const int ANZAHL_BILDER_MECHATRONIK;

struct Tabelle
{
    const BildEintrag *eintraege;
    const int         *anzahl;
};

static const Tabelle TABELLEN[] =
{
    { BILDER_MECHATRONIK, &ANZAHL_BILDER_MECHATRONIK },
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
