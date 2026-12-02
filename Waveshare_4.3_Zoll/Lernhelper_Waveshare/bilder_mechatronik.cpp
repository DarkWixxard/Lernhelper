// ============================================================
// BILDER: MECHATRONIK
//
// Zeichnungen für alle Bereiche: Maschinenelemente, Toleranzen
// und Passungen, Wechselstrom, Fertigung und Politik. Jede Zeichnung ist eine Funktion, die auf
// eine Fläche von 280 x 110 Punkten zeichnet.
//
// Die Textdateien rufen die Bilder über ihren Namen auf, z. B.
//   bild: mech.biegung
// Der Name steht unten in der Tabelle, die Funktion heißt wie der
// Name mit "_" statt ".", also mech_biegung.
//
// Die Namen beginnen mit dem Bereich: mech. (Maschinenelemente,
// Passungen), et. (Wechselstrom), fert. (Fertigung), pol. (Politik).
//
// Diese Datei ist im normalen Lernhelper und in der SD-Version
// gleich. Neues Bild: Funktion schreiben, unten eintragen, dann
// python3 SD_Version/Werkzeuge/bilder_liste.py ausführen.
// ============================================================

#include <math.h>
#include "bilder.h"


static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }

// Farben in den Zeichnungen
constexpr uint32_t BLAU   = 0x4FC3F7;   // Bohrung
constexpr uint32_t ORANGE = 0xFFB74D;   // Welle
constexpr uint32_t ROT    = 0xEF5350;   // Kräfte, Fehler
constexpr uint32_t GELB   = 0xFFD166;   // Hervorhebung (wie COLOR_HIGHLIGHT)
constexpr uint32_t GRAU   = 0x8899AA;   // Schraffur, Nebensachen


// ------------------------------------------------------------
// Hilfen
// ------------------------------------------------------------

// Die letzten "anzahl" gezeichneten Linien umfärben.
// (zeichnen.cpp zeichnet Linien immer weiß)
static void umfaerben(lv_obj_t *f, int anzahl, uint32_t farbe)
{
    int n = (int)lv_obj_get_child_count(f);
    for (int i = n - anzahl; i < n; i++)
    {
        if (i < 0) continue;
        lv_obj_t *obj = lv_obj_get_child(f, i);
        lv_obj_set_style_line_color(obj, lv_color_hex(farbe), 0);
    }
}

// Rand des zuletzt gezeichneten Rechtecks oder Kreises umfärben
static void randfarbe(lv_obj_t *f, uint32_t farbe)
{
    lv_obj_set_style_border_color(lv_obj_get_child(f, -1), lv_color_hex(farbe), 0);
}

static void farblinie(lv_obj_t *f, std::initializer_list<Punkt> punkte, uint32_t farbe, int breite = 2)
{
    linie(f, punkte, breite);
    umfaerben(f, 1, farbe);
}

static void farbpfeil(lv_obj_t *f, Punkt von, Punkt nach, uint32_t farbe)
{
    pfeil(f, von, nach);        // Linie + Spitze = 2 Objekte
    umfaerben(f, 2, farbe);
}

// Maßpfeil mit Spitzen an beiden Enden
static void masspfeil(lv_obj_t *f, Punkt a, Punkt b, uint32_t farbe = 0xFFFFFF)
{
    Punkt m = P((a.x + b.x) / 2, (a.y + b.y) / 2);
    farbpfeil(f, m, a, farbe);
    farbpfeil(f, m, b, farbe);
}

// Mittellinie (Achse) gestrichelt
static void mittellinie(lv_obj_t *f, int x1, int x2, int y)
{
    gestrichelt(f, P(x1, y), P(x2, y), 1);
    umfaerben(f, 1, GRAU);
}

// Gefülltes Rechteck in einer Farbe, halb durchsichtig.
// Über rechteck(), damit es mit dem Bild verschoben wird (auf dem
// Waveshare wird das Bild mittig gesetzt, siehe lernkarten.cpp).
static void feld(lv_obj_t *f, int x, int y, int w, int h, uint32_t farbe)
{
    rechteck(f, x, y, w, h, 1, true);
    lv_obj_t *r = lv_obj_get_child(f, -1);
    lv_obj_set_style_bg_color(r, lv_color_hex(farbe), 0);
    lv_obj_set_style_bg_opa(r, LV_OPA_60, 0);
    lv_obj_set_style_border_color(r, lv_color_hex(farbe), 0);
}

// Schraffiertes Rechteck (geschnittenes Material, Gehäuse)
static void schraffur(lv_obj_t *f, int x, int y, int w, int h)
{
    rechteck(f, x, y, w, h, 1);
    // Linien von links unten nach rechts oben, alle 6 Punkte
    for (int s = 6; s < w + h; s += 6)
    {
        // Startpunkt auf der linken oder unteren Kante
        int x1 = x + (s > h ? s - h : 0);
        int y1 = y + (s > h ? h : s);
        // Endpunkt auf der oberen oder rechten Kante
        int x2 = x + (s > w ? w : s);
        int y2 = y + (s > w ? s - w : 0);
        linie(f, { P(x1, y1), P(x2, y2) }, 1);
        umfaerben(f, 1, GRAU);
    }
}

static lv_obj_t *gross(lv_obj_t *f, const char *text, int x, int y, uint32_t farbe = 0xFFFFFF)
{
    lv_obj_t *l = beschriftung(f, text, x, y, farbe);
    lv_obj_set_style_text_font(l, FONT_GROSS, 0);
    return l;
}

// Bogen einer Ellipse um (cx, cy), Winkel in Grad (0 = rechts,
// 90 = unten). Mit Pfeilspitze am Ende.
static void bogen(lv_obj_t *f, int cx, int cy, int rx, int ry, int von, int bis,
                  uint32_t farbe, bool spitze = true)
{
    constexpr int N = 16;
    lv_point_precise_t p[N + 1];
    for (int i = 0; i <= N; i++)
    {
        float w = (von + (bis - von) * i / (float)N) * 3.14159265f / 180;
        p[i].x = cx + rx * cosf(w);
        p[i].y = cy + ry * sinf(w);
    }
    linie(f, p, N + 1, 2);
    umfaerben(f, 1, farbe);
    if (spitze)
    {
        farbpfeil(f, P((int)p[N - 2].x, (int)p[N - 2].y), P((int)p[N].x, (int)p[N].y), farbe);
    }
}

// Zylinder von der Seite: Rechteck mit Mittellinie
static void zylinder(lv_obj_t *f, int x, int y, int w, int h)
{
    rechteck(f, x, y, w, h);
}

// Prisma (V-Block), Oberkante bei y, das V ist 12 Punkte tief
static void prisma(lv_obj_t *f, int x, int y)
{
    linie(f, { P(x - 22, y), P(x - 12, y), P(x, y + 12), P(x + 12, y),
               P(x + 22, y), P(x + 22, y + 22), P(x - 22, y + 22), P(x - 22, y) }, 1);
    umfaerben(f, 1, GRAU);
}

// Messuhr: Kreis mit Zeiger, Taster von (tx1, ty1) bis zur Spitze (tx2, ty2)
static void messuhr(lv_obj_t *f, int x, int y, int tx2, int ty2)
{
    kreis(f, x, y, 9, nullptr, 2);
    farblinie(f, { P(x, y), P(x + 5, y - 5) }, GELB, 1);
    farblinie(f, { P(x, y + 9), P(tx2, ty2) }, GELB, 2);
}

// Nulllinie für Toleranzfeld-Bilder
static void nulllinie(lv_obj_t *f, int y, int x1 = 4, int x2 = 276)
{
    gestrichelt(f, P(x1, y), P(x2, y), 1);
}


// ============================================================
// ACHSEN UND WELLEN
// ============================================================

// Förderband: Motor, Getriebe, Welle, Riemen, Achse
void mech_foerderband(lv_obj_t *f)
{
    rechteck(f, 4, 38, 30, 30);
    beschriftung(f, "M", 13, 44);
    rechteck(f, 38, 38, 30, 30);
    beschriftung(f, "G", 48, 44);
    beschriftung(f, "Motor, Getriebe", 2, 14, GRAU);
    linie(f, { P(68, 53), P(98, 53) }, 3);
    umfaerben(f, 1, ORANGE);

    kreis(f, 116, 53, 18);
    kreis(f, 116, 53, 3);
    kreis(f, 236, 53, 18);
    kreis(f, 236, 53, 3);

    // Riemen
    linie(f, { P(116, 33), P(236, 33) }, 2);
    linie(f, { P(116, 73), P(236, 73) }, 2);
    umfaerben(f, 2, GRAU);
    beschriftung(f, "Riemen", 152, 12);
    farbpfeil(f, P(150, 40), P(200, 40), GELB);

    beschriftung(f, "Welle", 92, 76, ORANGE);
    beschriftung(f, "Antrieb", 86, 92, GRAU);
    beschriftung(f, "Achse", 214, 76, BLAU);
    beschriftung(f, "Abtrieb", 208, 92, GRAU);
}

