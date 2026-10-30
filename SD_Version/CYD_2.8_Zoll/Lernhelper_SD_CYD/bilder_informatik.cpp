// ============================================================
// BILDER: INFORMATIK
//
// Automatisch erzeugt von SD_Version/Werkzeuge/aus_altem_projekt.py
// aus informatik.cpp des alten Projekts. Die Textdateien auf der SD-Karte
// rufen die Bilder über ihren Namen auf, z. B.
//   bild: informatik.b_bus
// Neue Bilder: Funktion hier schreiben und unten eintragen.
// ============================================================

#include "bilder.h"
#include <stdio.h>
#include "screens.h"
#include "zeichnen.h"

static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }


// ------------------------------------------------------------
// Bilder
// ------------------------------------------------------------

// INHALT-BILDER-ANFANG
#include <math.h>

// --- Hilfen ---------------------------------------------------

// Text mittig auf (x, y) setzen
static void text_mitte(lv_obj_t *f, const char *text, int x, int y, uint32_t farbe = 0xFFFFFF)
{
    lv_obj_t *label = beschriftung(f, text, x, y, farbe);
    lv_obj_set_style_translate_x(label, lv_pct(-50), 0);
    lv_obj_set_style_translate_y(label, lv_pct(-50), 0);
}

// Kasten mit Text, (x, y) ist die Mitte
static void kasten(lv_obj_t *f, int x, int y, int w, int h, const char *text)
{
    rechteck(f, x - w / 2, y - h / 2, w, h);
    if (text != nullptr) text_mitte(f, text, x, y);
}

// Text mit runden Enden drum herum (Start/Ende im Flussdiagramm),
// (x, y) ist die Mitte. Über beschriftung(), damit die Verschiebung
// der Zeichnung (zeichnung_verschieben) mitgilt.
static void oval(lv_obj_t *f, int x, int y, const char *text)
{
    lv_obj_t *label = beschriftung(f, text, x, y);
    lv_obj_set_style_pad_hor(label, px(8), 0);
    lv_obj_set_style_pad_ver(label, px(2), 0);
    lv_obj_set_style_radius(label, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(label, px(2), 0);
    lv_obj_set_style_border_color(label, lv_color_white(), 0);
    lv_obj_set_style_translate_x(label, lv_pct(-50), 0);
    lv_obj_set_style_translate_y(label, lv_pct(-50), 0);
}


// --- Netzwerk ---------------------------------------------------
//
// Ein Knoten ist ein Rechner (Kreis) oder ein Kasten (Switch, Router).
// kabel() zieht die Leitung nur bis zum Rand, damit sie nicht
// durch Kreis oder Beschriftung läuft.

constexpr int R_PC = 7;   // Radius eines Rechners

struct Knoten
{
    int x, y;
    int hw, hh;   // halbe Breite/Höhe eines Kastens, 0 = Rechner
};

static Knoten pc(int x, int y) { return Knoten{ x, y, 0, 0 }; }

// Wie weit (Anteil der Strecke) liegt der Rand vom Mittelpunkt weg?
static float rand_anteil(const Knoten &k, float dx, float dy)
{
    if (k.hw == 0) return R_PC / sqrtf(dx * dx + dy * dy);
    float tx = (dx != 0) ? k.hw / fabsf(dx) : 1e9f;
    float ty = (dy != 0) ? k.hh / fabsf(dy) : 1e9f;
    return tx < ty ? tx : ty;
}

static void kabel(lv_obj_t *f, const Knoten &a, const Knoten &b)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float ta = rand_anteil(a, dx, dy);
    float tb = rand_anteil(b, dx, dy);
    linie(f, { P(lroundf(a.x + dx * ta), lroundf(a.y + dy * ta)),
               P(lroundf(b.x - dx * tb), lroundf(b.y - dy * tb)) });
}

// Knoten zeichnen (Kreis oder Kasten mit Text)
static void zeige(lv_obj_t *f, const Knoten &k, const char *text = nullptr)
{
    if (k.hw == 0) kreis(f, k.x, k.y, R_PC);
    else kasten(f, k.x, k.y, 2 * k.hw, 2 * k.hh, text);
}

// Funkverbindung: schräge Linie aus kurzen Stücken
// (gestrichelt() geht in LVGL nur waagrecht und senkrecht)
static void funk(lv_obj_t *f, Punkt a, Punkt b)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float laenge = sqrtf(dx * dx + dy * dy);
    for (float s = 0; s < laenge; s += 7)
    {
        float e = (s + 4 < laenge) ? s + 4 : laenge;
        linie(f, { P(lroundf(a.x + dx * s / laenge), lroundf(a.y + dy * s / laenge)),
                   P(lroundf(a.x + dx * e / laenge), lroundf(a.y + dy * e / laenge)) });
    }
}

