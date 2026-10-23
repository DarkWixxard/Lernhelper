// ============================================================
// INFORMATIK
//
// Untermenü mit sieben Bereichen (die Liste kann man mit dem
// Finger nach oben schieben):
//
//   +--------------------------------+
//   | <         INFORMATIK      [Q]  |
//   |   +------------------------+   |
//   |   |   ZAHLENSYSTEME (20)   |   |
//   |   +------------------------+   |
//   |   |     REGISTER (12)      |   |
//   |   +------------------------+   |
//   |   |  NETZWERK-TOPOLOGIEN   |   |
//   |   +------------------------+   |
//   |   | IPV4, IPV6, MAC, GRUND-|   |
//   |   | LAGEN ...              |   |
//   +--------------------------------+
//
// Alle Bereiche sind Lernkarten mit Titel, optional einem Bild
// (280 x 110 Punkte), Code-Kasten, Text und Lösung zum Aufdecken
// (lernkarten.cpp). Die Lupe öffnet eine Suchliste über alles.
// ============================================================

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
// Inhalte
// ------------------------------------------------------------
//
// Titel, Bild, Code, Text, Lösung

static const Thema ZAHLEN[] =
{
// INHALT-ZAHLEN-ANFANG
    {
        "Zahlensysteme", nullptr,
        "dez  bin        okt  hex\n"
        "  0  0          0    0\n"
        "  5  101        5    5\n"
        " 10  1010       12   A\n"
        " 15  1111       17   F\n"
        " 16  10000      20   10\n"
        "255  11111111   377  FF",
        "Dieselbe Zahl kann man in verschiedenen Zahlensystemen "
        "schreiben. Der Wert bleibt gleich, nur die Schreibweise "
        "ändert sich. Die Basis sagt, wie viele Ziffern es gibt.",
        nullptr
    },
    {
        "Dezimalsystem", nullptr,
        "  3   4   7\n"
        "  |   |   +-- 7 ·   1 =   7\n"
        "  |   +------ 4 ·  10 =  40\n"
        "  +---------- 3 · 100 = 300\n"
        "                 Summe: 347",
        "Unser normales System hat die Basis 10 und die Ziffern 0 "
        "bis 9. Jede Stelle nach links ist 10-mal so viel wert: "
        "Einer, Zehner, Hunderter, Tausender ...",
        nullptr
    },
    {
        "Binärsystem", nullptr,
        "128 64 32 16  8  4  2  1\n"
        "  0  0  0  0  1  1  0  1\n"
        "\n"
        "8 + 4 + 1 = 13",
        "Das Binärsystem (Dualsystem) hat die Basis 2 und nur die "
        "Ziffern 0 und 1. Computer rechnen so, weil sich zwei Zustände "
        "leicht darstellen lassen: Strom aus oder an. Eine Binärstelle "
        "heißt Bit. Jede Stelle nach links ist doppelt so viel wert.",
        nullptr
    },
    {
        "Hexadezimalsystem", nullptr,
        "dez: 10 11 12 13 14 15\n"
        "hex:  A  B  C  D  E  F\n"
        "\n"
        "0x2F = 2 · 16 + 15 = 47\n"
        "Farbe: #FF8800 (orange)",
        "Das Hexadezimalsystem hat die Basis 16. Nach 0 bis 9 kommen "
        "die Buchstaben A bis F für 10 bis 15. Eine Hex-Ziffer steht "
        "für genau 4 Bit, zwei Hex-Ziffern für ein Byte. Man nutzt "
        "es für Speicheradressen, Farben und MAC-Adressen.",
        nullptr
    },
    {
        "Oktalsystem", nullptr,
        "chmod 755 datei\n"
        "7 = 111 = rwx  Besitzer\n"
        "5 = 101 = r-x  Gruppe\n"
        "5 = 101 = r-x  Andere\n"
        "(r = lesen, w = schreiben,\n"
        " x = ausführen)",
        "Das Oktalsystem hat die Basis 8 und die Ziffern 0 bis 7. "
        "Eine Oktalziffer steht für genau 3 Bit. Heute sieht man es "
        "vor allem bei den Dateirechten unter Linux.",
        nullptr
    },
    {
        "Stellenwerte", nullptr,
        "Stelle:    3    2   1   0\n"
        "Basis 10: 1000  100  10  1\n"
        "Basis 2:     8    4   2  1\n"
        "Basis 8:   512   64   8  1\n"
        "Basis 16: 4096  256  16  1",
        "In jedem Zahlensystem gilt: Wert einer Stelle = Basis hoch "
        "Stellennummer. Die Stellen zählt man von rechts und beginnt "
        "bei 0. Jede Basis hoch 0 ist 1, deshalb ist die rechte "
        "Stelle immer die Einerstelle.",
        nullptr
    },
    {
        "Binär → Dezimal", nullptr,
        "128 64 32 16  8  4  2  1\n"
        "  1  0  1  1  0  1  1  0\n"
        "\n"
        "128 + 32 + 16 + 4 + 2\n"
        "= 182",
        "Schreib die Stellenwerte über die Bits. Dann zählst du alle "
        "Stellenwerte zusammen, über denen eine 1 steht. Die Nullen "
        "lässt du weg.",
        nullptr
    },
    {
        "Dezimal → Binär", nullptr,
        "45 : 2 = 22  Rest 1\n"
        "22 : 2 = 11  Rest 0\n"
        "11 : 2 =  5  Rest 1\n"
        " 5 : 2 =  2  Rest 1\n"
        " 2 : 2 =  1  Rest 0\n"
        " 1 : 2 =  0  Rest 1  ↑\n"
        "Reste von unten lesen:\n"
        "45 = 101101",
        "Restverfahren: Teile die Zahl immer wieder ganzzahlig durch "
        "2 und schreib den Rest auf, bis 0 herauskommt. Die Reste von "
        "unten nach oben gelesen ergeben die Binärzahl. Probe: "
        "32 + 8 + 4 + 1 = 45.",
        nullptr
    },
    {
        "Hex ↔ Binär", nullptr,
        "hex:    3    F    A\n"
        "bin: 0011 1111 1010\n"
        "\n"
        "0x3FA = 0b001111111010\n"
        "      = 1018 (dezimal)",
        "Eine Hex-Ziffer sind genau 4 Bit (ein Nibble). Hex nach Binär: "
        "jede Ziffer einzeln in 4 Bit umwandeln. Binär nach Hex: von "
        "rechts in Vierergruppen teilen, links mit Nullen auffüllen, "
        "jede Gruppe in eine Hex-Ziffer umwandeln.",
        nullptr
    },
    {
        "Präfixe 0b und 0x", nullptr,
        "int a = 0b1010; // binär\n"
        "int b = 0x0A;   // hex\n"
        "int c = 012;    // oktal (C)\n"
        "int d = 10;     // dezimal\n"
        "// alle vier sind 10\n"
        "\n"
        "Python: 0b1010 0o12 0xA",
        "Ein Präfix zeigt, in welchem System eine Zahl geschrieben ist: "
        "0b = binär, 0x = hexadezimal. Vorsicht in C und C++: Eine "
        "führende 0 bedeutet oktal, 012 ist also 10. In Büchern steht "
        "auch 1010b oder 0Ah (h = hex).",
        nullptr
    },
    {
        "Binäre Addition", nullptr,
        "   0101 1011   (91)\n"
        " + 0011 0110   (54)\n"
        "Ü: 1111 110\n"
        "   ---------\n"
        "   1001 0001  (145)",
        "Regeln: 0 + 0 = 0, 0 + 1 = 1, 1 + 1 = 10 (schreib 0, "
        "Übertrag 1), 1 + 1 + 1 = 11 (schreib 1, Übertrag 1). Man "
        "rechnet wie schriftlich addieren von rechts nach links. Die "
        "Zeile Ü zeigt die Überträge.",
        nullptr
    },
    {
        "Überlauf", nullptr,
        "   1111 1111   (255)\n"
        " + 0000 0001     (1)\n"
        "   ---------\n"
        " 1 0000 0000\n"
        " ↑ 9. Bit passt nicht\n"
        "\n"
        "uint8_t x = 255;\n"
        "x = x + 1;  // x ist 0",
        "Ein Register hat eine feste Breite. Wird das Ergebnis zu groß, "
        "fällt das oberste Bit heraus: Das ist ein Überlauf. Mit 8 Bit "
        "ergibt 255 + 1 also 0. Die CPU merkt sich das herausgefallene "
        "Bit im Carry-Flag.",
        nullptr
    },
    {
        "Zweierkomplement", nullptr,
        " +5        = 0000 0101\n"
        " umdrehen  = 1111 1010\n"
        " + 1       = 1111 1011\n"
        "                = -5\n"
        "\n"
        "Probe: 5 + (-5)\n"
        " = 1 0000 0000 → 0",
        "So speichert der Computer negative ganze Zahlen. Rezept für "
        "-x: alle Bits von x umdrehen (0 wird 1, 1 wird 0) und dann 1 "
        "addieren. Das höchste Bit zeigt das Vorzeichen: 1 = negativ. "
        "Der Vorteil: Die CPU kann einfach normal addieren.",
        nullptr
    },
    {
        "Negative lesen", nullptr,
        "-128 64 32 16  8  4  2  1\n"
        "   1  1  1  1  1  0  1  1\n"
        "\n"
        "-128+64+32+16+8+2+1 = -5\n"
        "\n"
        "1111 1111 = -1\n"
        "1000 0000 = -128",
        "Im Zweierkomplement hat das höchste Bit einen negativen "
        "Stellenwert: Bei 8 Bit ist es -128 statt 128. Sonst rechnest "
        "du wie gewohnt. Das Bitmuster 1111 1011 ist also -5 (signed) "
        "oder 251 (unsigned), je nachdem wie man es liest.",
        nullptr
    },
    {
        "Wertebereiche", nullptr,
        "Typ       kleinster   größter\n"
        "uint8_t   0               255\n"
        "int8_t    -128            127\n"
        "uint16_t  0             65535\n"
        "int16_t   -32768        32767\n"
        "uint32_t  0        4294967295\n"
        "int32_t   -2147483648\n"
        "                   2147483647",
        "unsigned (ohne Vorzeichen) mit n Bit: 0 bis 2^n - 1. "
        "signed (Zweierkomplement): -2^(n-1) bis 2^(n-1) - 1. "
        "Es gibt eine negative Zahl mehr als positive, weil die 0 bei "
        "den positiven mitzählt.",
        nullptr
    },
    {
        "BCD-Code", nullptr,
        "Dezimal:     5    9\n"
        "BCD:      0101 1001\n"
        "\n"
        "Binär:    0011 1011  (59)",
        "BCD heißt Binary Coded Decimal: Jede Dezimalziffer wird "
        "einzeln in 4 Bit gespeichert. Die Muster 1010 bis 1111 werden "
        "nicht benutzt. BCD findet man z. B. in Uhren-Chips (RTC) und "
        "bei 7-Segment-Anzeigen. Es ist leicht anzuzeigen, verschenkt "
        "aber Platz.",
        nullptr
    },
    {
        "Gleitkommazahlen", nullptr,
        "float (32 Bit):\n"
        "V | Exponent | Mantisse\n"
        "1 |   8 Bit  |  23 Bit\n"
        "\n"
        ">>> 0.1 + 0.2\n"
        "0.30000000000000004",
        "Kommazahlen speichert der Computer wie die wissenschaftliche "
        "Schreibweise: Vorzeichen, Mantisse und Exponent zur Basis 2 "
        "(Norm IEEE 754). double hat 64 Bit und ist genauer. Viele "
        "Dezimalbrüche wie 0,1 lassen sich binär nicht genau speichern, "
        "deshalb entstehen kleine Rundungsfehler.",
        nullptr
    },
    {
        "UND und ODER", nullptr,
        "    1100        1100\n"
        "  & 1010      | 1010\n"
        "  = 1000      = 1110",
        "Bitoperationen rechnen Stelle für Stelle. UND (&): Ergebnis 1 "
        "nur, wenn beide Bits 1 sind. Damit löscht oder prüft man Bits "
        "(Maske). ODER (|): Ergebnis 1, wenn mindestens ein Bit 1 ist. "
        "Damit setzt man Bits.",
        nullptr
    },
    {
        "XOR und NICHT", nullptr,
        "    1100      ~ 1100\n"
        "  ^ 1010      = 0011\n"
        "  = 0110",
        "XOR (^, exklusiv-oder): Ergebnis 1, wenn die beiden Bits "
        "verschieden sind. Damit schaltet man Bits um. NICHT (~) dreht "
        "jedes Bit um. In C dreht ~ alle Bits der Variable um, nicht "
        "nur die gezeigten vier.",
        nullptr
    },
    {
        "Schieben << >>", nullptr,
        "x      = 0000 0101   (5)\n"
        "x << 1 = 0000 1010  (10)\n"
        "x << 2 = 0001 0100  (20)\n"
        "x >> 1 = 0000 0010   (2)\n"
        "\n"
        "1 << 3 = 0000 1000",
        "<< schiebt alle Bits nach links, rechts kommen Nullen nach. "
        "Einmal nach links ist mal 2. >> schiebt nach rechts, das ist "
        "ganzzahlig durch 2, der Rest fällt weg. 1 << n ergibt eine "
        "Maske, in der nur Bit n gesetzt ist.",
        nullptr
    },
    {
        "Bit prüfen", nullptr,
        "x = 0b0110 1000;\n"
        "if (x & (1 << 3))\n"
        "    // Bit 3 ist 1\n"
        "\n"
        "  0110 1000\n"
        "& 0000 1000\n"
        "= 0000 1000  → nicht 0",
        "Um ein einzelnes Bit zu prüfen, verknüpft man mit UND und "
        "einer Maske, in der nur dieses Bit 1 ist. Ist das Ergebnis "
        "nicht 0, war das Bit gesetzt. Die Bits zählt man von rechts, "
        "beginnend bei Bit 0.",
        nullptr
    },
    {
        "Übung: Bin → Dez", nullptr,
        "a) 1100 1010\n"
        "b) 0111 1111\n"
        "c) 1000 0001",
        "Rechne die Binärzahlen ins Dezimalsystem um (unsigned).",
        "a) 128 + 64 + 8 + 2 = 202\n"
        "b) 64 + 32 + 16 + 8 + 4 + 2 + 1 = 127\n"
        "c) 128 + 1 = 129"
    },
    {
        "Übung: Dez → Bin", nullptr,
        "a) 100\n"
        "b) 200\n"
        "c) 33",
        "Rechne in 8-Bit-Binärzahlen um (Restverfahren oder "
        "Stellenwerte abziehen).",
        "a) 100 = 64 + 32 + 4 = 0110 0100\n"
        "b) 200 = 128 + 64 + 8 = 1100 1000\n"
        "c) 33 = 32 + 1 = 0010 0001\n"
        "Trick: 200 ist 2 · 100, also 100 einmal nach links geschoben."
    },
    {
        "Übung: Hex", nullptr,
        "a) 0xC8   → dezimal, binär\n"
        "b) 0b1011 0111 → hex\n"
        "c) 0xFF   → dezimal",
        "Rechne um. Denk an die Nibbles: eine Hex-Ziffer = 4 Bit.",
        "a) C = 12, 8 = 8: 12 · 16 + 8 = 200, binär 1100 1000\n"
        "b) 1011 = B, 0111 = 7: 0xB7 (= 183)\n"
        "c) 15 · 16 + 15 = 255"
    },
    {
        "Übung: Negativ", nullptr,
        "a) -20 als 8-Bit-Zahl\n"
        "b) 1111 0000 (signed) = ?\n"
        "c) 1000 0001 (signed) = ?",
        "Rechne mit dem Zweierkomplement (8 Bit).",
        "a) 20 = 0001 0100, umdrehen 1110 1011, +1 = 1110 1100\n"
        "b) -128 + 64 + 32 + 16 = -16\n"
        "c) -128 + 1 = -127"
    },
    {
        "Übung: Bit-Operation", nullptr,
        "x = 1011 0110\n"
        "a) x & 0x0F\n"
        "b) x | 0x01\n"
        "c) x ^ 0xFF\n"
        "d) x >> 4",
        "Berechne die Ergebnisse (8 Bit).",
        "a) 0000 0110 (oberes Nibble gelöscht)\n"
        "b) 1011 0111 (Bit 0 gesetzt)\n"
        "c) 0100 1001 (alle Bits umgedreht)\n"
        "d) 0000 1011 (oberes Nibble nach unten)"
    },
    {
        "Übung: Addition", nullptr,
        "   0110 1001\n"
        " + 0010 0111\n"
        "   ---------",
        "Addiere binär. Wie viel ist das dezimal? Was passiert, wenn "
        "man die Zahlen als int8_t (signed) liest?",
        "Ergebnis: 1001 0000 = 144 (105 + 39).\n"
        "Als int8_t geht nur bis 127: Das Ergebnis wird als -112 "
        "gelesen. Das ist ein Überlauf (Overflow)."
    },
// INHALT-ZAHLEN-ENDE
};