// Achse auf zwei Lagern, Kraft in der Mitte: Biegung
void mech_biegung(lv_obj_t *f)
{
    // Durchgebogene Achse (übertrieben)
    lv_point_precise_t p[17];
    for (int i = 0; i <= 16; i++)
    {
        float t = i / 16.0f;
        p[i].x = 20 + 240 * t;
        p[i].y = 52 + 12 * sinf(3.14159265f * t);
    }
    linie(f, p, 17, 6);
    umfaerben(f, 1, BLAU);

    // Lager (Dreiecke)
    linie(f, { P(40, 60), P(31, 76), P(49, 76), P(40, 60) });
    linie(f, { P(240, 60), P(231, 76), P(249, 76), P(240, 60) });
    beschriftung(f, "Lager", 20, 80, GRAU);
    beschriftung(f, "Lager", 220, 80, GRAU);

    farbpfeil(f, P(140, 4), P(140, 54), ROT);
    beschriftung(f, "F", 148, 4, ROT);
    beschriftung(f, "Biegung", 108, 82, GELB);
}

// Welle an der Wand, Drehmoment am Ende: Torsion
void mech_torsion(lv_obj_t *f)
{
    schraffur(f, 4, 18, 14, 74);
    zylinder(f, 18, 38, 200, 30);
    mittellinie(f, 18, 250, 53);

    // Eine Linie auf der Oberfläche wird schräg (verdreht)
    farblinie(f, { P(18, 42), P(218, 64) }, GELB, 2);
    beschriftung(f, "vorher gerade", 60, 16, GRAU);
    farblinie(f, { P(110, 34), P(110, 42) }, GRAU, 1);

    // Drehmoment
    bogen(f, 226, 53, 10, 26, -120, 150, ROT);
    beschriftung(f, "M", 246, 14, ROT);
    beschriftung(f, "Torsion", 90, 80, GELB);
}

void mech_welle_glatt(lv_obj_t *f)
{
    zylinder(f, 20, 40, 240, 26);
    mittellinie(f, 10, 270, 53);
    beschriftung(f, "überall gleicher Ø", 70, 80, GELB);
}

void mech_welle_abgesetzt(lv_obj_t *f)
{
    zylinder(f, 16, 45, 42, 16);
    zylinder(f, 58, 38, 50, 30);
    zylinder(f, 108, 28, 62, 50);
    zylinder(f, 170, 38, 50, 30);
    zylinder(f, 220, 45, 44, 16);
    // Passfedernut
    rechteck(f, 180, 38, 30, 6, 1, true);
    mittellinie(f, 6, 274, 53);

    beschriftung(f, "Absätze = Anschläge", 64, 86, GELB);
    farbpfeil(f, P(100, 88), P(60, 66), GELB);
    farbpfeil(f, P(200, 88), P(220, 66), GELB);
    beschriftung(f, "Nut", 186, 14, GRAU);
}

void mech_kurbelwelle(lv_obj_t *f)
{
    mittellinie(f, 2, 278, 55);
    // Hauptlagerzapfen
    zylinder(f, 6, 48, 44, 14);
    zylinder(f, 90, 48, 40, 14);
    zylinder(f, 170, 48, 40, 14);
    zylinder(f, 250, 48, 26, 14);
    // Kröpfung nach oben
    zylinder(f, 50, 20, 10, 46);
    zylinder(f, 80, 20, 10, 46);
    zylinder(f, 60, 24, 20, 14);
    // Kröpfung nach unten
    zylinder(f, 130, 44, 10, 46);
    zylinder(f, 160, 44, 10, 46);
    zylinder(f, 140, 72, 20, 14);
    // Kröpfung nach oben
    zylinder(f, 210, 20, 10, 46);
    zylinder(f, 240, 20, 10, 46);
    zylinder(f, 220, 24, 20, 14);

    // Pleuel an einem Kurbelzapfen
    farblinie(f, { P(70, 31), P(110, 2) }, ORANGE, 4);
    beschriftung(f, "Pleuel", 116, 0, ORANGE);
    beschriftung(f, "Kurbelzapfen", 166, 92, GELB);
    farbpfeil(f, P(165, 98), P(152, 88), GELB);
}

void mech_gelenkwelle(lv_obj_t *f)
{
    zylinder(f, 4, 26, 52, 14);
    mittellinie(f, 4, 60, 33);
    kreis(f, 66, 33, 10);
    farblinie(f, { P(60, 27), P(72, 39) }, GELB, 2);
    farblinie(f, { P(60, 39), P(72, 27) }, GELB, 2);

    // schräges Mittelstück mit Schiebestück
    linie(f, { P(75, 38), P(140, 62) }, 10);
    linie(f, { P(140, 62), P(205, 86) }, 6);
    umfaerben(f, 2, ORANGE);

    kreis(f, 214, 89, 10);
    farblinie(f, { P(208, 83), P(220, 95) }, GELB, 2);
    farblinie(f, { P(208, 95), P(220, 83) }, GELB, 2);
    zylinder(f, 224, 82, 52, 14);

    beschriftung(f, "Kreuzgelenk", 90, 6, GELB);
    farbpfeil(f, P(98, 22), P(74, 28), GELB);
    beschriftung(f, "Schiebestück", 160, 44, GRAU);
    beschriftung(f, "versetzt", 4, 88, GRAU);
}

void mech_welle_biegsam(lv_obj_t *f)
{
    rechteck(f, 4, 30, 34, 30);
    beschriftung(f, "M", 15, 36);
    kreis(f, 258, 70, 14, nullptr, 2);
    beschriftung(f, "Werkzeug", 206, 92, GRAU);

    lv_point_precise_t p[25];
    for (int i = 0; i <= 24; i++)
    {
        float t = i / 24.0f;
        p[i].x = 38 + 206 * t;
        p[i].y = 45 + 25 * t + 22 * sinf(6.28318f * t);
    }
    linie(f, p, 25, 9);
    umfaerben(f, 1, GRAU);
    linie(f, p, 25, 2);
    umfaerben(f, 1, ORANGE);

    beschriftung(f, "Schutzschlauch", 90, 2, GRAU);
    beschriftung(f, "Drahtwelle", 30, 90, ORANGE);
}

// Absatz mit scharfer Kante (Kerbe) und mit Radius
void mech_kerbe(lv_obj_t *f)
{
    mittellinie(f, 4, 276, 96);
    // links: scharfe Kante
    linie(f, { P(8, 24), P(70, 24), P(70, 56), P(130, 56) }, 2);
    kreis(f, 70, 56, 7, nullptr, 2);
    randfarbe(f, ROT);
    beschriftung(f, "scharf", 26, 64, ROT);
    beschriftung(f, "Kerbe!", 84, 30, ROT);

    // rechts: Übergangsradius, Viertelkreis von (206, 32) nach (230, 56)
    lv_point_precise_t p[12];
    p[0].x = 150; p[0].y = 24;
    p[1].x = 206; p[1].y = 24;   // danach geht der Bogen bei (206, 32) los
    for (int i = 0; i <= 8; i++)
    {
        float w = 3.14159265f / 2 * i / 8;   // 0° .. 90°
        p[2 + i].x = 230 - 24 * cosf(w);
        p[2 + i].y = 32 + 24 * sinf(w);
    }
    p[11].x = 276; p[11].y = 56;
    linie(f, p, 12, 2);
    umfaerben(f, 1, GELB);
    beschriftung(f, "Radius", 176, 64, GELB);
    beschriftung(f, "besser", 176, 78, GELB);
}

// Lagerschale ober- und unterhalb eines Zapfens
static void lager_um(lv_obj_t *f, int x, int y, int w, int h)
{
    schraffur(f, x, y - 18, w, 18);
    schraffur(f, x, y + h, w, 18);
}

