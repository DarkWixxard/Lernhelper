// ============================================================
// BILDER
//
// Die Bilder (Schaltpläne, Oszi-Kurven, Netzwerke ...) sind
// Zeichenfunktionen im Programm. Die Textdateien auf der SD-Karte
// rufen sie über ihren Namen auf, z. B. "bild: opv.b_invertierend".
//
// Die Funktionen stehen in bilder_*.cpp, die Suche in bilder.cpp.
// ============================================================

#pragma once

#include "screens.h"
#include "zeichnen.h"

typedef void (*BildFunktion)(lv_obj_t *f);

struct BildEintrag
{
    const char  *name;
    BildFunktion funktion;
};

// Sucht ein Bild nach Namen. nullptr = gibt es nicht.
BildFunktion bild_suchen(const char *name);