// Abschlusswiderstand am Ende eines Busses
static void abschluss(lv_obj_t *f, int x, int y)
{
    rechteck(f, x - 3, y - 7, 6, 14, 2, true);
}

// Bus: eine Leitung, alle Rechner hängen mit kurzen Stichen dran
static void b_bus(lv_obj_t *f)
{
    linie(f, { P(20, 55), P(260, 55) });
    abschluss(f, 17, 55);
    abschluss(f, 263, 55);
    for (int i = 0; i < 5; i++)
    {
        int x = 50 + 45 * i;
        int y = (i % 2 == 0) ? 22 : 88;
        kreis(f, x, y, R_PC);
        linie(f, { P(x, 55), P(x, y < 55 ? y + R_PC : y - R_PC) });
        punkt(f, x, 55);
    }
}

// Ring: jeder Rechner hat genau zwei Nachbarn
static void b_ring(lv_obj_t *f)
{
    Knoten k[6];
    for (int i = 0; i < 6; i++)
    {
        float w = 6.2831853f * i / 6;
        k[i] = pc(lroundf(140 + 95 * cosf(w)), lroundf(55 + 42 * sinf(w)));
    }
    for (int i = 0; i < 6; i++)
    {
        zeige(f, k[i]);
        kabel(f, k[i], k[(i + 1) % 6]);
    }
    // Richtung, in der die Daten weitergereicht werden
    pfeil(f, P(118, 55), P(162, 55));
}

// Stern: ein Switch in der Mitte, Rechner außen herum
static void b_stern(lv_obj_t *f)
{
    Knoten sw = { 140, 55, 30, 12 };
    zeige(f, sw, "Switch");
    const int x[] = { 60, 220, 30, 250, 60, 220 };
    const int y[] = { 14, 14, 55, 55, 96, 96 };
    for (int i = 0; i < 6; i++)
    {
        Knoten r = pc(x[i], y[i]);
        zeige(f, r);
        kabel(f, sw, r);
    }
}

// Baum (erweiterter Stern): Switch an Switch
static void b_baum(lv_obj_t *f)
{
    Knoten oben = { 140, 13, 22, 11 };
    Knoten links = { 70, 55, 22, 11 };
    Knoten rechts = { 210, 55, 22, 11 };
    zeige(f, oben, "SW");
    zeige(f, links, "SW");
    zeige(f, rechts, "SW");
    kabel(f, oben, links);
    kabel(f, oben, rechts);
    for (int i = 0; i < 3; i++)
    {
        Knoten a = pc(30 + 40 * i, 97);
        Knoten b = pc(170 + 40 * i, 97);
        zeige(f, a);
        zeige(f, b);
        kabel(f, links, a);
        kabel(f, rechts, b);
    }
}

// Linie (Kette): jeder ist mit dem nächsten verbunden
static void b_linie(lv_obj_t *f)
{
    Knoten k[5];
    for (int i = 0; i < 5; i++)
    {
        k[i] = pc(40 + 50 * i, 55);
        zeige(f, k[i]);
        if (i > 0) kabel(f, k[i - 1], k[i]);
    }
}

// Vollvermascht: jeder mit jedem (5 Rechner, 10 Leitungen)
static void b_voll(lv_obj_t *f)
{
    Knoten k[5];
    for (int i = 0; i < 5; i++)
    {
        float w = 6.2831853f * i / 5 - 1.5707963f;
        k[i] = pc(lroundf(140 + 70 * cosf(w)), lroundf(58 + 48 * sinf(w)));
        zeige(f, k[i]);
    }
    for (int i = 0; i < 5; i++)
        for (int j = i + 1; j < 5; j++)
            kabel(f, k[i], k[j]);
}

// Teilvermascht: einige Querverbindungen, mehrere Wege
static void b_teil(lv_obj_t *f)
{
    Knoten k[6] = { pc(30, 55), pc(100, 18), pc(100, 92),
                    pc(180, 18), pc(180, 92), pc(250, 55) };
    const int verb[][2] = { {0, 1}, {0, 2}, {1, 3}, {1, 2}, {2, 4},
                            {3, 4}, {3, 5}, {4, 5}, {1, 4} };
    for (int i = 0; i < 6; i++) zeige(f, k[i]);
    for (auto &v : verb) kabel(f, k[v[0]], k[v[1]]);
}