void mech_stirnzapfen(lv_obj_t *f)
{
    zylinder(f, 10, 36, 150, 38);
    zylinder(f, 160, 44, 70, 22);
    mittellinie(f, 4, 250, 55);
    lager_um(f, 166, 44, 58, 22);
    farbpfeil(f, P(195, 0), P(195, 24), ROT);
    beschriftung(f, "F", 202, 0, ROT);
    beschriftung(f, "radial", 236, 20, ROT);
    beschriftung(f, "Zapfen am Ende", 20, 88, GELB);
}

void mech_halszapfen(lv_obj_t *f)
{
    zylinder(f, 6, 36, 100, 38);
    zylinder(f, 106, 44, 70, 22);
    zylinder(f, 176, 36, 98, 38);
    mittellinie(f, 2, 278, 55);
    lager_um(f, 112, 44, 58, 22);
    farbpfeil(f, P(141, 0), P(141, 24), ROT);
    beschriftung(f, "F", 148, 0, ROT);
    beschriftung(f, "Zapfen in der Mitte", 60, 90, GELB);
}

void mech_kugelzapfen(lv_obj_t *f)
{
    zylinder(f, 10, 48, 120, 14);
    mittellinie(f, 4, 200, 55);
    kreis(f, 152, 55, 22);
    // Kugelpfanne (Gehäuse) um die rechte Seite der Kugel
    bogen(f, 152, 55, 28, 28, -70, 70, GRAU, false);
    linie(f, { P(162, 29), P(240, 29), P(240, 81), P(162, 81) }, 2);
    umfaerben(f, 1, GRAU);
    bogen(f, 60, 55, 12, 34, 120, 240, GELB);
    bogen(f, 60, 55, 12, 34, -60, 60, GELB);
    beschriftung(f, "Kugelpfanne", 176, 88, GRAU);
    beschriftung(f, "schwenkbar", 10, 92, GELB);
}

void mech_spurzapfen(lv_obj_t *f)
{
    // senkrechte Welle
    zylinder(f, 112, 2, 40, 50);
    zylinder(f, 120, 52, 24, 34);
    gestrichelt(f, P(132, 0), P(132, 96), 1);
    umfaerben(f, 1, GRAU);
    // Lager seitlich und Spurplatte unten
    schraffur(f, 96, 52, 22, 42);
    schraffur(f, 146, 52, 22, 42);
    rechteck(f, 118, 86, 28, 8, 1, true);
    beschriftung(f, "Spurplatte", 176, 86, GRAU);

    farbpfeil(f, P(60, 20), P(60, 70), ROT);
    beschriftung(f, "F", 46, 20, ROT);
    beschriftung(f, "axial", 26, 74, ROT);
}

// Welle mit Ritzel-Zapfen für die Fehlerbilder
static void fehler_welle(lv_obj_t *f)
{
    zylinder(f, 10, 25, 140, 60);
    mittellinie(f, 4, 276, 55);
}

void mech_fehler_winkel(lv_obj_t *f)
{
    fehler_welle(f);
    // Zapfen um ca. 10° gedreht
    linie(f, { P(150, 40), P(228, 26), P(233, 56), P(155, 70), P(150, 40) }, 2);
    umfaerben(f, 1, ROT);
    farblinie(f, { P(152, 55), P(270, 34) }, ROT, 1);
    bogen(f, 152, 55, 90, 90, -14, 0, GELB, false);
    beschriftung(f, "Winkel", 222, 66, GELB);
}

void mech_fehler_bauchig(lv_obj_t *f)
{
    fehler_welle(f);
    lv_point_precise_t p[18];
    for (int i = 0; i <= 8; i++)
    {
        float t = i / 8.0f;
        p[i].x = 150 + 90 * t;
        p[i].y = 40 - 10 * sinf(3.14159265f * t);
    }
    for (int i = 0; i <= 8; i++)
    {
        float t = 1 - i / 8.0f;
        p[9 + i].x = 150 + 90 * t;
        p[9 + i].y = 70 + 10 * sinf(3.14159265f * t);
    }
    linie(f, p, 18, 2);
    umfaerben(f, 1, ROT);
    gestrichelt(f, P(150, 40), P(240, 40), 1);
    gestrichelt(f, P(150, 70), P(240, 70), 1);
    beschriftung(f, "bauchig", 168, 88, ROT);
}

void mech_fehler_parallel(lv_obj_t *f)
{
    fehler_welle(f);
    rechteck(f, 150, 31, 90, 30);
    randfarbe(f, ROT);
    gestrichelt(f, P(150, 46), P(276, 46), 1);
    umfaerben(f, 1, ROT);
    masspfeil(f, P(258, 46), P(258, 55), GELB);
    beschriftung(f, "e", 264, 58, GELB);
    beschriftung(f, "parallel verschoben", 100, 92, GELB);
}

// Welle auf zwei Prismen, mit dickem Absatz in der Mitte
static void welle_auf_prismen(lv_obj_t *f)
{
    prisma(f, 60, 84);
    prisma(f, 220, 84);
    zylinder(f, 20, 66, 90, 24);
    zylinder(f, 110, 56, 70, 44);
    zylinder(f, 180, 66, 90, 24);
    mittellinie(f, 10, 276, 78);
    beschriftung(f, "Prisma", 2, 30, GRAU);
    farbpfeil(f, P(30, 48), P(50, 80), GRAU);
}

void mech_rundlauf(lv_obj_t *f)
{
    welle_auf_prismen(f);
    messuhr(f, 145, 14, 145, 56);
    beschriftung(f, "Messuhr", 160, 4, GELB);
    beschriftung(f, "radial", 160, 24, GELB);
    bogen(f, 274, 78, 6, 16, -90, 200, ROT);
}

void mech_planlauf(lv_obj_t *f)
{
    welle_auf_prismen(f);
    messuhr(f, 210, 14, 182, 60);
    beschriftung(f, "Messuhr", 222, 4, GELB);
    beschriftung(f, "axial", 222, 24, GELB);
    farbpfeil(f, P(210, 48), P(186, 48), GELB);
    bogen(f, 274, 78, 6, 16, -90, 200, ROT);
}

// Welle im Querschnitt im Prisma, Endmaß in der Nut zeigt nach
// rechts (rechts = true) oder links
static void symmetrie_ansicht(lv_obj_t *f, int cx, bool rechts)
{
    int cy = 62;
    linie(f, { P(cx - 40, cy + 4), P(cx, cy + 44), P(cx + 40, cy + 4) }, 2);
    umfaerben(f, 1, GRAU);
    kreis(f, cx, cy, 28);
    // Endmaß in der Nut, waagrecht
    int x = rechts ? cx + 16 : cx - 48;
    rechteck(f, x, cy - 6, 32, 12, 1, true);
    lv_obj_set_style_bg_color(lv_obj_get_child(f, -1), lv_color_hex(GELB), 0);
    // Messuhr tastet das Endmaß von oben
    int mx = rechts ? cx + 38 : cx - 38;
    messuhr(f, mx, 14, mx, cy - 6);
}

void mech_symmetrie(lv_obj_t *f)
{
    symmetrie_ansicht(f, 64, true);
    symmetrie_ansicht(f, 212, false);
    bogen(f, 138, 50, 16, 16, -150, 150, ROT);
    beschriftung(f, "180°", 122, 76, ROT);
    beschriftung(f, "Endmaß", 2, 0, GELB);
}

void mech_achse_fest(lv_obj_t *f)
{
    schraffur(f, 20, 14, 18, 80);
    schraffur(f, 242, 14, 18, 80);
    zylinder(f, 10, 47, 260, 16);
    randfarbe(f, BLAU);

    // Laufrad mit Lagern auf der Achse
    rechteck(f, 104, 14, 72, 80);
    kreis(f, 116, 41, 4, nullptr, 1);
    kreis(f, 164, 41, 4, nullptr, 1);
    kreis(f, 116, 69, 4, nullptr, 1);
    kreis(f, 164, 69, 4, nullptr, 1);
    rechteck(f, 98, 96, 84, 8, 1, true);
    beschriftung(f, "Laufrad", 112, 0, GELB);
    beschriftung(f, "Schiene", 192, 94, GRAU);
    beschriftung(f, "steht", 46, 70, BLAU);
}

void mech_gelenkbolzen(lv_obj_t *f)
{
    schraffur(f, 4, 6, 12, 98);
    // Lagerbock: zwei Gabelarme
    schraffur(f, 16, 10, 90, 24);
    schraffur(f, 16, 76, 90, 24);
    // Gelenkstück zwischen den Armen
    rechteck(f, 46, 38, 228, 34);
    beschriftung(f, "Gelenkstück", 130, 46);
    // Bolzen senkrecht durch alles
    rechteck(f, 60, 2, 18, 106);
    randfarbe(f, GELB);
    beschriftung(f, "Bolzen", 84, 0, GELB);
    beschriftung(f, "Lagerbock", 112, 86, GRAU);
}

