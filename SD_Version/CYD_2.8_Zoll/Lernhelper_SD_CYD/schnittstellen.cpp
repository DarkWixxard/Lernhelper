// ============================================================
// SCHNITTSTELLEN: BILDER
//
// Zeichnet das Bild einer Verbindung (UART, I2C, CAN, Funk ...).
// Die Texte stehen auf der SD-Karte, siehe schnittstellen.h.
// ============================================================

#include "schnittstellen.h"
#include "zeichnen.h"


// ------------------------------------------------------------
// Bilder zeichnen
// ------------------------------------------------------------

// Höhe der Bilder. Bei "Punkt" hängt sie von der Anzahl der Leitungen
// ab: Jede braucht 18 Punkte Platz, damit sich die Namen nicht
// überdecken.
constexpr int SST_BILD_H = 84;

// Text mittig über x
static void text_mitte(lv_obj_t *f, const char *text, int x, int y, uint32_t farbe = 0xFFFFFF)
{
    lv_obj_t *label = beschriftung(f, text, x, y, farbe);
    lv_obj_set_style_translate_x(label, lv_pct(-50), 0);
}


// Zwei Geräte, dazwischen bis zu 4 Leitungen
//
//    µC                       Modul
//  +-----+                  +-----+
//  | TX  |----------------->|  RX |
//  | RX  |<-----------------|  TX |
//  +-----+                  +-----+
static int anzahl_leitungen(const Schnittstelle &s)
{
    int anzahl = 0;
    while (anzahl < 4 && s.leitungen[anzahl].links != nullptr) anzahl++;
    return anzahl;
}

constexpr int PUNKT_OBEN = 19;    // Platz für die Gerätenamen

static int hoehe_punkt(const Schnittstelle &s)
{
    return PUNKT_OBEN + 18 * (anzahl_leitungen(s) + 1);
}

static void zeichne_punkt(lv_obj_t *f, int w, const Schnittstelle &s)
{
    constexpr int KASTEN_W = 62;
    constexpr int OBEN = PUNKT_OBEN;
    const int KASTEN_H = hoehe_punkt(s) - OBEN;

    text_mitte(f, s.geraet_links, KASTEN_W / 2, 0, COLOR_HIGHLIGHT);
    text_mitte(f, s.geraet_rechts, w - KASTEN_W / 2, 0, COLOR_HIGHLIGHT);
    rechteck(f, 0, OBEN, KASTEN_W, KASTEN_H);
    rechteck(f, w - KASTEN_W, OBEN, KASTEN_W, KASTEN_H);

    int anzahl = anzahl_leitungen(s);

    for (int i = 0; i < anzahl; i++)
    {
        const Leitung &l = s.leitungen[i];
        int16_t y = OBEN + KASTEN_H * (i + 1) / (anzahl + 1);
        Punkt links  = { (int16_t)KASTEN_W, y };
        Punkt rechts = { (int16_t)(w - KASTEN_W), y };

        if (l.richtung == '>')
        {
            pfeil(f, links, rechts);
        }
        else if (l.richtung == '<')
        {
            pfeil(f, rechts, links);
        }
        else if (l.richtung == '=')
        {
            pfeil(f, links, rechts);
            pfeil(f, rechts, links);
        }
        else
        {
            linie(f, { links, rechts });
        }

        // Anschlussnamen in den Kästen, senkrecht mittig zur Leitung
        lv_obj_t *a = beschriftung(f, l.links, 4, y);
        lv_obj_set_style_translate_y(a, lv_pct(-50), 0);

        lv_obj_t *b = beschriftung(f, l.rechts, w - 4, y);
        lv_obj_set_style_translate_x(b, lv_pct(-100), 0);
        lv_obj_set_style_translate_y(b, lv_pct(-50), 0);
    }
}