static const Thema REGISTER[] =
{
// INHALT-REGISTER-ANFANG
    {
        "Was sind Register?", nullptr, nullptr,
        "Ein Register ist ein sehr kleiner, sehr schneller Speicher "
        "direkt im Prozessor. Darin liegen die Werte, mit denen die CPU "
        "gerade rechnet. Ein Zugriff dauert meist nur einen Takt. Eine "
        "CPU hat nur wenige Register, oft 16 bis 32 Stück.",
        nullptr
    },
    {
        "Speicherhierarchie", b_hierarchie, nullptr,
        "Je näher am Prozessor, desto schneller, kleiner und teurer "
        "ist der Speicher. Register: unter 1 ns. Cache: wenige ns. "
        "RAM: ca. 100 ns. SSD: ca. 0,1 ms. Häufig gebrauchte Daten "
        "werden deshalb nach oben geholt.",
        nullptr
    },
    {
        "Registerbreite", nullptr,
        " 8 Bit  Arduino Uno (AVR)\n"
        "16 Bit  Intel 8086, MSP430\n"
        "32 Bit  ESP32, ARM Cortex-M\n"
        "64 Bit  PC, Smartphone",
        "Die Registerbreite sagt, wie viele Bit die CPU auf einmal "
        "verarbeiten kann. Man spricht dann von einer 8-, 16-, 32- oder "
        "64-Bit-CPU. Mit 32-Bit-Adressen kann man höchstens 4 GiB "
        "Speicher ansprechen.",
        nullptr
    },
    {
        "Akkumulator", nullptr,
        "LDA #5    ; A = 5\n"
        "CLC       ; Carry = 0\n"
        "ADC #3    ; A = A + 3\n"
        "STA $0200 ; Speicher = A",
        "Der Akkumulator (A) ist bei einfachen CPUs das Hauptregister "
        "zum Rechnen: Ein Wert steht schon in A, der zweite kommt dazu, "
        "das Ergebnis landet wieder in A. Das Beispiel ist Assembler "
        "für den 6502 (z. B. im C64). ADC addiert das Carry mit, "
        "deshalb löscht CLC es vorher.",
        nullptr
    },
    {
        "Allzweckregister", nullptr,
        "MOV R0, #5     ; R0 = 5\n"
        "MOV R1, #3     ; R1 = 3\n"
        "ADD R2, R0, R1 ; R2 = 8",
        "Moderne CPUs haben viele gleichwertige Allzweckregister, z. B. "
        "R0 bis R12 bei ARM (32 Bit). Jedes kann Zahlen oder Adressen "
        "aufnehmen und mit jedem anderen verrechnet werden. Der "
        "Compiler entscheidet, welche Variable in welches Register "
        "kommt.",
        nullptr
    },
    {
        "Programmzähler (PC)", nullptr,
        "Adr  Befehl\n"
        "100  MOV R0, #0   ← PC\n"
        "104  ADD R0, R0, #1\n"
        "108  B   104      ; Sprung",
        "Der Programmzähler (Program Counter, bei x86 Instruction "
        "Pointer) enthält die Adresse des nächsten Befehls. Nach jedem "
        "Befehl wird er erhöht. Ein Sprung (z. B. bei Schleifen oder "
        "if) schreibt einfach eine neue Adresse in den PC.",
        nullptr
    },
    {
        "Befehlsregister (IR)", nullptr, nullptr,
        "Das Befehlsregister (Instruction Register) hält den Befehl, "
        "der gerade ausgeführt wird. Das Steuerwerk liest ihn dort und "
        "erkennt, was zu tun ist (dekodieren): z. B. „addiere R0 und "
        "R1“. Dann steuert es Rechenwerk und Register passend an.",
        nullptr
    },
    {
        "Stackpointer (SP)", b_stack, nullptr,
        "Der Stack (Stapel) ist ein Speicherbereich nach dem Prinzip "
        "„zuletzt rein, zuerst raus“ (LIFO). PUSH legt einen Wert oben "
        "drauf, POP nimmt den obersten wieder herunter. Der Stackpointer "
        "(SP) zeigt immer auf die Spitze. Bei Funktionsaufrufen landen "
        "dort Rücksprungadresse und lokale Variablen.",
        nullptr
    },
    {
        "Statusregister", nullptr,
        "Flag  Name      gesetzt, wenn\n"
        "Z     Zero      Ergebnis = 0\n"
        "C     Carry     Übertrag aus\n"
        "                oberstem Bit\n"
        "N     Negative  oberstes Bit=1\n"
        "V     Overflow  Überlauf bei\n"
        "                signed",
        "Das Statusregister besteht aus einzelnen Bits, den Flags. "
        "Nach einer Rechnung zeigen sie, wie das Ergebnis aussah. "
        "Sprungbefehle wie „springe, wenn Null“ werten die Flags aus. "
        "So entstehen if und Schleifen.",
        nullptr
    },
    {
        "Flags: Beispiel", nullptr,
        "   0111 1111   (+127)\n"
        " + 0000 0001     (+1)\n"
        "   ---------\n"
        "   1000 0000",
        "Welche Flags Z, C, N und V setzt diese 8-Bit-Addition?",
        "Z = 0: Das Ergebnis ist nicht 0.\n"
        "C = 0: Aus Bit 7 kommt kein Übertrag.\n"
        "N = 1: Bit 7 ist 1.\n"
        "V = 1: +127 + 1 ergibt als signed -128, das Vorzeichen ist "
        "falsch. Unsigned wäre 128 richtig."
    },
    {
        "Adressregister", nullptr, nullptr,
        "Ein Adressregister enthält keine Daten, sondern eine "
        "Speicheradresse, also einen Zeiger. Das Speicheradressregister "
        "(MAR) hält die Adresse, die gerade gelesen oder geschrieben "
        "wird, das Speicherdatenregister (MDR) den Wert dazu. "
        "Indexregister helfen beim Durchlaufen von Arrays.",
        nullptr
    },
    {
        "Schieberegister", b_schiebe, nullptr,
        "Ein Schieberegister wie der 74HC595 macht aus wenigen Pins "
        "viele Ausgänge. Die Bits kommen nacheinander (seriell) über "
        "DS, bei jedem Takt an SH_CP rücken alle einen Platz weiter. "
        "Ein Takt an ST_CP gibt alle 8 gleichzeitig (parallel) an "
        "Q0 bis Q7 aus. Über Q7' kann man weitere Chips anhängen.",
        nullptr
    },
    {
        "74HC595 am Arduino", nullptr,
        "digitalWrite(LATCH, LOW);\n"
        "shiftOut(DATA, CLOCK,\n"
        "         MSBFIRST, 0b10100101);\n"
        "digitalWrite(LATCH, HIGH);",
        "Man braucht nur 3 Pins: DATA (an DS), CLOCK (an SH_CP) und "
        "LATCH (an ST_CP). shiftOut() schickt die 8 Bit nacheinander. "
        "Erst wenn LATCH auf HIGH geht, erscheinen sie an den "
        "Ausgängen. So flackern die LEDs beim Schieben nicht.",
        nullptr
    },
    {
        "GPIO-Register", nullptr,
        "DDRB  |=  (1 << 5); // Ausgang\n"
        "PORTB |=  (1 << 5); // an\n"
        "PORTB &= ~(1 << 5); // aus\n"
        "PORTB ^=  (1 << 5); // kippen\n"
        "if (PINB & (1 << 0)) // lesen",
        "Im Mikrocontroller steuert man Pins über Register, jedes Bit "
        "gehört zu einem Pin. Beim Arduino Uno (AVR) ist Bit 5 von "
        "Port B der Pin 13 mit der LED. |= setzt ein Bit, &= ~ löscht "
        "es, die anderen Bits bleiben unverändert. Der ESP32 hat dafür "
        "eigene Register (W1TS setzt, W1TC löscht).",
        nullptr
    },
    {
        "Übung: Bits ändern", nullptr,
        "uint8_t r = 0b00001111;\n"
        "r |= (1 << 7);\n"
        "r &= ~(1 << 0);\n"
        "r ^= (1 << 2);",
        "Welchen Wert hat r nach jeder Zeile (binär)? Wie lautet das "
        "Ergebnis in hex?",
        "Start:    0000 1111\n"
        "Bit 7 an: 1000 1111\n"
        "Bit 0 aus: 1000 1110\n"
        "Bit 2 um: 1000 1010\n"
        "Ergebnis: 0x8A"
    },
    {
        "Befehlszyklus", b_zyklus, nullptr,
        "Holen (Fetch): Der Befehl an der Adresse im PC kommt aus dem "
        "Speicher ins Befehlsregister, der PC wird erhöht. "
        "Dekodieren: Das Steuerwerk erkennt den Befehl. Ausführen: "
        "Das Rechenwerk (ALU) rechnet, das Ergebnis kommt in ein "
        "Register, die Flags werden gesetzt. Dann geht es von vorn los.",
        nullptr
    },
// INHALT-REGISTER-ENDE
};