void mech_achse_umlaufend(lv_obj_t *f)
{
    zylinder(f, 8, 48, 264, 14);
    randfarbe(f, BLAU);
    // Räder fest auf der Achse
    rechteck(f, 64, 12, 14, 86, 2, true);
    rechteck(f, 202, 12, 14, 86, 2, true);
    // Lager außen
    lager_um(f, 14, 48, 30, 14);
    lager_um(f, 236, 48, 30, 14);
    beschriftung(f, "Lager", 8, 2, GRAU);
    beschriftung(f, "Lager", 226, 2, GRAU);
    beschriftung(f, "Rad", 84, 84);
    beschriftung(f, "Rad", 172, 84);
    bogen(f, 140, 55, 8, 20, -90, 200, ROT);
    beschriftung(f, "dreht mit", 108, 0, ROT);
}


// ============================================================
// TOLERANZEN UND PASSUNGEN
// ============================================================

// Toleranzfelder von Bohrung und Welle mit allen Abmaßen
void mech_toleranzfeld(lv_obj_t *f)
{
    constexpr int NL = 58;   // Nulllinie
    nulllinie(f, NL);
    beschriftung(f, "Nulllinie = N", 170, NL - 20, GRAU);

    // Bohrung: Feld über der Nulllinie
    feld(f, 46, 14, 60, 26, BLAU);
    beschriftung(f, "TB", 64, 18);
    beschriftung(f, "Bohrung", 44, -4, BLAU);
    farbpfeil(f, P(36, NL), P(36, 14), BLAU);
    beschriftung(f, "ES", 12, 22, BLAU);
    farbpfeil(f, P(116, NL), P(116, 40), BLAU);
    beschriftung(f, "EI", 122, 36, BLAU);

    // Welle: Feld unter der Nulllinie
    feld(f, 160, 70, 60, 24, ORANGE);
    beschriftung(f, "Tw", 180, 73);
    beschriftung(f, "Welle", 168, 94, ORANGE);
    farbpfeil(f, P(150, NL), P(150, 70), ORANGE);
    beschriftung(f, "es", 128, 62, ORANGE);
    farbpfeil(f, P(230, NL), P(230, 94), ORANGE);
    beschriftung(f, "ei", 238, 70, ORANGE);
}

// 36 +0,5 / -0,1 mit Erklärung
void mech_masstoleranz(lv_obj_t *f)
{
    gross(f, "36", 40, 36, GELB);
    beschriftung(f, "+0,5", 70, 28);
    beschriftung(f, "-0,1", 70, 52);

    beschriftung(f, "Nennmaß N", 8, 86, GELB);
    farblinie(f, { P(50, 84), P(52, 62) }, GELB, 1);
    beschriftung(f, "oberes Abmaß ES", 130, 14);
    farblinie(f, { P(128, 22), P(106, 36) }, 0xFFFFFF, 1);
    beschriftung(f, "unteres Abmaß EI", 130, 66);
    farblinie(f, { P(128, 72), P(106, 60) }, 0xFFFFFF, 1);
}

// Ø50 H7: was die drei Teile bedeuten
void mech_passungsangabe(lv_obj_t *f)
{
    gross(f, "50", 88, 4, GELB);
    gross(f, "H", 132, 4, BLAU);
    gross(f, "7", 162, 4, ORANGE);

    farblinie(f, { P(100, 32), P(36, 62) }, GELB, 1);
    farblinie(f, { P(138, 32), P(138, 42) }, BLAU, 1);
    farblinie(f, { P(168, 32), P(230, 62) }, ORANGE, 1);

    beschriftung(f, "Nennmaß", 4, 66, GELB);
    beschriftung(f, "50 mm", 14, 86, GRAU);
    beschriftung(f, "Grundabmaß", 96, 44, BLAU);
    beschriftung(f, "Lage", 122, 62, GRAU);
    beschriftung(f, "Toleranzgrad", 188, 66, ORANGE);
    beschriftung(f, "Größe", 210, 86, GRAU);
}

// Lage der Toleranzfelder: Bohrungen A ... ZC, Wellen a ... zc
void mech_lage_felder(lv_obj_t *f)
{
    constexpr int NL = 46;
    nulllinie(f, NL);
    beschriftung(f, "0", 136, NL - 22, GRAU);

    // Bohrungen (große Buchstaben): von weit oben bis weit unten
    static const char *const B[] = { "A", "D", "F", "H", "K", "N", "S", "Z" };
    static const int B_OBEN[]    = { 4, 14, 24, 34, 40, 46, 56, 66 };
    for (int i = 0; i < 8; i++)
    {
        feld(f, 6 + 16 * i, B_OBEN[i], 12, 12, BLAU);
        beschriftung(f, B[i], 8 + 16 * i, 80, BLAU);
    }

    // Wellen (kleine Buchstaben): von weit unten bis weit oben
    static const char *const W[] = { "a", "d", "f", "h", "k", "n", "s", "z" };
    static const int W_OBEN[]    = { 68, 58, 50, 46, 40, 34, 24, 10 };
    for (int i = 0; i < 8; i++)
    {
        feld(f, 150 + 16 * i, W_OBEN[i], 12, 12, ORANGE);
        beschriftung(f, W[i], 154 + 16 * i, 80, ORANGE);
    }

    beschriftung(f, "Bohrungen", 24, 94, BLAU);
    beschriftung(f, "Wellen", 180, 94, ORANGE);
}

// Zwei Toleranzfelder für die Passungsarten: Bohrung links, Welle
// in der Mitte, rechts ist Platz für Text und Maßpfeile.
//
//   N - - [Bohrung] - - - - - - - - - - - - -
//                        [Welle]       Text
static void zwei_felder(lv_obj_t *f, int b_oben, int b_unten, int w_oben, int w_unten)
{
    constexpr int NL = 60;
    nulllinie(f, NL, 4, 200);
    feld(f, 40, b_oben, 56, b_unten - b_oben, BLAU);
    beschriftung(f, "Bohrung", 34, 94, BLAU);
    feld(f, 130, w_oben, 56, w_unten - w_oben, ORANGE);
    beschriftung(f, "Welle", 138, 94, ORANGE);
    beschriftung(f, "N", 4, NL - 18, GRAU);
    // Ober- und Unterkante der Bohrung gestrichelt bis zur Welle
    gestrichelt(f, P(96, b_oben), P(130, b_oben), 1);
    gestrichelt(f, P(96, b_unten), P(130, b_unten), 1);
    umfaerben(f, 2, BLAU);
}

void mech_spielpassung(lv_obj_t *f)
{
    zwei_felder(f, 32, 60, 70, 90);
    masspfeil(f, P(113, 60), P(113, 70), GELB);
    beschriftung(f, "immer", 206, 36, GELB);
    beschriftung(f, "Spiel", 206, 52, GELB);
}

void mech_uebergangspassung(lv_obj_t *f)
{
    zwei_felder(f, 32, 60, 42, 76);
    beschriftung(f, "Felder", 206, 22, GELB);
    beschriftung(f, "über-", 206, 38, GELB);
    beschriftung(f, "decken", 206, 54, GELB);
    beschriftung(f, "sich", 206, 70, GELB);
}

void mech_uebermasspassung(lv_obj_t *f)
{
    zwei_felder(f, 32, 60, 4, 22);
    masspfeil(f, P(113, 22), P(113, 32), GELB);
    beschriftung(f, "immer", 206, 36, GELB);
    beschriftung(f, "Übermaß", 206, 52, GELB);
}

// Grenzpassung als senkrechter Pfeil bei x von y1 nach y2
static void grenz_pfeil(lv_obj_t *f, int x, int y1, int y2, const char *name,
                        int tx, int ty, uint32_t farbe)
{
    farbpfeil(f, P(x, y1), P(x, y2), farbe);
    beschriftung(f, name, tx, ty, farbe);
}

// Kanten der Felder nach rechts bis x verlängern
static void bis_rechts(lv_obj_t *f, int x, int b_y, int w_y)
{
    gestrichelt(f, P(130, b_y), P(x + 4, b_y), 1);
    umfaerben(f, 1, BLAU);
    gestrichelt(f, P(186, w_y), P(x + 4, w_y), 1);
    umfaerben(f, 1, ORANGE);
}