// Zelle: Funkbereich um einen Access Point
static void b_zelle(lv_obj_t *f)
{
    const int mx[] = { 92, 188 };
    for (int z = 0; z < 2; z++)
    {
        kreis(f, mx[z], 55, 52);
        Knoten ap = { mx[z], 55, 14, 10 };
        zeige(f, ap, "AP");
        const int dx[] = { -30, 28, -14, 26 };
        const int dy[] = { -26, -28, 32, 24 };
        for (int i = 0; i < 4; i++)
        {
            Knoten g = pc(mx[z] + dx[i], 55 + dy[i]);
            zeige(f, g);
            // Funk: gestrichelt bis zum Rand von AP und Gerät
            float ddx = g.x - ap.x, ddy = g.y - ap.y;
            float ta = rand_anteil(ap, ddx, ddy), tb = rand_anteil(g, ddx, ddy);
            funk(f, P(lroundf(ap.x + ddx * ta), lroundf(ap.y + ddy * ta)),
                    P(lroundf(g.x - ddx * tb), lroundf(g.y - ddy * tb)));
        }
    }
}

// Hybrid: ein Bus verbindet mehrere Sterne
static void b_hybrid(lv_obj_t *f)
{
    linie(f, { P(20, 16), P(260, 16) });
    abschluss(f, 17, 16);
    abschluss(f, 263, 16);
    for (int s = 0; s < 3; s++)
    {
        int x = 60 + 80 * s;
        Knoten sw = { x, 55, 20, 11 };
        zeige(f, sw, "SW");
        linie(f, { P(x, 16), P(x, 44) });
        punkt(f, x, 16);
        for (int i = -1; i <= 1; i++)
        {
            Knoten r = pc(x + 26 * i, 96);
            zeige(f, r);
            kabel(f, sw, r);
        }
    }
}

// Router, Switch, Access Point im Heimnetz
static void b_geraete(lv_obj_t *f)
{
    oval(f, 42, 14, "Internet");
    Knoten router = { 140, 14, 32, 11 };
    Knoten sw     = { 140, 56, 32, 11 };
    Knoten ap     = { 236, 56, 18, 11 };
    zeige(f, router, "Router");
    zeige(f, sw, "Switch");
    zeige(f, ap, "AP");
    linie(f, { P(81, 14), P(108, 14) });
    kabel(f, router, sw);
    kabel(f, sw, ap);
    for (int i = 0; i < 3; i++)
    {
        Knoten r = pc(100 + 40 * i, 97);
        zeige(f, r);
        kabel(f, sw, r);
    }
    for (int i = 0; i < 2; i++)
    {
        Knoten g = pc(216 + 40 * i, 97);
        zeige(f, g);
        funk(f, P(236 + (i == 0 ? -6 : 6), 68), P(g.x + (i == 0 ? 3 : -3), g.y - R_PC));
    }
}

// Physisch Stern mit Hub, logisch ein Bus
static void b_physlog(lv_obj_t *f)
{
    text_mitte(f, "physisch", 65, 8, 0xFFD166);
    text_mitte(f, "logisch", 212, 8, 0xFFD166);
    gestrichelt(f, P(140, 2), P(140, 108));

    Knoten hub = { 65, 65, 20, 11 };
    zeige(f, hub, "Hub");
    const int x[] = { 15, 115, 15, 115 };
    const int y[] = { 35, 35, 98, 98 };
    for (int i = 0; i < 4; i++)
    {
        Knoten r = pc(x[i], y[i]);
        zeige(f, r);
        kabel(f, hub, r);
    }

    linie(f, { P(160, 66), P(266, 66) });
    for (int i = 0; i < 4; i++)
    {
        int bx = 172 + 28 * i;
        int by = (i % 2 == 0) ? 38 : 94;
        kreis(f, bx, by, R_PC);
        linie(f, { P(bx, 66), P(bx, by < 66 ? by + R_PC : by - R_PC) });
        punkt(f, bx, 66);
    }
}


// --- Register -----------------------------------------------

// Speicherhierarchie: oben klein und schnell, unten groß und langsam
static void b_hierarchie(lv_obj_t *f)
{
    const char *name[] = { "Register", "Cache", "RAM", "SSD / Festplatte" };
    for (int i = 0; i < 4; i++)
    {
        int w = 80 + 50 * i;
        kasten(f, 120, 13 + 28 * i, w, 24, name[i]);
    }
    // je weiter oben, desto schneller (und kleiner)
    pfeil(f, P(256, 104), P(256, 24));
    text_mitte(f, "schnell", 248, 10, 0xFFD166);
}