static const Thema NETZWERK[] =
{
// INHALT-NETZWERK-ANFANG
    {
        "Bus-Topologie", b_bus, nullptr,
        "Alle Geräte hängen an einer gemeinsamen Leitung. An beiden "
        "Enden sitzt ein Abschlusswiderstand, damit das Signal nicht "
        "zurückläuft. Vorteil: wenig Kabel, billig. Nachteil: Ein "
        "Kabelbruch legt alles lahm, und es kann immer nur einer "
        "senden. Heute z. B. beim CAN-Bus im Auto.",
        nullptr
    },
    {
        "Ring-Topologie", b_ring, nullptr,
        "Jedes Gerät ist mit genau zwei Nachbarn verbunden. Die Daten "
        "laufen in einer Richtung von Station zu Station, jede gibt sie "
        "weiter. Vorteil: Jeder kommt fair an die Reihe (z. B. mit "
        "Token). Nachteil: Fällt ein Gerät aus, ist der Ring "
        "unterbrochen. Ein Doppelring hilft dagegen.",
        nullptr
    },
    {
        "Stern-Topologie", b_stern, nullptr,
        "Alle Geräte hängen mit eigenem Kabel an einem Switch in der "
        "Mitte. Fällt ein Kabel aus, ist nur ein Gerät betroffen, und "
        "neue Geräte sind leicht anzuschließen. Nachteil: Fällt der "
        "Switch aus, geht nichts mehr. Das ist heute die übliche Form "
        "im LAN.",
        nullptr
    },
    {
        "Baum-Topologie", b_baum, nullptr,
        "Der erweiterte Stern oder Baum verbindet mehrere Sterne über "
        "Switches (SW) miteinander, z. B. ein Switch pro Etage und "
        "einer im Keller. Das Netz ist leicht erweiterbar. Fällt ein "
        "Switch weiter oben aus, ist der ganze Ast darunter getrennt.",
        nullptr
    },
    {
        "Linien-Topologie", b_linie, nullptr,
        "Die Geräte sind in einer Kette verbunden, jedes mit dem "
        "nächsten. Anders als beim Bus leitet jedes Gerät die Daten "
        "aktiv weiter. Fällt eins aus, zerfällt die Kette in zwei "
        "Teile. Beispiel: LED-Streifen mit WS2812, bei denen jede LED "
        "die Daten an die nächste gibt (Daisy-Chain).",
        nullptr
    },
    {
        "Vollvermascht", b_voll, nullptr,
        "Jedes Gerät ist mit jedem anderen direkt verbunden. Bei n "
        "Geräten braucht man n · (n - 1) / 2 Leitungen: bei 5 Geräten "
        "10, bei 10 Geräten schon 45. Sehr ausfallsicher, aber teuer "
        "und aufwendig. Man findet es nur bei wenigen, wichtigen "
        "Knoten.",
        nullptr
    },
    {
        "Teilvermascht", b_teil, nullptr,
        "Nur ein Teil der Geräte ist mehrfach verbunden. Zwischen zwei "
        "Punkten gibt es meist mehrere Wege. Fällt eine Leitung aus, "
        "suchen die Router einen anderen Weg (Routing). So ist das "
        "Internet aufgebaut.",
        nullptr
    },
    {
        "Zellen-Topologie", b_zelle, nullptr,
        "Bei Funknetzen deckt jeder Access Point (AP) einen Bereich ab, "
        "die Zelle. Alle Geräte darin funken mit dem AP. Mehrere Zellen "
        "überlappen sich ein wenig, damit man beim Wechsel nicht "
        "abbricht. So funktionieren WLAN und Mobilfunk. Störungen und "
        "Wände verringern die Reichweite.",
        nullptr
    },
    {
        "Hybrid-Topologie", b_hybrid, nullptr,
        "Ein Hybrid-Netz verbindet verschiedene Topologien, hier "
        "mehrere Sterne über einen Bus. Echte Netze sind fast immer "
        "Mischformen: Sterne im Gebäude, vermaschte Leitungen zwischen "
        "den Standorten, Funkzellen für WLAN.",
        nullptr
    },
    {
        "Vergleich 1", nullptr,
        "Bus:   + wenig Kabel, billig\n"
        "       - Bruch = alles weg\n"
        "       - nur einer sendet\n"
        "Ring:  + jeder kommt dran\n"
        "       - Ausfall stört Ring\n"
        "Linie: + einfach verkabelt\n"
        "       - Ausfall teilt Netz",
        "Vor- und Nachteile der einfachen Topologien (+ Vorteil, "
        "- Nachteil).",
        nullptr
    },
    {
        "Vergleich 2", nullptr,
        "Stern: + Ausfall nur 1 Gerät\n"
        "       - Switch ist zentral\n"
        "Baum:  + gut erweiterbar\n"
        "       - Ast hängt am Switch\n"
        "Masche:+ sehr ausfallsicher\n"
        "       - teuer, viel Kabel\n"
        "Zelle: + kein Kabel nötig\n"
        "       - Störung, Reichweite",
        "Vor- und Nachteile der übrigen Topologien (+ Vorteil, "
        "- Nachteil).",
        nullptr
    },
    {
        "Netzwerkgeräte", b_geraete, nullptr,
        "Router: verbindet verschiedene Netze, z. B. Heimnetz und "
        "Internet, anhand der IP-Adresse. Switch: verbindet Geräte im "
        "selben Netz und schickt Daten gezielt an die richtige "
        "MAC-Adresse. Access Point (AP): bringt WLAN-Geräte ins "
        "Netz. Im Heimrouter stecken oft alle drei.",
        nullptr
    },
    {
        "Hub und Switch", nullptr,
        "Hub:    Schicht 1\n"
        "        schickt alles an alle\n"
        "Switch: Schicht 2 (MAC)\n"
        "        schickt nur zum Ziel\n"
        "Router: Schicht 3 (IP)\n"
        "        verbindet Netze",
        "Ein Hub verteilt jedes Paket an alle Anschlüsse, alle teilen "
        "sich die Leitung. Deshalb ist er langsam und heute veraltet. "
        "Ein Switch merkt sich, welches Gerät an welchem Anschluss "
        "hängt, und schickt Pakete nur dorthin.",
        nullptr
    },
    {
        "LAN, WAN, MAN, PAN", nullptr,
        "PAN  Personal    ca. 10 m\n"
        "     Bluetooth, Smartwatch\n"
        "LAN  Local       Gebäude\n"
        "     Heimnetz, Firma\n"
        "MAN  Metropolitan Stadt\n"
        "     Stadtnetz, Campus\n"
        "WAN  Wide        Länder\n"
        "     Internet",
        "Netze werden nach ihrer Größe eingeteilt, vom Netz am eigenen "
        "Körper (PAN) bis zum weltweiten Netz (WAN). Das größte WAN "
        "ist das Internet. WLAN heißt Wireless LAN, also ein LAN über "
        "Funk.",
        nullptr
    },
    {
        "Physisch und logisch", b_physlog, nullptr,
        "Die physische Topologie zeigt, wie die Kabel liegen. Die "
        "logische Topologie zeigt, wie die Daten fließen. Beispiel: "
        "Geräte an einem Hub sind physisch ein Stern. Weil der Hub "
        "alles an alle schickt, verhält sich das Netz aber logisch "
        "wie ein Bus.",
        nullptr
    },
// INHALT-NETZWERK-ENDE
};