void mech_grenz_spiel(lv_obj_t *f)
{
    zwei_felder(f, 32, 60, 70, 90);
    bis_rechts(f, 200, 32, 90);
    grenz_pfeil(f, 200, 32, 90, "PSH", 208, 52, GELB);
    grenz_pfeil(f, 113, 60, 70, "PSM", 96, 72, ROT);
}

void mech_grenz_uebergang(lv_obj_t *f)
{
    zwei_felder(f, 32, 60, 42, 76);
    bis_rechts(f, 200, 32, 76);
    grenz_pfeil(f, 200, 32, 76, "PSH", 208, 46, GELB);
    grenz_pfeil(f, 113, 60, 42, "PÜH", 98, 64, ROT);
}

void mech_grenz_uebermass(lv_obj_t *f)
{
    zwei_felder(f, 32, 60, 4, 22);
    grenz_pfeil(f, 113, 32, 22, "PÜM", 100, 36, GELB);
    bis_rechts(f, 200, 60, 4);
    grenz_pfeil(f, 200, 60, 4, "PÜH", 208, 26, ROT);
}

// Zahlenstrahl mit Toleranzfeld und Pfeil "hier fertigen"
static void strahl(lv_obj_t *f, int y, float von, float bis, float ziel, uint32_t farbe,
                   const char *t_von, const char *t_bis)
{
    // 39,4 mm .. 40,6 mm auf 20 .. 260 Punkte
    auto x = [](float mm) { return (int)(20 + (mm - 39.4f) * 200); };
    linie(f, { P(14, y), P(266, y) }, 1);
    feld(f, x(von), y - 6, x(bis) - x(von), 12, farbe);
    beschriftung(f, t_von, x(von) - 18, y + 8, farbe);
    beschriftung(f, t_bis, x(bis) - 18, y + 8, farbe);
    farbpfeil(f, P(x(ziel), y - 24), P(x(ziel), y - 8), GELB);
}

void mech_fertigungsmass(lv_obj_t *f)
{
    beschriftung(f, "Bohrung", 4, 2, BLAU);
    strahl(f, 32, 40.1f, 40.5f, 40.13f, BLAU, "40,1", "40,5");
    beschriftung(f, "Welle", 4, 52, ORANGE);
    strahl(f, 84, 39.5f, 39.9f, 39.87f, ORANGE, "39,5", "39,9");
    beschriftung(f, "hier fertigen", 176, 0, GELB);
}

// Zeichnung mit Toleranzrahmen (Rundheit, Rundlauf zu A)
void mech_form_lage(lv_obj_t *f)
{
    // Absatzwelle
    rechteck(f, 20, 40, 60, 56);
    rechteck(f, 80, 52, 150, 32);
    mittellinie(f, 10, 244, 68);
    beschriftung(f, "Ø40", 32, 46);
    beschriftung(f, "Ø30 k6", 130, 60);

    // Rahmen 1: Rundheit 0,01
    rechteck(f, 30, 6, 66, 20, 1);
    linie(f, { P(50, 6), P(50, 26) }, 1);
    kreis(f, 40, 16, 6, nullptr, 1);
    beschriftung(f, "0,01", 56, 8);
    farbpfeil(f, P(50, 26), P(50, 40), GELB);

    // Rahmen 2: Rundlauf 0,01 zu A
    rechteck(f, 140, 6, 86, 20, 1);
    linie(f, { P(160, 6), P(160, 26) }, 1);
    linie(f, { P(206, 6), P(206, 26) }, 1);
    pfeil(f, P(144, 22), P(156, 10), 1);
    beschriftung(f, "0,01", 166, 8);
    beschriftung(f, "A", 211, 8);
    farbpfeil(f, P(170, 26), P(170, 52), GELB);

    // Bezug A unten am großen Durchmesser
    linie(f, { P(44, 96), P(50, 104), P(56, 96) }, 1);
    beschriftung(f, "A", 62, 92, GELB);
    beschriftung(f, "ISO 2768-mK", 150, 92, GRAU);
}


// ============================================================
// FÜHRUNGEN UND KUPPLUNGEN
// ============================================================

// Flachführung: Schlitten (oben) umgreift eine rechteckige Bahn,
// rechts Nachstellleiste mit Einstellschraube, unten Schließleisten
void mech_fuehrung_flach(lv_obj_t *f)
{
    // Führungsbahn (Maschinenbett)
    schraffur(f, 70, 52, 110, 40);
    // Schlitten: umgreift die Bahn von oben und von der Seite
    linie(f, { P(50, 50), P(50, 14), P(200, 14), P(200, 50) }, 2);
    umfaerben(f, 1, BLAU);
    linie(f, { P(50, 50), P(70, 50) }, 2);
    linie(f, { P(180, 50), P(200, 50) }, 2);
    umfaerben(f, 2, BLAU);
    // Schließleisten unten
    feld(f, 50, 88, 40, 8, ORANGE);
    feld(f, 160, 88, 40, 8, ORANGE);
    // Nachstellleiste und Einstellschraube
    feld(f, 182, 54, 6, 36, GELB);
    linie(f, { P(188, 72), P(226, 72) }, 3);
    rechteck(f, 214, 66, 6, 12, 1, true);
    beschriftung(f, "Schlitten", 92, 18, BLAU);
    beschriftung(f, "Bahn", 104, 64, GRAU);
    beschriftung(f, "Nachstellleiste", 150, 0, GELB);
    farblinie(f, { P(190, 18), P(186, 54) }, GELB, 1);
    beschriftung(f, "Schraube", 210, 82);
    beschriftung(f, "Schließleisten", 72, 96, ORANGE);
}

// Schwalbenschwanzführung: schräge Flanken
void mech_fuehrung_schwalbe(lv_obj_t *f)
{
    // Bahn: unten breit, oben schmal ... Schwalbenschwanz ist oben breit
    linie(f, { P(40, 100), P(40, 70), P(90, 70), P(76, 40), P(204, 40),
               P(190, 70), P(240, 70), P(240, 100), P(40, 100) }, 2);
    umfaerben(f, 1, GRAU);
    beschriftung(f, "Bahn", 122, 72, GRAU);
    // Schlitten umgreift die schrägen Flanken
    linie(f, { P(66, 66), P(52, 36), P(52, 8), P(228, 8), P(228, 36),
               P(214, 66) }, 2);
    umfaerben(f, 1, BLAU);
    beschriftung(f, "Schlitten", 104, 14, BLAU);
    // Nachstellleiste (Keilleiste) an der rechten Flanke
    linie(f, { P(204, 40), P(212, 40), P(220, 62), P(212, 62), P(204, 40) }, 2);
    umfaerben(f, 1, GELB);
    beschriftung(f, "Keilleiste", 200, 82, GELB);
    farbpfeil(f, P(236, 82), P(216, 64), GELB);
}

// Flach-V-Führung (Drehmaschinenbett): links V, rechts flach
void mech_fuehrung_flach_v(lv_obj_t *f)
{
    // Bett
    linie(f, { P(20, 104), P(20, 50), P(60, 30), P(100, 50), P(180, 50),
               P(180, 40), P(250, 40), P(250, 104) }, 2);
    umfaerben(f, 1, GRAU);
    // Schlitten liegt oben auf
    linie(f, { P(20, 46), P(60, 26), P(100, 46), P(180, 46), P(180, 36),
               P(250, 36), P(250, 6), P(20, 6), P(20, 46) }, 2);
    umfaerben(f, 1, BLAU);
    beschriftung(f, "Schlitten", 176, 12, BLAU);
    beschriftung(f, "V-Führung", 26, 66, GELB);
    beschriftung(f, "Flachführung", 150, 66, GELB);
    farbpfeil(f, P(140, 0), P(140, 22), ROT);
    beschriftung(f, "G", 146, -2, ROT);
}

// Rundführung: Säule im Schnitt, Ausleger dreht und verschiebt sich
void mech_fuehrung_rund(lv_obj_t *f)
{
    kreis(f, 60, 56, 34);
    kreis(f, 60, 56, 22);
    randfarbe(f, BLAU);
    mittellinie(f, 20, 100, 56);
    gestrichelt(f, P(60, 16), P(60, 96), 1);
    umfaerben(f, 1, GRAU);
    // Ausleger nach rechts
    linie(f, { P(92, 44), P(270, 44) }, 2);
    linie(f, { P(92, 68), P(270, 68) }, 2);
    beschriftung(f, "Ausleger", 150, 22);
    // Schwenken um die Säule
    bogen(f, 60, 56, 44, 44, 30, -30, ROT);
    beschriftung(f, "Säule", 36, 94, BLAU);
    beschriftung(f, "schwenkt", 196, 76, ROT);
}