// Stack: zuletzt hineingelegt, zuerst herausgenommen
static void b_stack(lv_obj_t *f)
{
    const char *wert[] = { "", "", "3", "8", "5" };
    for (int i = 0; i < 5; i++)
    {
        kasten(f, 140, 18 + 20 * i, 60, 20, wert[i][0] ? wert[i] : nullptr);
    }
    // SP zeigt auf das oberste belegte Feld
    pfeil(f, P(214, 58), P(174, 58));
    beschriftung(f, "SP", 220, 50, 0xFFD166);
    pfeil(f, P(60, 26), P(104, 38));
    beschriftung(f, "PUSH", 14, 12);
    pfeil(f, P(104, 60), P(60, 88));
    beschriftung(f, "POP", 20, 88);
}

// Schieberegister 74HC595: seriell hinein, parallel heraus
static void b_schiebe(lv_obj_t *f)
{
    const char *bit[] = { "1", "0", "1", "0", "0", "1", "0", "1" };
    const char *q[] = { "Q0", "Q1", "Q2", "Q3", "Q4", "Q5", "Q6", "Q7" };
    text_mitte(f, "je Takt eins weiter", 140, 8, 0xFFD166);
    pfeil(f, P(60, 24), P(220, 24));
    beschriftung(f, "DS", 4, 38);
    pfeil(f, P(26, 46), P(40, 46));
    for (int i = 0; i < 8; i++)
    {
        int x = 52 + 25 * i;
        kasten(f, x, 46, 25, 24, bit[i]);
        linie(f, { P(x, 58), P(x, 72) });
        text_mitte(f, q[i], x, 81);
    }
    pfeil(f, P(240, 46), P(262, 46));
    beschriftung(f, "Q7'", 246, 54);
    text_mitte(f, "8 Ausgänge parallel", 140, 99, 0xFFD166);
}

// Befehlszyklus: Holen, Dekodieren, Ausführen, immer im Kreis
static void b_zyklus(lv_obj_t *f)
{
    kasten(f, 140, 13, 80, 24, "Holen");
    kasten(f, 215, 95, 100, 24, "Dekodieren");
    kasten(f, 65, 95, 96, 24, "Ausführen");
    pfeil(f, P(180, 25), P(205, 83));
    pfeil(f, P(165, 95), P(113, 95));
    pfeil(f, P(75, 83), P(100, 25));
}


// --- Grundlagen ---------------------------------------------

// EVA: Eingabe, Verarbeitung, Ausgabe
static void b_eva(lv_obj_t *f)
{
    const int x[] = { 45, 140, 235 };
    const char *buchstabe[] = { "E", "V", "A" };
    const char *wort[] = { "Eingabe", "Verarbeitung", "Ausgabe" };
    const char *bsp[] = { "Tastatur", "CPU", "Bildschirm" };
    for (int i = 0; i < 3; i++)
    {
        kasten(f, x[i], 20, 60, 34, buchstabe[i]);
        text_mitte(f, wort[i], x[i], 56);
        text_mitte(f, bsp[i], x[i], 82, 0xFFD166);
    }
    pfeil(f, P(77, 20), P(108, 20));
    pfeil(f, P(172, 20), P(203, 20));
}

// Von-Neumann-Rechner: CPU, Speicher und E/A an einem Bus
static void b_neumann(lv_obj_t *f)
{
    rechteck(f, 0, 0, 120, 92);
    text_mitte(f, "CPU", 60, 12);
    kasten(f, 60, 40, 104, 24, "Steuerwerk");
    kasten(f, 60, 72, 104, 24, "Rechenwerk");

    kasten(f, 215, 22, 110, 30, "Speicher");
    kasten(f, 215, 72, 110, 30, "E/A-Geräte");

    // Bus
    linie(f, { P(140, 8), P(140, 100) }, 5);
    linie(f, { P(120, 56), P(140, 56) });
    linie(f, { P(140, 22), P(160, 22) });
    linie(f, { P(140, 72), P(160, 72) });
    beschriftung(f, "Bus", 146, 90, 0xFFD166);
}