static const Thema IPV4[] =
{
// INHALT-IPV4-ANFANG
    {
        "IPv4-Adresse", nullptr,
        "192.168.1.20",
        "Eine IPv4-Adresse ist 32 Bit lang. Man schreibt sie als 4 "
        "Zahlen von 0 bis 255 mit Punkten dazwischen. Jede Zahl ist "
        "ein Byte (Oktett). Insgesamt gibt es 2^32, also etwa 4,3 "
        "Milliarden Adressen. Das reicht heute nicht mehr.",
        nullptr
    },
    {
        "Binär geschrieben", nullptr,
        "192 = 1100 0000\n"
        "168 = 1010 1000\n"
        "  1 = 0000 0001\n"
        " 20 = 0001 0100\n"
        "\n"
        "4 Oktette · 8 Bit = 32 Bit",
        "Für den Computer ist die Adresse nur eine 32-Bit-Zahl. Die "
        "Schreibweise mit Punkten ist nur für Menschen. Zum Rechnen mit "
        "Subnetzmasken schreibt man die Oktette binär.",
        nullptr
    },
    {
        "Subnetzmaske", nullptr,
        "IP:    192.168.  1. 20\n"
        "Maske: 255.255.255.  0\n"
        "       ----Netz---- Host\n"
        "\n"
        "255.255.255.0 =\n"
        "11111111.11111111.\n"
        "11111111.00000000",
        "Die Subnetzmaske teilt die Adresse in zwei Teile: Wo in der "
        "Maske eine 1 steht, ist Netzanteil, wo eine 0 steht, ist "
        "Hostanteil (das Gerät). Die Einsen stehen immer zusammen "
        "links, die Nullen rechts.",
        nullptr
    },
    {
        "CIDR-Schreibweise", nullptr,
        "/8   255.0.0.0\n"
        "/16  255.255.0.0\n"
        "/24  255.255.255.0\n"
        "/25  255.255.255.128\n"
        "/26  255.255.255.192\n"
        "/27  255.255.255.224\n"
        "/28  255.255.255.240\n"
        "/30  255.255.255.252",
        "Statt der Maske schreibt man kürzer, wie viele Einsen sie "
        "hat: 192.168.1.20/24 heißt Maske 255.255.255.0. CIDR steht "
        "für Classless Inter-Domain Routing.",
        nullptr
    },
    {
        "Netz- und Hostanteil", nullptr,
        "10.20.30.40/16\n"
        "Netz:  10.20\n"
        "Host:        30.40\n"
        "\n"
        "10.20.99.1/16 → gleiches Netz\n"
        "10.21.30.40/16 → anderes Netz",
        "Geräte mit gleichem Netzanteil sind im selben Netz und reden "
        "direkt miteinander. Ist der Netzanteil verschieden, müssen die "
        "Daten über einen Router. Der Hostanteil unterscheidet die "
        "Geräte innerhalb des Netzes.",
        nullptr
    },
    {
        "Netz und Broadcast", nullptr,
        "192.168.10.77/26\n"
        "Blockgröße: 2^6 = 64\n"
        "Netz:      192.168.10.64\n"
        "erster:    192.168.10.65\n"
        "letzter:   192.168.10.126\n"
        "Broadcast: 192.168.10.127",
        "Netzadresse: alle Hostbits 0 (IP UND Maske). Broadcast: alle "
        "Hostbits 1, geht an alle Geräte im Netz. Beide darf kein Gerät "
        "bekommen. Trick: Teile das betroffene Oktett in Blöcke "
        "(256 - 192 = 64) und such den Block, in dem die Zahl liegt.",
        nullptr
    },
    {
        "Anzahl der Hosts", nullptr,
        "CIDR Hostbits  Hosts\n"
        "/24     8    256 - 2 = 254\n"
        "/25     7    128 - 2 = 126\n"
        "/26     6     64 - 2 =  62\n"
        "/27     5     32 - 2 =  30\n"
        "/28     4     16 - 2 =  14\n"
        "/29     3      8 - 2 =   6\n"
        "/30     2      4 - 2 =   2",
        "Mit n Hostbits gibt es 2^n Adressen. Zwei davon sind "
        "Netzadresse und Broadcast, deshalb bleiben 2^n - 2 für Geräte. "
        "Die Hostbits sind 32 minus die Zahl hinter dem Schrägstrich.",
        nullptr
    },
    {
        "Private Adressen", nullptr,
        "10.0.0.0/8\n"
        "  10.0.0.0 - 10.255.255.255\n"
        "172.16.0.0/12\n"
        "  172.16.0.0 - 172.31.255.255\n"
        "192.168.0.0/16\n"
        "  192.168.0.0-192.168.255.255",
        "Diese Bereiche sind für private Netze reserviert (RFC 1918). "
        "Jeder darf sie zu Hause oder in der Firma benutzen. Im "
        "Internet werden sie nicht weitergeleitet. Der Router setzt sie "
        "mit NAT auf eine öffentliche Adresse um.",
        nullptr
    },
    {
        "Loopback 127.0.0.1", nullptr,
        "ping 127.0.0.1\n"
        "ping localhost",
        "127.0.0.1 (localhost) ist immer der eigene Rechner. Daten "
        "dorthin verlassen das Gerät nicht. Der ganze Bereich "
        "127.0.0.0/8 ist dafür reserviert. Mit ping 127.0.0.1 prüft "
        "man, ob TCP/IP auf dem Rechner überhaupt läuft.",
        nullptr
    },
    {
        "APIPA 169.254.x.x", nullptr,
        "169.254.0.0/16\n"
        "z. B. 169.254.37.112",
        "Bekommt ein Rechner keine Adresse vom DHCP-Server, gibt er "
        "sich selbst eine aus 169.254.0.0/16 (APIPA, Link-Local). "
        "Damit erreicht er nur Geräte im selben Netzstück, kein "
        "Internet. Siehst du so eine Adresse, ist meist der "
        "DHCP-Server oder das Kabel das Problem.",
        nullptr
    },
    {
        "Standard-Gateway", nullptr,
        "IP:      192.168.178.20/24\n"
        "Gateway: 192.168.178.1",
        "Das Standard-Gateway ist der Router im eigenen Netz. Alle "
        "Pakete an Ziele außerhalb des eigenen Netzes schickt der "
        "Rechner dorthin. Das Gateway muss im selben Netz liegen wie "
        "der Rechner. Bei einer FRITZ!Box ist es oft 192.168.178.1.",
        nullptr
    },
    {
        "DHCP", nullptr,
        "Client → DISCOVER (an alle)\n"
        "Server → OFFER   .178.20\n"
        "Client → REQUEST .178.20\n"
        "Server → ACK  (Lease 24 h)",
        "DHCP verteilt automatisch IP-Adresse, Subnetzmaske, Gateway "
        "und DNS-Server. Die vier Schritte merkt man sich als DORA. "
        "Die Adresse ist nur ausgeliehen (Lease) und wird vor Ablauf "
        "verlängert. Meist ist der Router der DHCP-Server.",
        nullptr
    },
    {
        "DNS", nullptr,
        "nslookup example.com\n"
        "\n"
        "A     → IPv4-Adresse\n"
        "AAAA  → IPv6-Adresse\n"
        "MX    → Mailserver",
        "DNS (Domain Name System) ist das Telefonbuch des Internets: Es "
        "übersetzt Namen wie example.com in IP-Adressen. Der Rechner "
        "fragt dazu einen DNS-Server (Port 53). Ohne DNS müsste man "
        "sich alle Adressen als Zahlen merken.",
        nullptr
    },
    {
        "NAT", nullptr,
        "innen:  192.168.1.20:51000\n"
        "           ↓ Router (NAT)\n"
        "außen:  203.0.113.5:40001",
        "NAT (Network Address Translation): Der Router ersetzt die "
        "private Absenderadresse durch seine eine öffentliche Adresse "
        "und merkt sich den Port. Kommt die Antwort, schickt er sie an "
        "das richtige Gerät zurück. So teilen sich viele Geräte eine "
        "öffentliche IPv4-Adresse.",
        nullptr
    },
    {
        "Adressklassen", nullptr,
        "Kl. 1. Oktett  Maske\n"
        "A     1 - 126  /8\n"
        "B   128 - 191  /16\n"
        "C   192 - 223  /24\n"
        "D   224 - 239  Multicast\n"
        "E   240 - 255  reserviert",
        "Früher bestimmte das erste Oktett die Netzgröße. Das war zu "
        "starr und hat viele Adressen verschwendet. Seit 1993 nutzt man "
        "CIDR mit freien Masken. Die Begriffe hört man aber noch, z. B. "
        "„ein Klasse-C-Netz“ für ein /24.",
        nullptr
    },
    {
        "Subnetting", nullptr,
        "192.168.1.0/24 → 4 Teile /26\n"
        "Netz     Hosts       Bcast\n"
        ".0/26    .1  - .62    .63\n"
        ".64/26   .65 - .126   .127\n"
        ".128/26  .129- .190   .191\n"
        ".192/26  .193- .254   .255",
        "Beim Subnetting teilt man ein Netz in kleinere Netze. Dazu "
        "leiht man sich Bits vom Hostanteil: 2 Bits mehr ergeben 2^2 "
        "= 4 Subnetze mit je 62 Hosts. So trennt man z. B. Büro, "
        "Werkstatt und Gäste-WLAN.",
        nullptr
    },
    {
        "Übung: Netzadresse", nullptr,
        "172.16.45.200/20",
        "Bestimme Subnetzmaske, Netzadresse, Broadcast, ersten und "
        "letzten Host und die Anzahl der Hosts.",
        "Maske: 255.255.240.0 (/20)\n"
        "Blockgröße im 3. Oktett: 256 - 240 = 16\n"
        "45 liegt im Block 32 bis 47.\n"
        "Netz: 172.16.32.0\n"
        "Broadcast: 172.16.47.255\n"
        "Hosts: 172.16.32.1 bis 172.16.47.254\n"
        "Anzahl: 2^12 - 2 = 4094"
    },
    {
        "Übung: Selbes Netz?", nullptr,
        "A: 192.168.5.100/25\n"
        "B: 192.168.5.130/25",
        "Können A und B direkt miteinander reden, oder brauchen sie "
        "einen Router?",
        "Bei /25 ist die Blockgröße 128.\n"
        "A liegt im Netz 192.168.5.0 (.0 bis .127).\n"
        "B liegt im Netz 192.168.5.128 (.128 bis .255).\n"
        "Verschiedene Netze: Sie brauchen einen Router."
    },
    {
        "Übung: Subnetting", nullptr,
        "10.0.0.0/24\n"
        "→ 8 gleich große Subnetze",
        "Welche Maske brauchst du? Wie viele Hosts passen in jedes "
        "Subnetz? Wie heißen die Netzadressen?",
        "8 = 2^3, also 3 Bits mehr: /27\n"
        "Maske: 255.255.255.224\n"
        "Hosts: 2^5 - 2 = 30 je Subnetz\n"
        "Netze: 10.0.0.0, .32, .64, .96, .128, .160, .192, .224"
    },
    {
        "Übung: Maske wählen", nullptr,
        "Gesucht: Netz für 50 Geräte",
        "Welche Maske (CIDR) ist die kleinste, die für 50 Geräte "
        "reicht?",
        "2^5 - 2 = 30 ist zu wenig.\n"
        "2^6 - 2 = 62 reicht.\n"
        "6 Hostbits: 32 - 6 = /26 (255.255.255.192)"
    },
// INHALT-IPV4-ENDE
};