// Profilschienenführung: Wagen umgreift die Schiene, Kugeln
void mech_profilschiene(lv_obj_t *f)
{
    // Schiene
    linie(f, { P(104, 100), P(104, 50), P(98, 50), P(98, 38), P(182, 38),
               P(182, 50), P(176, 50), P(176, 100) }, 2);
    umfaerben(f, 1, GRAU);
    // Wagen umgreift die Schiene von oben und seitlich
    linie(f, { P(86, 76), P(86, 24), P(194, 24), P(194, 76), P(182, 76),
               P(182, 58), P(176, 58) }, 2);
    linie(f, { P(86, 76), P(98, 76), P(98, 58), P(104, 58) }, 2);
    umfaerben(f, 2, BLAU);
    // Kugeln
    kreis(f, 101, 54, 3, nullptr, 2);
    kreis(f, 179, 54, 3, nullptr, 2);
    kreis(f, 110, 34, 3, nullptr, 2);
    kreis(f, 170, 34, 3, nullptr, 2);
    beschriftung(f, "Führungswagen", 82, 2, BLAU);
    beschriftung(f, "Schiene", 196, 86, GRAU);
    beschriftung(f, "Kugeln", 210, 44, GELB);
    farbpfeil(f, P(208, 52), P(184, 54), GELB);
    // Kräfte in alle Richtungen
    farbpfeil(f, P(40, 50), P(40, 20), ROT);
    farbpfeil(f, P(40, 50), P(40, 80), ROT);
    farbpfeil(f, P(40, 50), P(16, 50), ROT);
    farbpfeil(f, P(40, 50), P(64, 50), ROT);
}

// Metallbalgkupplung: zwei Naben, dazwischen der gewellte Balg
void mech_balgkupplung(lv_obj_t *f)
{
    // Wellen
    zylinder(f, 2, 48, 50, 14);
    zylinder(f, 228, 48, 50, 14);
    mittellinie(f, 2, 278, 55);
    // Naben
    rechteck(f, 52, 24, 40, 62);
    rechteck(f, 188, 24, 40, 62);
    beschriftung(f, "Nabe", 54, 92, GRAU);
    beschriftung(f, "Nabe", 190, 92, GRAU);
    // Balg: Zickzack oben und unten
    lv_point_precise_t o[13], u[13];
    for (int i = 0; i <= 12; i++)
    {
        o[i].x = 92 + i * 8;
        o[i].y = (i % 2) ? 20 : 32;
        u[i].x = o[i].x;
        u[i].y = (i % 2) ? 90 : 78;
    }
    linie(f, o, 13, 2);
    umfaerben(f, 1, GELB);
    linie(f, u, 13, 2);
    umfaerben(f, 1, GELB);
    beschriftung(f, "Metallbalg", 106, 46, GELB);
}

// Lamellenkupplung: abwechselnd Außen- und Innenlamellen
void mech_lamellenkupplung(lv_obj_t *f)
{
    zylinder(f, 2, 48, 100, 14);
    zylinder(f, 178, 48, 100, 14);
    mittellinie(f, 2, 278, 55);
    for (int i = 0; i < 7; i++)
    {
        int x = 108 + i * 10;
        if (i % 2 == 0) feld(f, x, 14, 5, 82, BLAU);     // Außenlamelle
        else            feld(f, x, 26, 5, 58, ORANGE);   // Innenlamelle
    }
    farbpfeil(f, P(80, 30), P(104, 30), ROT);
    farbpfeil(f, P(80, 80), P(104, 80), ROT);
    beschriftung(f, "FN", 56, 22, ROT);
    beschriftung(f, "Lamellen", 104, 96, GELB);
    beschriftung(f, "Antrieb", 4, 72, GRAU);
    beschriftung(f, "Abtrieb", 206, 72, GRAU);
}


// ============================================================
// WECHSELSTROM
// ============================================================

static float sinus(float t)       { return sinf(6.2831853f * t); }
static float oszi_sinus(float t)  { return 0.75f * sinf(6.2831853f * 2.5f * t); }
static float sinus_halb(float t)  { return 0.6f * sinf(6.2831853f * t); }
static float sinus_nach(float t)  { return 0.6f * sinf(6.2831853f * t - 1.5707963f); }
static float sinus_vor(float t)   { return 0.6f * sinf(6.2831853f * t + 1.5707963f); }
static float sinus_45(float t)    { return 0.6f * sinf(6.2831853f * t - 0.7853982f); }
static float leistung_r(float t)  { float s = sinf(6.2831853f * t); return s * s; }   // 0 .. 1
static float leistung_l(float t)  { return -0.8f * sinf(2 * 6.2831853f * t); }  // u · i bei 90° nach

// Achsen für Liniendiagramme: x von x0 bis x0 + w, Nulllinie bei y0
static void achsen(lv_obj_t *f, int x0, int y0, int w, int oben, int unten, const char *xname)
{
    pfeil(f, P(x0, y0), P(x0 + w, y0), 1);
    pfeil(f, P(x0, unten), P(x0, oben), 1);
    beschriftung(f, xname, x0 + w - 6, y0 + 2, GRAU);
}

// Generator: Spule dreht sich zwischen Nord- und Südpol
void et_generator(lv_obj_t *f)
{
    feld(f, 20, 20, 40, 70, ROT);
    beschriftung(f, "N", 34, 46);
    feld(f, 160, 20, 40, 70, 0x43A047);
    beschriftung(f, "S", 175, 46);
    // Feldlinien
    for (int y = 30; y <= 80; y += 16)
    {
        gestrichelt(f, P(62, y), P(158, y), 1);
        umfaerben(f, 1, GRAU);
    }
    // Leiterschleife (schräg)
    linie(f, { P(92, 26), P(128, 36), P(128, 84), P(92, 74), P(92, 26) }, 3);
    umfaerben(f, 1, ORANGE);
    bogen(f, 110, 55, 34, 40, -60, 40, GELB);
    // Lampe außen
    linie(f, { P(110, 84), P(110, 100), P(240, 100), P(240, 70) }, 1);
    linie(f, { P(110, 26), P(110, 6), P(240, 6), P(240, 40) }, 1);
    bt_lampe(f, 240, 55, true, nullptr);
    beschriftung(f, "Spule", 212, 14, ORANGE);
}

// Sinus mit Scheitelwert, Spitze-Spitze-Wert und Periodendauer
void et_kenngroessen(lv_obj_t *f)
{
    achsen(f, 30, 55, 240, 2, 108, "t");
    beschriftung(f, "u", 14, -2, GRAU);
    kurve(f, 30, 15, 200, 80, sinus, 64, GELB);
    // û
    farbpfeil(f, P(80, 55), P(80, 16), ROT);
    beschriftung(f, "û", 84, 24, ROT);
    // uss
    gestrichelt(f, P(80, 15), P(250, 15), 1);
    gestrichelt(f, P(180, 95), P(250, 95), 1);
    umfaerben(f, 2, GRAU);
    masspfeil(f, P(246, 16), P(246, 94), BLAU);
    beschriftung(f, "uss", 252, 22, BLAU);
    // T
    masspfeil(f, P(31, 102), P(229, 102), ORANGE);
    beschriftung(f, "T", 140, 82, ORANGE);
}

// Zeigerdiagramm mit Projektion ins Liniendiagramm
void et_zeiger(lv_obj_t *f)
{
    constexpr int CX = 50, CY = 55, R = 40;
    kreis(f, CX, CY, R, nullptr, 1);
    randfarbe(f, GRAU);
    // Zeiger bei 60°
    int zx = CX + (int)(R * 0.5f), zy = CY - (int)(R * 0.866f);
    farbpfeil(f, P(CX, CY), P(zx, zy), GELB);
    bogen(f, CX, CY, 14, 14, 0, -60, BLAU, false);
    beschriftung(f, "α", 66, 38, BLAU);
    bogen(f, CX, CY, 48, 48, -100, -160, ROT);
    // Liniendiagramm
    achsen(f, 110, CY, 166, 4, 106, "α");
    kurve(f, 110, CY - R, 150, 2 * R, sinus, 48, GELB);
    // Hilfslinie: Zeigerspitze waagrecht zur Kurve bei 60° (x = 110 + 150/6)
    gestrichelt(f, P(zx, zy), P(135, zy), 1);
    gestrichelt(f, P(135, zy), P(135, CY), 1);
    umfaerben(f, 2, GRAU);
    punkt(f, 135, zy);
    beschriftung(f, "360°", 236, 34, GRAU);
}