// Drei Geräte an gemeinsamen Leitungen
//
//  SDA --+-------+-------+------
//  SCL --|-+-----|-+-----|-+----
//      +---+   +---+   +---+
//      |µC |   |Sen|   |Dis|
//      +---+   +---+   +---+
static void zeichne_bus(lv_obj_t *f, int w, const Schnittstelle &s, bool abschluss)
{
    constexpr int START = 60;      // links davon stehen die Leitungsnamen
    constexpr int GERAET_Y = 48;
    constexpr int GERAET_H = SST_BILD_H - GERAET_Y;

    int anzahl = (s.leitungen[1].links != nullptr) ? 2 : 1;
    int y_leitung[2] = { 12, 30 };
    if (anzahl == 1) y_leitung[0] = 22;

    for (int i = 0; i < anzahl; i++)
    {
        int16_t y = y_leitung[i];
        linie(f, { Punkt{ START - 4, y }, Punkt{ (int16_t)w, y } });
        lv_obj_t *name = beschriftung(f, s.leitungen[i].links, 0, y);
        lv_obj_set_style_translate_y(name, lv_pct(-50), 0);
    }

    // Abschlusswiderstände zwischen den beiden Leitungen
    if (abschluss && anzahl == 2)
    {
        int xs[2] = { START + 8, w - 6 };
        for (int x : xs)
        {
            linie(f, { Punkt{ (int16_t)x, 12 }, Punkt{ (int16_t)x, 15 } });
            rechteck(f, x - 4, 15, 8, 12);
            linie(f, { Punkt{ (int16_t)x, 27 }, Punkt{ (int16_t)x, 30 } });
        }
    }

    // Drei Geräte gleichmäßig verteilt
    const char *namen[3] = { s.geraet_links, s.geraet_rechts, s.geraet_drei };
    int frei = w - START - 8;
    int geraet_w = (frei - 2 * 8) / 3;

    for (int g = 0; g < 3; g++)
    {
        int x = START + 8 + g * (geraet_w + 8);
        rechteck(f, x, GERAET_Y, geraet_w, GERAET_H);
        text_mitte(f, namen[g], x + geraet_w / 2, GERAET_Y + 8);

        for (int i = 0; i < anzahl; i++)
        {
            int16_t sx = x + 12 + i * 14;
            linie(f, { Punkt{ sx, (int16_t)y_leitung[i] }, Punkt{ sx, GERAET_Y } });
            punkt(f, sx, y_leitung[i]);
        }
    }
}


// Zwei Geräte mit Antenne, dazwischen Funkwellen
static void zeichne_funk(lv_obj_t *f, int w, const Schnittstelle &s)
{
    constexpr int KASTEN_W = 80;
    constexpr int KASTEN_Y = 44;

    int mitte[2] = { KASTEN_W / 2, w - KASTEN_W / 2 };
    const char *namen[2] = { s.geraet_links, s.geraet_rechts };

    for (int i = 0; i < 2; i++)
    {
        int16_t x = mitte[i];
        rechteck(f, x - KASTEN_W / 2, KASTEN_Y, KASTEN_W, SST_BILD_H - KASTEN_Y);
        text_mitte(f, namen[i], x, KASTEN_Y + 12);

        // Antenne
        linie(f, { Punkt{ x, KASTEN_Y }, Punkt{ x, 16 } });
        linie(f, { Punkt{ (int16_t)(x - 8), 4 }, Punkt{ x, 16 }, Punkt{ (int16_t)(x + 8), 4 } });

        // Wellen zur Mitte hin: links ")))", rechts "((("
        bool nach_links = (i == 1);
        for (int r = 5; r <= 15; r += 5)
        {
            int16_t wx = nach_links ? x - 6 : x + 6;
            boegen(f, wx, 16 - r, r, 1, true, nach_links);
        }
    }

    text_mitte(f, s.geraet_drei, w / 2, 26, COLOR_HIGHLIGHT);
}


void schnittstelle_zeichnen(lv_obj_t *flaeche, const Schnittstelle &s)
{
    // Breite der Fläche in Punkten (erst nach dem Layout bekannt)
    lv_obj_update_layout(flaeche);
    int w = lv_obj_get_width(flaeche) / SKALIERUNG;

    switch (s.bild)
    {
        case Bild::Keins:
            lv_obj_add_flag(flaeche, LV_OBJ_FLAG_HIDDEN);
            break;
        case Bild::Punkt:
            lv_obj_set_height(flaeche, px(hoehe_punkt(s)));
            zeichne_punkt(flaeche, w, s);
            break;
        case Bild::Bus:
            lv_obj_set_height(flaeche, px(SST_BILD_H));
            zeichne_bus(flaeche, w, s, false);
            break;
        case Bild::BusR:
            lv_obj_set_height(flaeche, px(SST_BILD_H));
            zeichne_bus(flaeche, w, s, true);
            break;
        case Bild::Funk:
            lv_obj_set_height(flaeche, px(SST_BILD_H));
            zeichne_funk(flaeche, w, s);
            break;
    }
}