static const Thema IPV6[] =
{
// INHALT-IPV6-ANFANG
    {
        "IPv6-Adresse", nullptr,
        "2001:0db8:0000:0000:\n"
        "0000:ff00:0042:8329",
        "Eine IPv6-Adresse ist 128 Bit lang. Man schreibt sie als 8 "
        "Blöcke mit je 4 Hex-Ziffern (16 Bit), getrennt durch "
        "Doppelpunkte. Es gibt 2^128, also etwa 3,4 · 10^38 Adressen. "
        "2001:db8::/32 ist nur für Beispiele reserviert.",
        nullptr
    },
    {
        "Kürzen: Nullen", nullptr,
        "2001:0db8:0000:0000:\n"
        "0000:ff00:0042:8329\n"
        "↓\n"
        "2001:db8:0:0:0:ff00:42:8329",
        "Regel 1: In jedem Block darf man die führenden Nullen "
        "weglassen. Aus 0db8 wird db8, aus 0042 wird 42, aus 0000 wird "
        "0. Nullen am Ende eines Blocks bleiben stehen: ff00 bleibt "
        "ff00.",
        nullptr
    },
    {
        "Kürzen: ::", nullptr,
        "2001:db8:0:0:0:ff00:42:8329\n"
        "↓\n"
        "2001:db8::ff00:42:8329\n"
        "\n"
        "falsch: 2001::1::2",
        "Regel 2: Mehrere Blöcke, die nur 0 sind und direkt "
        "nebeneinander stehen, ersetzt man durch :: . Das darf nur "
        "einmal vorkommen, sonst weiß man nicht, wie viele Nullen wo "
        "fehlen. Man kürzt die längste Nullfolge, bei Gleichstand die "
        "erste.",
        nullptr
    },
    {
        "Präfix und Interface", nullptr,
        "2001:db8:ab:1:\n"
        "     Präfix (64 Bit)\n"
        "21a:2bff:fe3c:4d5e\n"
        "     Interface-ID (64 Bit)\n"
        "\n"
        "kurz: 2001:db8:ab:1::/64",
        "Die vorderen 64 Bit sind meist das Präfix, also das Netz. Die "
        "hinteren 64 Bit sind die Interface-ID, sie kennzeichnet das "
        "Gerät. Ein normales Subnetz ist immer /64. Der Provider gibt "
        "einem Anschluss oft ein /56 oder /48, daraus macht man viele "
        "/64-Netze.",
        nullptr
    },
    {
        "Loopback ::1", nullptr,
        "::1 = 0:0:0:0:0:0:0:1\n"
        "ping ::1\n"
        "\n"
        ":: = 0:0:0:0:0:0:0:0",
        "::1 ist der eigene Rechner, wie 127.0.0.1 bei IPv4. Anders als "
        "bei IPv4 ist es nur diese eine Adresse. :: (nur Nullen) heißt "
        "„keine Adresse“, z. B. solange ein Gerät noch keine hat.",
        nullptr
    },
    {
        "Link-Local fe80::", nullptr,
        "fe80::/10\n"
        "fe80::21a:2bff:fe3c:4d5e\n"
        "\n"
        "ping fe80::1%eth0",
        "Jede IPv6-Schnittstelle hat automatisch eine Link-Local-Adresse. "
        "Sie gilt nur im eigenen Netzstück und wird nie über Router "
        "weitergeleitet. Weil jede Schnittstelle so eine Adresse hat, "
        "gibt man mit %eth0 an, welche gemeint ist.",
        nullptr
    },
    {
        "Global Unicast", nullptr,
        "2000::/3\n"
        "beginnt mit 2 oder 3\n"
        "\n"
        "z. B. 2a01:...  2003:...",
        "Global-Unicast-Adressen sind weltweit eindeutig und im "
        "Internet erreichbar, wie öffentliche IPv4-Adressen. Bei IPv6 "
        "bekommt normalerweise jedes Gerät so eine Adresse, NAT ist "
        "nicht nötig. Eine Firewall im Router schützt trotzdem vor "
        "Zugriffen von außen.",
        nullptr
    },
    {
        "Unique Local", nullptr,
        "fc00::/7\n"
        "in der Praxis: fd00::/8\n"
        "\n"
        "z. B. fd12:3456:789a:1::20",
        "Unique-Local-Adressen (ULA) sind das Gegenstück zu den privaten "
        "IPv4-Netzen wie 192.168.x.x. Sie werden nicht ins Internet "
        "geleitet. Nach fd folgen 40 zufällige Bit, damit zwei Netze "
        "beim Zusammenlegen kaum dieselben Adressen haben.",
        nullptr
    },
    {
        "Multicast ff00::", nullptr,
        "ff00::/8   Multicast\n"
        "ff02::1    alle Geräte\n"
        "           im Link\n"
        "ff02::2    alle Router\n"
        "           im Link",
        "Multicast-Adressen beginnen mit ff. Ein Paket dorthin bekommen "
        "alle Geräte, die zu der Gruppe gehören. IPv6 hat keinen "
        "Broadcast mehr: Dafür nimmt man Multicast, z. B. ff02::1 für "
        "alle Geräte im lokalen Netz.",
        nullptr
    },
    {
        "SLAAC", nullptr,
        "Router → RA: Präfix\n"
        "         2001:db8:ab:1::/64\n"
        "Gerät: Präfix + eigene ID\n"
        "→ 2001:db8:ab:1:\n"
        "  8c3e:51ff:fe2a:9b07",
        "SLAAC (Stateless Address Autoconfiguration): Der Router "
        "verkündet regelmäßig das Präfix (Router Advertisement, RA). "
        "Das Gerät hängt seine Interface-ID an und hat so eine Adresse, "
        "ganz ohne DHCP. Vorher prüft es, dass niemand sonst die "
        "Adresse schon benutzt.",
        nullptr
    },
    {
        "EUI-64 aus der MAC", nullptr,
        "MAC: 00:1A:2B:3C:4D:5E\n"
        "teilen: 00:1A:2B | 3C:4D:5E\n"
        "FF:FE einfügen:\n"
        "  00:1A:2B:FF:FE:3C:4D:5E\n"
        "Bit 1 kippen: 00 → 02\n"
        "ID: 021a:2bff:fe3c:4d5e",
        "So wird aus der 48-Bit-MAC eine 64-Bit-Interface-ID: MAC in "
        "der Mitte teilen, FF:FE einfügen und im ersten Byte das Bit 1 "
        "(Wert 2, das U/L-Bit) umdrehen. Weil man daran das Gerät "
        "wiedererkennt, nehmen viele Systeme heute stattdessen zufällige "
        "IDs (Privacy Extensions).",
        nullptr
    },
    {
        "Dual-Stack", nullptr,
        "IPv4: 192.168.178.20\n"
        "IPv6: 2003:e1:4f2a:7c00::20\n"
        "      fe80::1a2b:3c4d:5e6f:7a8b",
        "Bei Dual-Stack hat ein Gerät gleichzeitig IPv4- und "
        "IPv6-Adressen. Es nimmt IPv6, wenn das Ziel es kann, sonst "
        "IPv4. So kann man langsam umstellen. Manche Anschlüsse haben "
        "nur noch echtes IPv6, IPv4 wird dann getunnelt (DS-Lite).",
        nullptr
    },
    {
        "Übung: Kürzen", nullptr,
        "a) 2001:0db8:0000:0000:\n"
        "   0001:0000:0000:0001\n"
        "b) fe80:0000:0000:0000:\n"
        "   0204:61ff:fe9d:f156",
        "Schreib die Adressen so kurz wie möglich.",
        "a) 2001:db8::1:0:0:1\n"
        "Zwei Nullfolgen gleich lang: Die erste wird zu ::, die zweite "
        "bleibt 0:0.\n"
        "b) fe80::204:61ff:fe9d:f156"
    },
    {
        "Übung: Ausschreiben", nullptr,
        "a) 2001:db8::8a2e:370:7334\n"
        "b) ::1\n"
        "c) ff02::2",
        "Schreib die Adressen vollständig aus (8 Blöcke mit je 4 "
        "Ziffern).",
        "a) 2001:0db8:0000:0000:0000:8a2e:0370:7334\n"
        "(5 Blöcke sind da, :: steht also für 3)\n"
        "b) 0000:0000:0000:0000:0000:0000:0000:0001\n"
        "c) ff02:0000:0000:0000:0000:0000:0000:0002"
    },
    {
        "Übung: Welcher Typ?", nullptr,
        "a) fe80::1\n"
        "b) ff02::1\n"
        "c) 2a01:4f8::3\n"
        "d) fd12:3456::1\n"
        "e) ::1",
        "Welche Art von Adresse ist das?",
        "a) Link-Local (fe80::/10)\n"
        "b) Multicast an alle Geräte im Link\n"
        "c) Global Unicast (beginnt mit 2)\n"
        "d) Unique Local (fd)\n"
        "e) Loopback"
    },
// INHALT-IPV6-ENDE
};