// Logikgatter nach DIN: Kasten mit Zeichen, Kringel = NICHT
static void gatter(lv_obj_t *f, int x, int y, const char *zeichen, bool nicht,
                   bool zwei_eingaenge, const char *name)
{
    rechteck(f, x, y, 36, 44);
    text_mitte(f, zeichen, x + 18, y + 14);
    if (zwei_eingaenge)
    {
        linie(f, { P(x - 12, y + 12), P(x, y + 12) });
        linie(f, { P(x - 12, y + 32), P(x, y + 32) });
        beschriftung(f, "A", x - 22, y + 4);
        beschriftung(f, "B", x - 22, y + 24);
    }
    else
    {
        linie(f, { P(x - 12, y + 22), P(x, y + 22) });
        beschriftung(f, "A", x - 22, y + 14);
    }
    int ende = x + 36;
    if (nicht)
    {
        kreis(f, x + 40, y + 22, 4);
        ende = x + 44;
    }
    linie(f, { P(ende, y + 22), P(x + 52, y + 22) });
    beschriftung(f, "Y", x + 55, y + 14);
    text_mitte(f, name, x + 18, y + 64, 0xFFD166);
}

static void b_und_oder(lv_obj_t *f)
{
    gatter(f, 50, 10, "&", false, true, "UND");
    gatter(f, 180, 10, "≥1", false, true, "ODER");
}

static void b_nicht(lv_obj_t *f)
{
    gatter(f, 22, 10, "1", true, false, "NICHT");
    gatter(f, 118, 10, "&", true, true, "NAND");
    gatter(f, 214, 10, "≥1", true, true, "NOR");
}

static void b_xor(lv_obj_t *f)
{
    gatter(f, 120, 10, "=1", false, true, "XOR");
}

// Flussdiagramm (Programmablaufplan) mit einer Verzweigung
static void b_fluss(lv_obj_t *f)
{
    oval(f, 27, 55, "Start");
    pfeil(f, P(51, 55), P(60, 55));
    // Raute
    linie(f, { P(60, 55), P(106, 30), P(152, 55), P(106, 80), P(60, 55) });
    text_mitte(f, "Regen?", 106, 55);
    // ja: nach oben, dann rechts
    linie(f, { P(106, 30), P(106, 14) });
    pfeil(f, P(106, 14), P(164, 14));
    beschriftung(f, "ja", 118, 16, 0xFFD166);
    kasten(f, 216, 14, 104, 24, "Schirm mit");
    // nein: nach unten, dann rechts
    linie(f, { P(106, 80), P(106, 96) });
    pfeil(f, P(106, 96), P(164, 96));
    beschriftung(f, "nein", 118, 77, 0xFFD166);
    kasten(f, 216, 96, 104, 24, "ohne Schirm");
}

// Struktogramm (Nassi-Shneiderman) mit derselben Verzweigung
static void b_strukto(lv_obj_t *f)
{
    rechteck(f, 20, 0, 240, 106);
    text_mitte(f, "Wetter ansehen", 140, 11);
    linie(f, { P(20, 22), P(260, 22) });
    linie(f, { P(20, 22), P(140, 58), P(260, 22) }, 1);
    text_mitte(f, "Regen?", 140, 32);
    beschriftung(f, "ja", 26, 38, 0xFFD166);
    beschriftung(f, "nein", 218, 38, 0xFFD166);
    linie(f, { P(20, 58), P(260, 58) });
    linie(f, { P(140, 58), P(140, 82) });
    text_mitte(f, "Schirm mit", 80, 70);
    text_mitte(f, "ohne Schirm", 200, 70);
    linie(f, { P(20, 82), P(260, 82) });
    text_mitte(f, "losgehen", 140, 94);
}
// INHALT-BILDER-ENDE


// ------------------------------------------------------------
// Namen der Bilder
// ------------------------------------------------------------

extern const BildEintrag BILDER_INFORMATIK[] =
{
    { "informatik.b_bus", b_bus },
    { "informatik.b_ring", b_ring },
    { "informatik.b_stern", b_stern },
    { "informatik.b_baum", b_baum },
    { "informatik.b_linie", b_linie },
    { "informatik.b_voll", b_voll },
    { "informatik.b_teil", b_teil },
    { "informatik.b_zelle", b_zelle },
    { "informatik.b_hybrid", b_hybrid },
    { "informatik.b_geraete", b_geraete },
    { "informatik.b_physlog", b_physlog },
    { "informatik.b_hierarchie", b_hierarchie },
    { "informatik.b_stack", b_stack },
    { "informatik.b_schiebe", b_schiebe },
    { "informatik.b_zyklus", b_zyklus },
    { "informatik.b_eva", b_eva },
    { "informatik.b_neumann", b_neumann },
    { "informatik.b_und_oder", b_und_oder },
    { "informatik.b_nicht", b_nicht },
    { "informatik.b_xor", b_xor },
    { "informatik.b_fluss", b_fluss },
    { "informatik.b_strukto", b_strukto },
};

extern const int ANZAHL_BILDER_INFORMATIK = ANZAHL_VON(BILDER_INFORMATIK);