// Oszilloskop: Raster, Sinus mit 4 Kästchen pro Periode
void et_oszi(lv_obj_t *f)
{
    oszi_raster(f, 76, 0, 200, 110, 10, 8);
    // 4 Kästchen pro Periode, 10 Kästchen breit: 2,5 Perioden.
    // Scheitel 3 von 4 Kästchen über der Mitte: 0,75
    kurve(f, 76, 0, 200, 110, oszi_sinus, 100, GELB);
    beschriftung(f, "5 ms/div", 2, 0, GRAU);
    beschriftung(f, "2 V/div", 2, 92, GRAU);
}

// Leistung am Widerstand: p immer positiv, Mittelwert P
void et_leistung_r(lv_obj_t *f)
{
    achsen(f, 20, 70, 250, 0, 108, "t");
    kurve(f, 20, 40, 230, 60, sinus_halb, 64, GELB);
    kurve(f, 20, 0, 230, 140, leistung_r, 64, ROT);
    gestrichelt(f, P(20, 35), P(250, 35), 1);
    umfaerben(f, 1, ROT);
    beschriftung(f, "p", 252, 0, ROT);
    beschriftung(f, "P (Mittel)", 190, 20, ROT);
    beschriftung(f, "u, i", 252, 46, GELB);
}

// Blindleistung an der Spule: p pendelt um die Nulllinie
void et_leistung_l(lv_obj_t *f)
{
    achsen(f, 20, 55, 250, 0, 108, "t");
    kurve(f, 20, 15, 230, 80, sinus_halb, 64, GELB);
    kurve(f, 20, 15, 230, 80, sinus_nach, 64, BLAU);
    kurve(f, 20, 15, 230, 80, leistung_l, 64, ROT);
    beschriftung(f, "u", 252, 20, GELB);
    beschriftung(f, "i", 252, 60, BLAU);
    beschriftung(f, "p", 24, 0, ROT);
}

// Rechtwinkliges Dreieck mit Bezeichnungen
void et_dreieck(lv_obj_t *f)
{
    linie(f, { P(20, 84), P(200, 84), P(200, 12), P(20, 84) }, 2);
    linie(f, { P(190, 84), P(190, 74), P(200, 74) }, 1);
    bogen(f, 20, 84, 36, 36, -21, 0, GELB, false);
    beschriftung(f, "α", 62, 68, GELB);
    beschriftung(f, "Ankathete", 80, 86, BLAU);
    beschriftung(f, "Gegen-", 206, 34, ORANGE);
    beschriftung(f, "kathete", 206, 50, ORANGE);
    beschriftung(f, "Hypotenuse", 40, 20, ROT);
}

// Zwei Kurven u (gelb) und i (blau) in einem Diagramm
static void zwei_kurven(lv_obj_t *f, float (*strom)(float), const char *text)
{
    achsen(f, 20, 55, 250, 0, 108, "t");
    kurve(f, 20, 10, 230, 90, sinus, 64, GELB);
    kurve(f, 20, 10, 230, 90, strom, 64, BLAU);
    beschriftung(f, "u", 6, 6, GELB);
    beschriftung(f, "i", 6, 26, BLAU);
    beschriftung(f, text, 140, 92, GELB);
}

void et_phase_r(lv_obj_t *f)  { zwei_kurven(f, sinus_halb, "in Phase"); }
void et_phase_l(lv_obj_t *f)  { zwei_kurven(f, sinus_nach, "i eilt 90° nach"); }
void et_phase_c(lv_obj_t *f)  { zwei_kurven(f, sinus_vor, "i eilt 90° vor"); }

// XL steigt linear mit f
void et_xl(lv_obj_t *f)
{
    achsen(f, 40, 100, 220, 2, 104, "f");
    beschriftung(f, "XL", 6, 0, GRAU);
    farblinie(f, { P(40, 100), P(240, 12) }, GELB, 2);
    beschriftung(f, "XL = 2πfL", 150, 70, GELB);
}

// XC fällt mit f (Hyperbel)
void et_xc(lv_obj_t *f)
{
    achsen(f, 40, 100, 220, 2, 104, "f");
    beschriftung(f, "XC", 6, 0, GRAU);
    lv_point_precise_t p[20];
    for (int i = 0; i < 20; i++)
    {
        float x = 48 + i * 10;
        p[i].x = x;
        p[i].y = 100 - 900.0f / (x - 30);
    }
    linie(f, p, 20, 2);
    umfaerben(f, 1, GELB);
    beschriftung(f, "XC = 1 / (2πfC)", 130, 50, GELB);
}

// Ersatzschaltbild reale Spule: R in Reihe mit L
void et_esb_spule(lv_obj_t *f)
{
    linie(f, { P(20, 55), P(70, 55) });
    bt_widerstand(f, 90, 55, false, "R");
    linie(f, { P(110, 55), P(150, 55) });
    bt_spule(f, 170, 55, false, "L");
    linie(f, { P(190, 55), P(260, 55) });
    punkt(f, 20, 55);
    punkt(f, 260, 55);
    beschriftung(f, "Verluste", 64, 80, ROT);
    beschriftung(f, "ideale Spule", 130, 80, GELB);
}

// Ersatzschaltbild realer Kondensator: R parallel zu C
void et_esb_kondensator(lv_obj_t *f)
{
    linie(f, { P(20, 55), P(90, 55) });
    linie(f, { P(190, 55), P(260, 55) });
    linie(f, { P(90, 25), P(90, 85) });
    linie(f, { P(190, 25), P(190, 85) });
    linie(f, { P(90, 25), P(120, 25) });
    bt_kondensator(f, 140, 25, false, nullptr);
    linie(f, { P(160, 25), P(190, 25) });
    linie(f, { P(90, 85), P(120, 85) });
    bt_widerstand(f, 140, 85, false, nullptr);
    linie(f, { P(160, 85), P(190, 85) });
    punkt(f, 90, 55);
    punkt(f, 190, 55);
    beschriftung(f, "C", 204, 14, GELB);
    beschriftung(f, "R (Verluste)", 196, 72, ROT);
}

// Phasenwinkel: Versatz Δt zwischen den Nulldurchgängen
void et_phasenwinkel(lv_obj_t *f)
{
    achsen(f, 20, 50, 250, 0, 100, "t");
    kurve(f, 20, 10, 230, 80, sinus, 64, GELB);
    kurve(f, 20, 10, 230, 80, sinus_45, 64, BLAU);
    // Nulldurchgang u bei x = 20 + 230/2 = 135, i 1/8 Periode später
    gestrichelt(f, P(135, 50), P(135, 100), 1);
    gestrichelt(f, P(164, 50), P(164, 100), 1);
    umfaerben(f, 2, GRAU);
    masspfeil(f, P(135, 96), P(164, 96), ROT);
    beschriftung(f, "Δt", 170, 88, ROT);
    masspfeil(f, P(21, 104), P(249, 104), ORANGE);
    beschriftung(f, "T", 60, 84, ORANGE);
}

// Leistungsdreieck: P waagrecht, Q senkrecht, S schräg
void et_leistungsdreieck(lv_obj_t *f)
{
    farbpfeil(f, P(30, 84), P(200, 84), ROT);
    farbpfeil(f, P(200, 84), P(200, 12), 0x43A047);
    farbpfeil(f, P(30, 84), P(200, 12), BLAU);
    bogen(f, 30, 84, 40, 40, -23, 0, GELB, false);
    beschriftung(f, "φ", 76, 66, GELB);
    beschriftung(f, "P (W)", 96, 86, ROT);
    beschriftung(f, "Q (var)", 206, 40, 0x43A047);
    beschriftung(f, "S (VA)", 70, 22, BLAU);
}


// ============================================================
// FERTIGUNG
// ============================================================

// Kästchen mit Text
static void station(lv_obj_t *f, int x, int y, const char *text, uint32_t farbe)
{
    feld(f, x, y, 34, 22, farbe);
    beschriftung(f, text, x + 9, y + 2);
}