static const Thema MAC[] =
{
// INHALT-MAC-ANFANG
    {
        "MAC-Adresse", nullptr,
        "3C:71:BF:12:34:56\n"
        "\\______/ \\______/\n"
        "  OUI      Gerät",
        "Die MAC-Adresse ist die Hardware-Adresse einer "
        "Netzwerkschnittstelle (LAN, WLAN, Bluetooth). Sie ist 48 Bit "
        "(6 Byte) lang und wird vom Hersteller fest vergeben. Damit "
        "finden sich Geräte im selben lokalen Netz.",
        nullptr
    },
    {
        "Schreibweisen", nullptr,
        "3C:71:BF:12:34:56  Linux\n"
        "3C-71-BF-12-34-56  Windows\n"
        "3c71.bf12.3456     Cisco\n"
        "3C71BF123456       ohne",
        "Es ist immer dieselbe Adresse: 12 Hex-Ziffern, also 6 Byte. "
        "Nur die Trennzeichen unterscheiden sich. Groß- und "
        "Kleinschreibung spielt keine Rolle.",
        nullptr
    },
    {
        "OUI (Hersteller)", nullptr,
        "24:0A:C4 : 12:34:56\n"
        "OUI        Gerätenummer\n"
        "(Espressif) (vom Hersteller)",
        "Die ersten 3 Byte sind die OUI (Organizationally Unique "
        "Identifier). Die vergibt die IEEE an die Hersteller. Die "
        "letzten 3 Byte nummeriert der Hersteller selbst durch. Mit "
        "der OUI kann man im Internet nachschlagen, von welcher Firma "
        "ein Gerät stammt.",
        nullptr
    },
    {
        "Unicast/Multicast", nullptr,
        "1. Byte: 3C = 0011 1100\n"
        "                      ↑\n"
        "             Bit 0 (I/G)\n"
        "Bit 0 = 0 → Unicast\n"
        "Bit 0 = 1 → Multicast\n"
        "01:00:5E:.. → Multicast",
        "Das niedrigste Bit im ersten Byte (I/G-Bit) sagt: 0 = Unicast, "
        "die Adresse gehört zu genau einem Gerät. 1 = Multicast, sie "
        "steht für eine Gruppe. Ist die zweite Hex-Ziffer ungerade, "
        "ist es also eine Multicast-Adresse.",
        nullptr
    },
    {
        "Global oder lokal", nullptr,
        "1. Byte: 3C = 0011 1100\n"
        "                     ↑\n"
        "             Bit 1 (U/L)\n"
        "Bit 1 = 0 → global\n"
        "Bit 1 = 1 → lokal\n"
        "x2, x6, xA, xE → lokal",
        "Bit 1 im ersten Byte (U/L-Bit) sagt: 0 = global eindeutig, "
        "vom Hersteller vergeben. 1 = lokal verwaltet, also selbst "
        "festgelegt, z. B. eine zufällige MAC. Ist die zweite Ziffer "
        "2, 6, A oder E, ist es eine lokale Unicast-Adresse.",
        nullptr
    },
    {
        "Broadcast-MAC", nullptr,
        "FF:FF:FF:FF:FF:FF",
        "Alle 48 Bit sind 1. Ein Rahmen an diese Adresse geht an alle "
        "Geräte im lokalen Netz, der Switch schickt ihn an alle "
        "Anschlüsse. Router leiten ihn nicht weiter. Benutzt wird er "
        "z. B. bei ARP und DHCP.",
        nullptr
    },
    {
        "ARP", nullptr,
        "PC A an alle (Broadcast):\n"
        " Wer hat 192.168.1.1?\n"
        "Router an PC A:\n"
        " 192.168.1.1 hat\n"
        " 00:11:22:33:44:55\n"
        "\n"
        "arp -a   (Tabelle zeigen)",
        "ARP (Address Resolution Protocol) findet zu einer IPv4-Adresse "
        "die passende MAC-Adresse im lokalen Netz. Die Antwort merkt "
        "sich der Rechner eine Weile im ARP-Cache. Bei IPv6 übernimmt "
        "das Neighbor Discovery.",
        nullptr
    },
    {
        "MAC-Tabelle (Switch)", nullptr,
        "Port  MAC-Adresse\n"
        "1     3C:71:BF:12:34:56\n"
        "2     00:1A:2B:3C:4D:5E\n"
        "5     A4:5E:60:11:22:33",
        "Ein Switch merkt sich bei jedem Rahmen die Absender-MAC und "
        "den Anschluss (Port), an dem er kam. Rahmen an diese MAC "
        "schickt er dann nur noch an diesen Port. Kennt er das Ziel "
        "noch nicht, schickt er den Rahmen an alle Ports (Fluten).",
        nullptr
    },
    {
        "MAC und IP", nullptr,
        "        MAC        IP\n"
        "Schicht 2          3\n"
        "Länge   48 Bit     32/128 Bit\n"
        "gilt    lokal      weltweit\n"
        "von     Hersteller DHCP, Admin",
        "Die IP-Adresse ist wie die Postanschrift: Sie bleibt auf dem "
        "ganzen Weg gleich. Die MAC-Adresse gilt nur bis zum nächsten "
        "Gerät (z. B. Router). Bei jedem Router bekommt das Paket "
        "neue MAC-Adressen.",
        nullptr
    },
    {
        "Zufällige MAC", nullptr,
        "echt:     A4:5E:60:11:22:33\n"
        "zufällig: DA:A1:19:6B:0C:7F\n"
        "          (2. Ziffer A → lokal)",
        "Handys und Laptops nehmen heute oft für jedes WLAN eine "
        "zufällige MAC (z. B. Android ab 10, iOS ab 14). So kann man "
        "das Gerät nicht über verschiedene WLANs verfolgen. Nachteil: "
        "MAC-Filter oder feste IP-Zuordnung im Router klappen dann "
        "nicht. Man kann es pro WLAN abschalten.",
        nullptr
    },
    {
        "MAC herausfinden", nullptr,
        "Windows: ipconfig /all\n"
        "         getmac\n"
        "Linux:   ip link\n"
        "ESP32:\n"
        "  #include <WiFi.h>\n"
        "  Serial.println(\n"
        "      WiFi.macAddress());",
        "Unter Windows steht sie bei „Physische Adresse“, unter Linux "
        "hinter link/ether. Beim ESP32 gibt WiFi.macAddress() die "
        "MAC der WLAN-Schnittstelle als Text zurück.",
        nullptr
    },
    {
        "Übung: MAC prüfen", nullptr,
        "a) FF:FF:FF:FF:FF:FF\n"
        "b) 01:00:5E:00:00:01\n"
        "c) 00:1A:2B:3C:4D:5E\n"
        "d) DA:A1:19:6B:0C:7F",
        "Welche Art von MAC-Adresse ist das?",
        "a) Broadcast (alle Bits 1)\n"
        "b) Multicast: 01 = 0000 0001, Bit 0 ist 1\n"
        "c) Unicast, global: 00, Bit 0 und Bit 1 sind 0\n"
        "d) Unicast, lokal: DA = 1101 1010, Bit 1 ist 1, Bit 0 ist 0 "
        "(z. B. zufällige MAC)"
    },
// INHALT-MAC-ENDE
};