// Werkstattfertigung: gleiche Maschinen zusammen, Weg kreuz und quer
void fert_werkstatt(lv_obj_t *f)
{
    rechteck(f, 4, 4, 84, 58, 1);
    rechteck(f, 98, 4, 84, 58, 1);
    rechteck(f, 192, 4, 84, 58, 1);
    station(f, 8, 26, "D", BLAU);
    station(f, 48, 26, "D", BLAU);
    station(f, 102, 26, "F", ORANGE);
    station(f, 142, 26, "F", ORANGE);
    station(f, 196, 26, "B", 0x43A047);
    station(f, 236, 26, "B", 0x43A047);
    beschriftung(f, "Drehen", 18, 6, GRAU);
    beschriftung(f, "Fräsen", 114, 6, GRAU);
    beschriftung(f, "Bohren", 210, 6, GRAU);
    // Weg eines Teils: hin und her
    linie(f, { P(25, 50), P(25, 68), P(160, 68), P(160, 50) }, 2);
    linie(f, { P(160, 68), P(160, 76), P(250, 76), P(250, 50) }, 2);
    linie(f, { P(250, 76), P(250, 84), P(65, 84), P(65, 50) }, 2);
    umfaerben(f, 3, ROT);
    beschriftung(f, "lange Wege", 100, 88, ROT);
}

// Fließfertigung: Maschinen in einer Linie
void fert_fliess(lv_obj_t *f)
{
    station(f, 8, 40, "D", BLAU);
    station(f, 62, 40, "F", ORANGE);
    station(f, 116, 40, "B", 0x43A047);
    station(f, 170, 40, "S", GRAU);
    station(f, 224, 40, "M", GELB);
    for (int i = 0; i < 4; i++)
    {
        farbpfeil(f, P(42 + 54 * i, 51), P(62 + 54 * i, 51), ROT);
    }
    beschriftung(f, "Reihenfolge der Arbeitsgänge", 24, 80, GELB);
    beschriftung(f, "Rohteil", 4, 12, GRAU);
    beschriftung(f, "fertig", 220, 12, GRAU);
}

// Gruppenfertigung: zwei Fertigungsinseln
void fert_gruppe(lv_obj_t *f)
{
    rechteck(f, 4, 6, 126, 74, 1);
    rechteck(f, 150, 6, 126, 74, 1);
    station(f, 12, 30, "D", BLAU);
    station(f, 50, 30, "F", ORANGE);
    station(f, 88, 30, "B", 0x43A047);
    station(f, 158, 30, "D", BLAU);
    station(f, 196, 30, "S", GRAU);
    station(f, 234, 30, "B", 0x43A047);
    beschriftung(f, "Insel 1", 36, 8, GELB);
    beschriftung(f, "Insel 2", 182, 8, GELB);
    beschriftung(f, "Team", 48, 58, GRAU);
    beschriftung(f, "Team", 194, 58, GRAU);
    feld(f, 104, 88, 72, 20, ROT);
    beschriftung(f, "Montage", 112, 89);
    farbpfeil(f, P(67, 80), P(104, 96), ROT);
    farbpfeil(f, P(213, 80), P(176, 96), ROT);
}


// ============================================================
// POLITIK
// ============================================================

// Grundgesetz in der Mitte: Menschenbild und Staatsbild
void pol_grundgesetz(lv_obj_t *f)
{
    kreis(f, 80, 55, 44);
    randfarbe(f, GELB);
    beschriftung(f, "Art. 1", 58, 18, GELB);
    beschriftung(f, "Menschen-", 46, 38);
    beschriftung(f, "würde", 60, 54);
    beschriftung(f, "GG", 70, 72, GELB);
    farbpfeil(f, P(124, 40), P(170, 20), BLAU);
    farbpfeil(f, P(124, 70), P(170, 90), ORANGE);
    beschriftung(f, "Menschenbild", 172, 8, BLAU);
    beschriftung(f, "Staatsbild", 172, 82, ORANGE);
}

// Grundrechte als Haus: Art. 1 oben, drei Säulen, Art. 79 unten
void pol_grundrechte(lv_obj_t *f)
{
    feld(f, 20, 2, 240, 22, GELB);
    beschriftung(f, "Art. 1 Menschenwürde", 64, 4, 0x101820);
    feld(f, 28, 30, 68, 50, BLAU);
    feld(f, 106, 30, 68, 50, ORANGE);
    feld(f, 184, 30, 68, 50, 0x43A047);
    beschriftung(f, "Freiheit", 34, 46);
    beschriftung(f, "Schutz", 118, 46);
    beschriftung(f, "Gleich-", 192, 38);
    beschriftung(f, "heit", 202, 54);
    feld(f, 20, 86, 240, 22, GRAU);
    beschriftung(f, "Art. 79 (3) Ewigkeit", 64, 88);
}


// ------------------------------------------------------------
// Namen der Bilder
// ------------------------------------------------------------

extern const BildEintrag BILDER_MECHATRONIK[] =
{
    { "mech.foerderband", mech_foerderband },
    { "mech.biegung", mech_biegung },
    { "mech.torsion", mech_torsion },
    { "mech.welle_glatt", mech_welle_glatt },
    { "mech.welle_abgesetzt", mech_welle_abgesetzt },
    { "mech.kurbelwelle", mech_kurbelwelle },
    { "mech.gelenkwelle", mech_gelenkwelle },
    { "mech.welle_biegsam", mech_welle_biegsam },
    { "mech.kerbe", mech_kerbe },
    { "mech.stirnzapfen", mech_stirnzapfen },
    { "mech.halszapfen", mech_halszapfen },
    { "mech.kugelzapfen", mech_kugelzapfen },
    { "mech.spurzapfen", mech_spurzapfen },
    { "mech.fehler_winkel", mech_fehler_winkel },
    { "mech.fehler_bauchig", mech_fehler_bauchig },
    { "mech.fehler_parallel", mech_fehler_parallel },
    { "mech.rundlauf", mech_rundlauf },
    { "mech.planlauf", mech_planlauf },
    { "mech.symmetrie", mech_symmetrie },
    { "mech.achse_fest", mech_achse_fest },
    { "mech.gelenkbolzen", mech_gelenkbolzen },
    { "mech.achse_umlaufend", mech_achse_umlaufend },
    { "mech.toleranzfeld", mech_toleranzfeld },
    { "mech.masstoleranz", mech_masstoleranz },
    { "mech.passungsangabe", mech_passungsangabe },
    { "mech.lage_felder", mech_lage_felder },
    { "mech.spielpassung", mech_spielpassung },
    { "mech.uebergangspassung", mech_uebergangspassung },
    { "mech.uebermasspassung", mech_uebermasspassung },
    { "mech.grenz_spiel", mech_grenz_spiel },
    { "mech.grenz_uebergang", mech_grenz_uebergang },
    { "mech.grenz_uebermass", mech_grenz_uebermass },
    { "mech.fertigungsmass", mech_fertigungsmass },
    { "mech.form_lage", mech_form_lage },
    { "mech.fuehrung_flach", mech_fuehrung_flach },
    { "mech.fuehrung_schwalbe", mech_fuehrung_schwalbe },
    { "mech.fuehrung_flach_v", mech_fuehrung_flach_v },
    { "mech.fuehrung_rund", mech_fuehrung_rund },
    { "mech.profilschiene", mech_profilschiene },
    { "mech.balgkupplung", mech_balgkupplung },
    { "mech.lamellenkupplung", mech_lamellenkupplung },
    { "et.generator", et_generator },
    { "et.kenngroessen", et_kenngroessen },
    { "et.zeiger", et_zeiger },
    { "et.oszi", et_oszi },
    { "et.leistung_r", et_leistung_r },
    { "et.leistung_l", et_leistung_l },
    { "et.dreieck", et_dreieck },
    { "et.phase_r", et_phase_r },
    { "et.phase_l", et_phase_l },
    { "et.phase_c", et_phase_c },
    { "et.xl", et_xl },
    { "et.xc", et_xc },
    { "et.esb_spule", et_esb_spule },
    { "et.esb_kondensator", et_esb_kondensator },
    { "et.phasenwinkel", et_phasenwinkel },
    { "et.leistungsdreieck", et_leistungsdreieck },
    { "fert.werkstatt", fert_werkstatt },
    { "fert.fliess", fert_fliess },
    { "fert.gruppe", fert_gruppe },
    { "pol.grundgesetz", pol_grundgesetz },
    { "pol.grundrechte", pol_grundrechte },
};

extern const int ANZAHL_BILDER_MECHATRONIK = ANZAHL_VON(BILDER_MECHATRONIK);