static const Thema GRUNDLAGEN[] =
{
// INHALT-GRUNDLAGEN-ANFANG
    {
        "EVA-Prinzip", b_eva, nullptr,
        "Jedes Programm und jeder Computer arbeitet nach dem "
        "EVA-Prinzip: Daten werden eingegeben, verarbeitet und wieder "
        "ausgegeben. Beim Mikrocontroller: Sensor lesen (E), rechnen "
        "(V), LED oder Display ansteuern (A).",
        nullptr
    },
    {
        "Von-Neumann-Rechner", b_neumann, nullptr,
        "Fast alle Computer folgen diesem Aufbau: CPU mit Steuerwerk "
        "und Rechenwerk, ein Speicher und Ein-/Ausgabe, verbunden über "
        "einen Bus. Programm und Daten liegen im selben Speicher. Weil "
        "alles über einen Bus muss, ist er oft der Engpass "
        "(Von-Neumann-Flaschenhals).",
        nullptr
    },
    {
        "Harvard-Architektur", nullptr, nullptr,
        "Bei der Harvard-Architektur haben Programm und Daten getrennte "
        "Speicher und getrennte Busse. Die CPU kann gleichzeitig einen "
        "Befehl holen und Daten lesen. Viele Mikrocontroller, z. B. "
        "der AVR im Arduino Uno, sind so aufgebaut.",
        nullptr
    },
    {
        "CPU und Takt", nullptr,
        "ESP32: 240 MHz\n"
        "= 240 000 000 Takte\n"
        "  pro Sekunde\n"
        "1 Takt = 1 / 240 MHz\n"
        "       = ca. 4,2 ns",
        "Die CPU (Prozessor) führt die Befehle aus. Das Steuerwerk "
        "steuert den Ablauf, das Rechenwerk (ALU) rechnet. Der Takt gibt "
        "den Rhythmus vor, gemessen in Hertz. Mehrere Kerne können "
        "gleichzeitig arbeiten, der ESP32 hat meist zwei.",
        nullptr
    },
    {
        "RAM, ROM, Flash", nullptr,
        "RAM    schnell, flüchtig\n"
        "       Arbeitsspeicher\n"
        "ROM    nur lesen\n"
        "Flash  bleibt ohne Strom,\n"
        "       neu beschreibbar\n"
        "       (SSD, USB-Stick)",
        "RAM verliert seinen Inhalt ohne Strom, dort liegen laufende "
        "Programme und Variablen. ROM wird nur gelesen. Flash behält "
        "die Daten und lässt sich blockweise neu beschreiben. Der ESP32 "
        "hat ca. 520 KB RAM, sein Programm liegt im Flash (oft 4 MB).",
        nullptr
    },
    {
        "Bit und Byte", nullptr,
        "1 Bit    = 0 oder 1\n"
        "1 Nibble = 4 Bit\n"
        "1 Byte   = 8 Bit\n"
        "\n"
        "1 Byte: 2^8 = 256 Werte\n"
        "        (0 bis 255)",
        "Ein Bit ist die kleinste Informationseinheit: 0 oder 1. Mit n "
        "Bit kann man 2^n verschiedene Werte darstellen. Acht Bit sind "
        "ein Byte, damit speichert man z. B. ein Zeichen.",
        nullptr
    },
    {
        "kB oder KiB?", nullptr,
        "1 kB  = 1000 Byte\n"
        "1 KiB = 1024 Byte\n"
        "1 MB  = 1000 kB\n"
        "1 MiB = 1024 KiB\n"
        "1 GB  = 10^9 Byte\n"
        "1 GiB = 2^30 Byte",
        "Kilo, Mega, Giga bedeuten eigentlich 1000er-Schritte. Für "
        "1024er-Schritte gibt es Kibi, Mebi, Gibi (KiB, MiB, GiB). "
        "Deshalb zeigt Windows eine 1-TB-Festplatte nur mit ca. 931 "
        "„GB“ an: Gemeint sind dort GiB.",
        nullptr
    },
    {
        "Bit/s und Byte/s", nullptr,
        "100 Mbit/s : 8\n"
        "= 12,5 MB/s\n"
        "\n"
        "1 GB Datei bei 100 Mbit/s:\n"
        "1000 MB : 12,5 MB/s = 80 s",
        "Internet-Geschwindigkeit gibt man in Bit pro Sekunde an "
        "(kleines b), Dateigrößen in Byte (großes B). Zum Umrechnen "
        "teilt man durch 8. In der Praxis ist es etwas langsamer.",
        nullptr
    },
    {
        "ASCII", nullptr,
        "' ' = 32 = 0x20\n"
        "'0' = 48 = 0x30\n"
        "'A' = 65 = 0x41\n"
        "'a' = 97 = 0x61\n"
        "\\n  = 10 = 0x0A\n"
        "\n"
        "'a' - 'A' = 32",
        "ASCII ordnet jedem Zeichen eine Zahl zu. Es nutzt 7 Bit, also "
        "128 Zeichen: Buchstaben, Ziffern, Satzzeichen und "
        "Steuerzeichen wie Zeilenumbruch. Umlaute fehlen. Klein- und "
        "Großbuchstaben liegen genau 32 auseinander.",
        nullptr
    },
    {
        "Unicode und UTF-8", nullptr,
        "Zeichen Unicode UTF-8 (hex)\n"
        "A       U+0041  41\n"
        "ä       U+00E4  C3 A4\n"
        "ß       U+00DF  C3 9F\n"
        "Euro    U+20AC  E2 82 AC",
        "Unicode gibt jedem Zeichen der Welt eine Nummer, auch Emojis. "
        "UTF-8 speichert diese Nummer mit 1 bis 4 Byte. ASCII-Zeichen "
        "bleiben 1 Byte und sind gleich wie in ASCII. UTF-8 ist heute "
        "Standard im Web.",
        nullptr
    },
    {
        "UND und ODER", b_und_oder,
        "A B | UND ODER\n"
        "0 0 |  0   0\n"
        "0 1 |  0   1\n"
        "1 0 |  0   1\n"
        "1 1 |  1   1",
        "Logikgatter verknüpfen Bits. UND (&): Der Ausgang ist 1, wenn "
        "alle Eingänge 1 sind. ODER (≥1): Der Ausgang ist 1, wenn "
        "mindestens ein Eingang 1 ist. Die Tabelle heißt "
        "Wahrheitstabelle.",
        nullptr
    },
    {
        "NICHT, NAND, NOR", b_nicht,
        "A B | NAND NOR\n"
        "0 0 |  1    1\n"
        "0 1 |  1    0\n"
        "1 0 |  1    0\n"
        "1 1 |  0    0",
        "NICHT dreht ein Bit um: aus 1 wird 0. Der kleine Kreis am "
        "Ausgang bedeutet immer NICHT. NAND ist UND mit NICHT dahinter, "
        "NOR ist ODER mit NICHT. Aus NAND allein kann man jede andere "
        "Schaltung bauen.",
        nullptr
    },
    {
        "XOR", b_xor,
        "A B | XOR\n"
        "0 0 |  0\n"
        "0 1 |  1\n"
        "1 0 |  1\n"
        "1 1 |  0",
        "XOR (exklusiv-oder, =1) ist 1, wenn die Eingänge verschieden "
        "sind. Damit addiert man zwei Bits: XOR liefert die Summe, UND "
        "den Übertrag. Diese Schaltung heißt Halbaddierer.",
        nullptr
    },
    {
        "Boolesche Algebra", nullptr,
        "A & 0 = 0     A | 1 = 1\n"
        "A & 1 = A     A | 0 = A\n"
        "A & A = A     A | A = A\n"
        "A & !A = 0    A | !A = 1\n"
        "!!A = A",
        "Mit der booleschen Algebra rechnet man mit 0 und 1. "
        "Schreibweisen: UND als ∧ oder ·, ODER als ∨ oder +, NICHT als "
        "¬ oder Strich über dem Buchstaben. Im Code: &&, || und !. "
        "Mit den Regeln kann man Bedingungen und Schaltungen "
        "vereinfachen.",
        nullptr
    },
    {
        "De Morgan", nullptr,
        "!(A & B) = !A | !B\n"
        "!(A | B) = !A & !B\n"
        "\n"
        "Aufgabe:\n"
        "!(!A | !B) = ?",
        "Die Regeln von De Morgan: Zieht man ein NICHT in eine Klammer "
        "hinein, wird jedes Teil umgedreht und aus UND wird ODER (und "
        "umgekehrt). Vereinfache den Ausdruck in der Aufgabe.",
        "!(!A | !B) = !!A & !!B = A & B\n"
        "Nur wenn A und B beide 1 sind, ist das Ergebnis 1."
    },
    {
        "Algorithmus", nullptr,
        "def ggt(a, b):\n"
        "    while b != 0:\n"
        "        a, b = b, a % b\n"
        "    return a\n"
        "\n"
        "print(ggt(48, 18))  # 6",
        "Ein Algorithmus ist eine eindeutige Schritt-für-Schritt-"
        "Anleitung, die ein Problem löst. Er muss endlich sein und "
        "jeder Schritt muss ausführbar sein. Beispiel: Der Euklidische "
        "Algorithmus findet den größten gemeinsamen Teiler (ggT).",
        nullptr
    },
    {
        "Flussdiagramm", b_fluss, nullptr,
        "Ein Flussdiagramm (Programmablaufplan, PAP) zeichnet den "
        "Ablauf. Oval: Start und Ende. Rechteck: Anweisung. Raute: "
        "Verzweigung mit ja/nein. Parallelogramm: Ein- oder Ausgabe. "
        "Pfeile zeigen, wie es weitergeht.",
        nullptr
    },
    {
        "Struktogramm", b_strukto, nullptr,
        "Ein Struktogramm (Nassi-Shneiderman-Diagramm) zeigt den Ablauf "
        "als gestapelte Kästen, von oben nach unten. Eine Verzweigung "
        "hat ein Dreieck mit der Frage, darunter die Fälle ja und nein "
        "nebeneinander. Es gibt keine Pfeile und damit keine wilden "
        "Sprünge.",
        nullptr
    },
    {
        "Programmiersprachen", nullptr,
        "Sprache    typisch für\n"
        "C, C++     Mikrocontroller\n"
        "Python     Lernen, Daten, KI\n"
        "Java       Apps, Server\n"
        "JavaScript Webseiten\n"
        "SQL        Datenbanken",
        "Die CPU versteht nur Maschinencode (Zahlen). Assembler "
        "schreibt diese Befehle als kurze Wörter. Hochsprachen wie C "
        "oder Python sind für Menschen gut lesbar und müssen erst "
        "übersetzt werden.",
        nullptr
    },
    {
        "Compiler/Interpreter", nullptr,
        "Compiler:\n"
        "  Quellcode → Maschinencode\n"
        "  einmal vorher, dann schnell\n"
        "  (C, C++, Rust)\n"
        "Interpreter:\n"
        "  führt Schritt für Schritt\n"
        "  aus, langsamer (Python)",
        "Ein Compiler übersetzt das ganze Programm vorher, Fehler sieht "
        "man schon beim Übersetzen. Ein Interpreter führt das Programm "
        "direkt aus. Python übersetzt erst in Bytecode und "
        "interpretiert diesen. Java läuft ähnlich mit Bytecode in der "
        "Java-VM.",
        nullptr
    },
    {
        "Betriebssystem", nullptr, nullptr,
        "Das Betriebssystem verwaltet die Hardware und teilt sie den "
        "Programmen zu: Prozessor, Speicher, Dateien, Netzwerk und "
        "Benutzer. Beispiele: Windows, Linux, macOS, Android, iOS. "
        "Mikrocontroller laufen oft ohne Betriebssystem oder mit einem "
        "kleinen Echtzeit-System, der ESP32 z. B. mit FreeRTOS.",
        nullptr
    },
    {
        "Dateisystem", nullptr,
        "NTFS     Windows\n"
        "ext4     Linux\n"
        "APFS     macOS\n"
        "FAT32    USB, SD-Karte\n"
        "         (Datei max. 4 GiB)\n"
        "exFAT    USB, große Dateien\n"
        "LittleFS ESP32-Flash",
        "Ein Dateisystem legt fest, wie Dateien und Ordner auf einem "
        "Datenträger gespeichert werden: Name, Größe, Datum, Rechte "
        "und wo die Daten liegen. Formatieren legt ein neues, leeres "
        "Dateisystem an.",
        nullptr
    },
    {
        "Datentypen", nullptr,
        "int    ganze Zahl   42\n"
        "float  Kommazahl    3.14\n"
        "char   Zeichen      'A'\n"
        "bool   wahr/falsch  true\n"
        "String Text         \"Hallo\"",
        "Der Datentyp sagt, welche Art Wert eine Variable hat, wie viel "
        "Speicher sie braucht und was man damit machen kann. Ein int "
        "ist beim ESP32 32 Bit groß, beim Arduino Uno nur 16 Bit.",
        nullptr
    },
    {
        "Variable im Speicher", nullptr,
        "int x = 5;\n"
        "// x liegt an einer Adresse,\n"
        "// z. B. 0x3FFB0010 (4 Byte)\n"
        "int *p = &x;  // Adresse\n"
        "*p = 7;       // x ist 7",
        "Eine Variable ist ein Name für eine Stelle im Speicher. Der "
        "Compiler legt fest, an welcher Adresse sie liegt. In C bekommt "
        "man mit & die Adresse, ein Zeiger (*) speichert so eine "
        "Adresse.",
        nullptr
    },
    {
        "Datenbank", nullptr,
        "Tabelle schueler\n"
        "id | name | klasse\n"
        " 1 | Anna | 10a\n"
        " 2 | Ben  | 10b\n"
        " 3 | Cem  | 10a",
        "Eine relationale Datenbank speichert Daten in Tabellen. Jede "
        "Zeile ist ein Datensatz, jede Spalte ein Merkmal. Der "
        "Primärschlüssel (hier id) ist in jeder Zeile anders. "
        "Programme wie MySQL, PostgreSQL oder SQLite verwalten die "
        "Daten.",
        nullptr
    },
    {
        "SQL: SELECT", nullptr,
        "SELECT name\n"
        "FROM schueler\n"
        "WHERE klasse = '10a'\n"
        "ORDER BY name;",
        "SQL ist die Sprache für Datenbanken. SELECT liest Daten, "
        "INSERT fügt Zeilen ein, UPDATE ändert und DELETE löscht. "
        "Was liefert diese Abfrage für die Tabelle von der Karte "
        "„Datenbank“?",
        "Anna\nCem\n"
        "(nur Klasse 10a, nach Namen sortiert)"
    },
    {
        "OSI-Modell", nullptr,
        "7 Anwendung      HTTP, DNS\n"
        "6 Darstellung    TLS, JPEG\n"
        "5 Sitzung\n"
        "4 Transport      TCP, UDP\n"
        "3 Vermittlung    IP, Router\n"
        "2 Sicherung      MAC, Switch\n"
        "1 Bitübertragung Kabel, Hub",
        "Das OSI-Modell teilt die Netzwerk-Kommunikation in 7 "
        "Schichten. Jede Schicht hat eine Aufgabe und nutzt die Schicht "
        "darunter. Merksatz von 7 nach 1: Alle deutschen Studenten "
        "trinken verschiedene Sorten Bier.",
        nullptr
    },
    {
        "TCP/IP-Modell", nullptr,
        "TCP/IP       OSI   Beispiel\n"
        "Anwendung    5-7   HTTP\n"
        "Transport    4     TCP, UDP\n"
        "Internet     3     IP\n"
        "Netzzugang   1-2   Ethernet",
        "Das TCP/IP-Modell ist das Modell, nach dem das Internet "
        "wirklich arbeitet. Es fasst die OSI-Schichten zu 4 Schichten "
        "zusammen.",
        nullptr
    },
    {
        "TCP und UDP", nullptr,
        "        TCP        UDP\n"
        "Verb.   ja         nein\n"
        "sicher  ja         nein\n"
        "Tempo   langsamer  schneller\n"
        "z. B.   Web, Mail  DNS, Video",
        "TCP baut erst eine Verbindung auf (SYN, SYN-ACK, ACK), prüft "
        "ob alles ankommt und sortiert die Pakete. UDP schickt einfach "
        "los, ohne Kontrolle. Das ist schneller und gut, wenn ein "
        "verlorenes Paket nicht schlimm ist, z. B. bei Video-Anrufen "
        "oder Spielen.",
        nullptr
    },
    {
        "Ports", nullptr,
        "20/21 FTP     53   DNS\n"
        "22    SSH     67/68 DHCP\n"
        "23    Telnet  80   HTTP\n"
        "25    SMTP    123  NTP\n"
        "110   POP3    143  IMAP\n"
        "443   HTTPS   3389 RDP",
        "Ein Port ist eine Nummer von 0 bis 65535. Er sagt, an welches "
        "Programm auf dem Rechner die Daten gehen. IP-Adresse plus Port "
        "heißt Socket. Die Ports 0 bis 1023 sind für bekannte Dienste "
        "reserviert.",
        nullptr
    },
    {
        "HTTP und HTTPS", nullptr,
        "GET /index.html HTTP/1.1\n"
        "Host: example.com\n"
        "\n"
        "HTTP/1.1 200 OK\n"
        "Content-Type: text/html",
        "HTTP holt Webseiten: Der Browser schickt eine Anfrage, der "
        "Server antwortet mit Statuscode und Inhalt (200 = OK, 404 = "
        "nicht gefunden). HTTP (Port 80) ist unverschlüsselt. HTTPS "
        "(Port 443) ist HTTP mit TLS-Verschlüsselung, der Server zeigt "
        "dabei ein Zertifikat.",
        nullptr
    },
    {
        "Symmetrische Krypto", nullptr,
        "Caesar, Schlüssel 3:\n"
        "HALLO → KDOOR\n"
        "\n"
        "heute: AES (128/256 Bit)",
        "Bei symmetrischer Verschlüsselung benutzen Sender und "
        "Empfänger denselben Schlüssel zum Ver- und Entschlüsseln. Das "
        "ist schnell. Problem: Der Schlüssel muss vorher sicher zum "
        "anderen kommen. Caesar ist nur ein Beispiel und leicht zu "
        "knacken, sicher ist z. B. AES.",
        nullptr
    },
    {
        "Asymmetrische Krypto", nullptr,
        "öffentlicher Schlüssel:\n"
        "  verschlüsseln, prüfen\n"
        "privater Schlüssel:\n"
        "  entschlüsseln, signieren\n"
        "\n"
        "z. B. RSA, ECC",
        "Jeder hat ein Schlüsselpaar. Den öffentlichen darf jeder "
        "kennen, den privaten nur man selbst. Was mit dem öffentlichen "
        "verschlüsselt ist, öffnet nur der private. HTTPS nutzt das, um "
        "einen gemeinsamen AES-Schlüssel sicher auszutauschen.",
        nullptr
    },
    {
        "Hashfunktion", nullptr,
        "import hashlib\n"
        "for w in [b\"Hallo\", b\"hallo\"]:\n"
        "    h = hashlib.sha256(w)\n"
        "    print(h.hexdigest()[:16])\n"
        "\n"
        "753692ec36adb4c7\n"
        "d3751d33f9cd5049",
        "Eine Hashfunktion macht aus beliebigen Daten einen Wert fester "
        "Länge (SHA-256: 256 Bit). Man kann nicht zurückrechnen, und "
        "eine winzige Änderung ergibt einen ganz anderen Hash. Damit "
        "prüft man Downloads und speichert Passwörter. MD5 und SHA-1 "
        "gelten als unsicher.",
        nullptr
    },
    {
        "O-Notation", nullptr,
        "O(1)        Array[i]\n"
        "O(log n)    binäre Suche\n"
        "O(n)        lineare Suche\n"
        "O(n log n)  gute Sortierung\n"
        "O(n²)       Bubble Sort\n"
        "O(2^n)      alle Teilmengen",
        "Die O-Notation sagt, wie die Laufzeit wächst, wenn die "
        "Datenmenge n größer wird. Bei n = 1000 braucht O(n²) etwa "
        "1 000 000 Schritte, O(log n) nur etwa 10. Konstante Faktoren "
        "lässt man weg.",
        nullptr
    },
    {
        "Bubble Sort", nullptr,
        "def bubble(a):\n"
        "    n = len(a)\n"
        "    for i in range(n - 1):\n"
        "        for j in range(n-1-i):\n"
        "            if a[j] > a[j+1]:\n"
        "                t = a[j]\n"
        "                a[j] = a[j+1]\n"
        "                a[j+1] = t\n"
        "    return a",
        "Bubble Sort vergleicht immer zwei Nachbarn und tauscht sie, "
        "wenn sie falsch herum stehen. Nach jedem Durchlauf ist die "
        "größte Zahl hinten angekommen, wie eine aufsteigende Blase. "
        "Einfach, aber langsam: O(n²). In Python tauscht man kürzer "
        "mit a[j], a[j+1] = a[j+1], a[j].",
        nullptr
    },
    {
        "Übung: Bubble Sort", nullptr,
        "[4, 3, 1, 2]",
        "Wie sieht die Liste nach dem ersten Durchlauf von Bubble Sort "
        "aus? Schreib jeden Tausch auf.",
        "4 > 3 tauschen: [3, 4, 1, 2]\n"
        "4 > 1 tauschen: [3, 1, 4, 2]\n"
        "4 > 2 tauschen: [3, 1, 2, 4]\n"
        "Die 4 ist ganz hinten angekommen."
    },
    {
        "Binäre Suche", nullptr,
        "def suche(a, x):\n"
        "    lo, hi = 0, len(a) - 1\n"
        "    while lo <= hi:\n"
        "        m = (lo + hi) // 2\n"
        "        if a[m] == x:\n"
        "            return m\n"
        "        elif a[m] < x:\n"
        "            lo = m + 1\n"
        "        else:\n"
        "            hi = m - 1\n"
        "    return -1",
        "Die binäre Suche braucht eine sortierte Liste. Sie schaut in "
        "die Mitte: Ist der Wert zu klein, sucht sie rechts weiter, "
        "sonst links. So halbiert sie bei jedem Schritt den Bereich. "
        "Bei 1 Million Einträgen reichen 20 Schritte: O(log n).",
        nullptr
    },
    {
        "Rekursion", nullptr,
        "def fak(n):\n"
        "    if n <= 1:\n"
        "        return 1   # Abbruch\n"
        "    return n * fak(n - 1)\n"
        "\n"
        "print(fak(5))      # 120",
        "Eine rekursive Funktion ruft sich selbst auf, mit einem "
        "kleineren Problem. Sie braucht eine Abbruchbedingung, sonst "
        "läuft der Stack über (in Python: RecursionError). Hier: "
        "fak(5) = 5 · 4 · 3 · 2 · 1 = 120.",
        nullptr
    },
    {
        "Backup: 3-2-1-Regel", nullptr,
        "3  Kopien der Daten\n"
        "2  verschiedene Speicher\n"
        "1  Kopie außer Haus",
        "Halte 3 Kopien deiner Daten (das Original und 2 Backups) auf "
        "2 verschiedenen Speichern, z. B. Festplatte und Cloud, und 1 "
        "Kopie an einem anderen Ort. Teste ab und zu, ob du die Daten "
        "wirklich zurückholen kannst. Ein gespiegeltes Laufwerk (RAID) "
        "ist kein Backup.",
        nullptr
    },
    {
        "Malware", nullptr,
        "Virus       hängt sich an\n"
        "            Dateien\n"
        "Wurm        verbreitet sich\n"
        "            selbst im Netz\n"
        "Trojaner    getarnt als\n"
        "            nützliches Programm\n"
        "Ransomware  verschlüsselt,\n"
        "            will Lösegeld",
        "Malware ist Schadsoftware. Spyware spioniert dich aus, ein "
        "Keylogger zeichnet Tastendrücke auf. Oft kommt Malware über "
        "E-Mail-Anhänge, gefälschte Webseiten oder USB-Sticks.",
        nullptr
    },
    {
        "Sicherheit: Tipps", nullptr,
        "- Updates installieren\n"
        "- lange, eigene Passwörter\n"
        "- Passwort-Manager\n"
        "- Zwei-Faktor (2FA)\n"
        "- Links prüfen (Phishing)\n"
        "- regelmäßig Backup",
        "Phishing sind gefälschte Mails oder Seiten, die nach "
        "Passwörtern fragen. Prüfe Absender und Adresse genau, bevor "
        "du etwas anklickst. Mit 2FA reicht ein gestohlenes Passwort "
        "allein nicht aus.",
        nullptr
    },
// INHALT-GRUNDLAGEN-ENDE
};


// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

static const char *const AUFDECKEN = "Tippen für die Lösung";

static Lernstapel stapel[] =
{
    { "ZAHLENSYSTEME", ANZAHL_VON(ZAHLEN),     nullptr, nullptr, 0, AUFDECKEN, 0, ZAHLEN },
    { "REGISTER",      ANZAHL_VON(REGISTER),   nullptr, nullptr, 0, AUFDECKEN, 0, REGISTER },
    { "NETZWERK-TOPOLOGIEN", ANZAHL_VON(NETZWERK), nullptr, nullptr, 0, AUFDECKEN, 0, NETZWERK },
    { "IPV4-ADRESSEN", ANZAHL_VON(IPV4),       nullptr, nullptr, 0, AUFDECKEN, 0, IPV4 },
    { "IPV6-ADRESSEN", ANZAHL_VON(IPV6),       nullptr, nullptr, 0, AUFDECKEN, 0, IPV6 },
    { "MAC-ADRESSEN",  ANZAHL_VON(MAC),        nullptr, nullptr, 0, AUFDECKEN, 0, MAC },
    { "GRUNDLAGEN",    ANZAHL_VON(GRUNDLAGEN), nullptr, nullptr, 0, AUFDECKEN, 0, GRUNDLAGEN },
};

// Kurzer Name des Bereichs rechts in der Suchliste
static const char *const KURZ[] = { "Zahlen", "Register", "Netzwerk", "IPv4", "IPv6", "MAC", "Grundlagen" };

constexpr int BEREICHE = ANZAHL_VON(stapel);

static void back_to_informatik(lv_event_t *event) { show_informatik(); }

// Alle Buttons teilen sich diese Funktion, die Nummer sagt welcher
static void bereich_clicked(lv_event_t *event)
{
    show_lernkarten(stapel[menu_nummer(event)], back_to_informatik);
}


// ------------------------------------------------------------
// Suchliste über alle Bereiche
// ------------------------------------------------------------
//
// Eine ListenQuelle bekommt nur die Nummer des Eintrags, nicht den
// Bereich. Das "template" erzeugt deshalb für jeden Bereich N eigene
// Funktionen (der Compiler schreibt sie siebenmal hin).

template <int N> static int  q_anzahl() { return stapel[N].anzahl; }
template <int N> static void q_text(int i, const char **a, const char **b)
{
    *a = stapel[N].themen[i].titel;
    *b = KURZ[N];
}
template <int N> static void q_oeffnen(int i, lv_event_cb_t z)
{
    stapel[N].current = i;
    show_lernkarten(stapel[N], z);
}

#define QUELLE(N) { q_anzahl<N>, q_text<N>, q_oeffnen<N> }

static const ListenQuelle QUELLEN[] =
{
    QUELLE(0), QUELLE(1), QUELLE(2), QUELLE(3), QUELLE(4), QUELLE(5), QUELLE(6),
};
static_assert(ANZAHL_VON(QUELLEN) == BEREICHE, "Für jeden Bereich eine Quelle");

static Liste informatik_liste = { "INFORMATIK", QUELLEN, ANZAHL_VON(QUELLEN),
                                  back_to_informatik, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(informatik_liste); }


void show_informatik()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("INFORMATIK");

    // lv_label_set_text kopiert den Text, kurzlebige Puffer reichen
    char text[BEREICHE][40];
    MenuEintrag eintraege[BEREICHE];
    for (int i = 0; i < BEREICHE; i++)
    {
        snprintf(text[i], sizeof(text[i]), "%s (%d)", stapel[i].titel, stapel[i].anzahl);
        eintraege[i] = MenuEintrag{ text[i], bereich_clicked };
    }
    create_menu_buttons(screen, eintraege, BEREICHE);
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void informatik_fortschritt_zuruecksetzen()
{
    for (int i = 0; i < BEREICHE; i++)
    {
        stapel[i].current = 0;
    }
}

int anzahl_informatik()
{
    int summe = 0;
    for (int i = 0; i < BEREICHE; i++)
    {
        summe += stapel[i].anzahl;
    }
    return summe;
}
