// ============================================================
// BILDER: SCHALTUNG
//
// Automatisch erzeugt von SD_Version/Werkzeuge/aus_altem_projekt.py
// aus schaltungen.cpp des alten Projekts. Die Textdateien auf der SD-Karte
// rufen die Bilder über ihren Namen auf, z. B.
//   bild: schaltung.s_ohm
// Neue Bilder: Funktion hier schreiben und unten eintragen.
// ============================================================

#include "bilder.h"
#include "screens.h"
#include "zeichnen.h"


// ------------------------------------------------------------
// Hilfen für die Zeichnungen
// ------------------------------------------------------------

constexpr int16_t OBEN  = 30;    // obere Leitung
constexpr int16_t UNTEN = 100;   // untere Leitung
constexpr int16_t MITTE = 65;    // senkrechte Bauteile (Anschlüsse bei 45 und 85)

static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }

// Batterie links, mit Leitungen bis zur oberen und unteren Linie.
// Die Leitungen nach rechts zeichnet jede Schaltung selbst ab x = 30.
static void batterie_links(lv_obj_t *f, const char *spannung)
{
    bt_batterie(f, 30, MITTE, true, spannung);
    linie(f, { P(30, MITTE - 20), P(30, OBEN) });
    linie(f, { P(30, MITTE + 20), P(30, UNTEN) });
}

// Senkrechtes Bauteil bei x mit Leitungen nach oben und unten
// bis zu den beiden Linien (die Linien selbst zeichnet man extra)
static void stiele(lv_obj_t *f, int x)
{
    linie(f, { P(x, OBEN), P(x, MITTE - 20) });
    linie(f, { P(x, MITTE + 20), P(x, UNTEN) });
}

// Untere Leitung von ganz links bis x
static void unten_bis(lv_obj_t *f, int x)
{
    linie(f, { P(30, UNTEN), P(x, UNTEN) });
}

// Pfeil für die Stromrichtung mit Beschriftung darüber
static void strompfeil(lv_obj_t *f, int x, int y, const char *text)
{
    pfeil(f, P(x - 14, y), P(x + 14, y));
    beschriftung(f, text, x - 14, y - 22, COLOR_HIGHLIGHT);
}


// ------------------------------------------------------------
// Die Schaltungen
// ------------------------------------------------------------

static void s_ohm(lv_obj_t *f)
{
    batterie_links(f, "9 V");
    bt_widerstand(f, 230, MITTE, true, "470 Ω");
    linie(f, { P(30, OBEN), P(230, OBEN) });
    stiele(f, 230);
    unten_bis(f, 230);
    strompfeil(f, 130, OBEN, "I = ?");
}

static void s_led(lv_obj_t *f)
{
    batterie_links(f, "5 V");
    bt_widerstand(f, 130, OBEN, false, "Rv = ?");
    bt_led(f, 230, MITTE, NACH_UNTEN, "LED");
    linie(f, { P(30, OBEN), P(110, OBEN) });
    linie(f, { P(150, OBEN), P(230, OBEN) });
    stiele(f, 230);
    unten_bis(f, 230);
}

static void s_reihe(lv_obj_t *f)
{
    batterie_links(f, "12 V");
    bt_widerstand(f, 110, OBEN, false, "R1 100 Ω");
    bt_widerstand(f, 200, OBEN, false, "R2 200 Ω");
    linie(f, { P(30, OBEN), P(90, OBEN) });
    linie(f, { P(130, OBEN), P(180, OBEN) });
    linie(f, { P(220, OBEN), P(260, OBEN), P(260, UNTEN) });
    unten_bis(f, 260);
}

static void s_parallel(lv_obj_t *f)
{
    batterie_links(f, "12 V");
    bt_widerstand(f, 150, MITTE, true, "100 Ω");
    bt_widerstand(f, 230, MITTE, true, "300 Ω");
    linie(f, { P(30, OBEN), P(230, OBEN) });
    stiele(f, 150);
    stiele(f, 230);
    unten_bis(f, 230);
    punkt(f, 150, OBEN);
    punkt(f, 150, UNTEN);
    beschriftung(f, "R1", 122, 52);
    beschriftung(f, "R2", 202, 52);
}

static void s_teiler(lv_obj_t *f)
{
    batterie_links(f, "9 V");
    bt_widerstand(f, 120, OBEN, false, "R1 10 kΩ");
    bt_widerstand(f, 200, MITTE, true, "R2");
    bt_rund(f, 260, MITTE, true, "V");
    linie(f, { P(30, OBEN), P(100, OBEN) });
    linie(f, { P(140, OBEN), P(260, OBEN) });
    stiele(f, 200);
    stiele(f, 260);
    unten_bis(f, 260);
    punkt(f, 200, OBEN);
    punkt(f, 200, UNTEN);
    beschriftung(f, "20 kΩ", 150, 74);
}

static void s_leistung(lv_obj_t *f)
{
    batterie_links(f, "12 V");
    bt_lampe(f, 230, MITTE, true, "P = ?");
    linie(f, { P(30, OBEN), P(230, OBEN) });
    stiele(f, 230);
    unten_bis(f, 230);
    strompfeil(f, 130, OBEN, "I = 0,5 A");
}

static void s_messen(lv_obj_t *f)
{
    batterie_links(f, "9 V");
    bt_rund(f, 110, OBEN, false, "A");
    bt_lampe(f, 200, MITTE, true, nullptr);
    bt_rund(f, 260, MITTE, true, "V");
    linie(f, { P(30, OBEN), P(90, OBEN) });
    linie(f, { P(130, OBEN), P(260, OBEN) });
    stiele(f, 200);
    stiele(f, 260);
    unten_bis(f, 260);
    punkt(f, 200, OBEN);
    punkt(f, 200, UNTEN);
}

// Transistor schaltet eine Last: Plus oben, Masse unten
static void transistor_grundgeruest(lv_obj_t *f, const char *plus)
{
    // Plus-Schiene oben
    beschriftung(f, plus, 100, 0);
    linie(f, { P(150, 8), P(250, 8) });

    // Transistor, Basiswiderstand, GPIO
    bt_npn(f, 180, 74, "T1");
    bt_widerstand(f, 120, 74, false, "Rb");
    linie(f, { P(140, 74), P(160, 74) });
    linie(f, { P(60, 74), P(100, 74) });
    punkt(f, 60, 74);
    beschriftung(f, "GPIO", 4, 65);
    bt_masse(f, 190, 94);
}

static void s_transistor(lv_obj_t *f)
{
    transistor_grundgeruest(f, "+5 V");
    bt_rund(f, 190, 34, true, "M");
    linie(f, { P(190, 8), P(190, 14) });
}

static void s_relais(lv_obj_t *f)
{
    transistor_grundgeruest(f, "+5 V");
    bt_relais(f, 190, 34, true, nullptr);
    bt_diode(f, 240, 34, NACH_OBEN, nullptr);
    linie(f, { P(190, 8), P(190, 14) });
    linie(f, { P(240, 8), P(240, 14) });
    linie(f, { P(190, 54), P(240, 54) });
    punkt(f, 190, 54);
    punkt(f, 190, 8);
    beschriftung(f, "K1", 162, 25);
    beschriftung(f, "D1", 252, 25);
}

static void s_pullup(lv_obj_t *f)
{
    beschriftung(f, "+3,3 V", 46, 0);
    linie(f, { P(100, 8), P(140, 8) });
    bt_widerstand(f, 120, 28, true, "10 kΩ");
    linie(f, { P(120, 48), P(120, 52) });
    bt_taster(f, 120, 72, true, "S1");
    bt_masse(f, 120, 92);
    linie(f, { P(120, 50), P(190, 50) });
    punkt(f, 120, 50);
    beschriftung(f, "GPIO", 196, 41, COLOR_HIGHLIGHT);
}

static void s_rc(lv_obj_t *f)
{
    batterie_links(f, "9 V");
    bt_schalter(f, 90, OBEN, false, "S1");
    bt_widerstand(f, 160, OBEN, false, "10 kΩ");
    bt_kondensator(f, 220, MITTE, true, "100 µF");
    linie(f, { P(30, OBEN), P(70, OBEN) });
    linie(f, { P(110, OBEN), P(140, OBEN) });
    linie(f, { P(180, OBEN), P(220, OBEN) });
    stiele(f, 220);
    unten_bis(f, 220);
}

static void s_zdiode(lv_obj_t *f)
{
    batterie_links(f, "12 V");
    bt_widerstand(f, 130, OBEN, false, "Rv = ?");
    bt_zdiode(f, 220, MITTE, NACH_OBEN, "5,1 V");
    linie(f, { P(30, OBEN), P(110, OBEN) });
    linie(f, { P(150, OBEN), P(220, OBEN) });
    stiele(f, 220);
    unten_bis(f, 220);
}

static void s_ldr(lv_obj_t *f)
{
    beschriftung(f, "+5 V", 60, 0);
    linie(f, { P(100, 8), P(140, 8) });
    bt_ldr(f, 120, 28, true, "LDR");
    linie(f, { P(120, 48), P(120, 52) });
    bt_widerstand(f, 120, 72, true, "10 kΩ");
    bt_masse(f, 120, 92);
    linie(f, { P(120, 50), P(190, 50) });
    punkt(f, 120, 50);
    beschriftung(f, "Uaus", 196, 41, COLOR_HIGHLIGHT);
}

static void s_verpol(lv_obj_t *f)
{
    batterie_links(f, "9 V");
    bt_diode(f, 130, OBEN, NACH_RECHTS, "D1");
    bt_lampe(f, 230, MITTE, true, nullptr);
    linie(f, { P(30, OBEN), P(110, OBEN) });
    linie(f, { P(150, OBEN), P(230, OBEN) });
    stiele(f, 230);
    unten_bis(f, 230);
}

static void s_zwei_leds(lv_obj_t *f)
{
    batterie_links(f, "9 V");
    bt_widerstand(f, 100, OBEN, false, "Rv = ?");
    bt_led(f, 180, OBEN, NACH_RECHTS, nullptr);
    bt_led(f, 250, MITTE, NACH_UNTEN, nullptr);
    linie(f, { P(30, OBEN), P(80, OBEN) });
    linie(f, { P(120, OBEN), P(160, OBEN) });
    linie(f, { P(200, OBEN), P(250, OBEN) });
    stiele(f, 250);
    unten_bis(f, 250);
}

static void s_kondensatoren(lv_obj_t *f)
{
    batterie_links(f, "5 V");
    bt_kondensator(f, 140, MITTE, true, "10 µF");
    bt_kondensator(f, 220, MITTE, true, "22 µF");
    linie(f, { P(30, OBEN), P(220, OBEN) });
    stiele(f, 140);
    stiele(f, 220);
    unten_bis(f, 220);
    punkt(f, 140, OBEN);
    punkt(f, 140, UNTEN);
}

static void s_und(lv_obj_t *f)
{
    batterie_links(f, "9 V");
    bt_schalter(f, 100, OBEN, false, "S1");
    bt_schalter(f, 180, OBEN, false, "S2");
    bt_lampe(f, 250, MITTE, true, nullptr);
    linie(f, { P(30, OBEN), P(80, OBEN) });
    linie(f, { P(120, OBEN), P(160, OBEN) });
    linie(f, { P(200, OBEN), P(250, OBEN) });
    stiele(f, 250);
    unten_bis(f, 250);
}

static void s_oder(lv_obj_t *f)
{
    batterie_links(f, "9 V");
    bt_schalter(f, 130, OBEN, false, "S1");
    bt_schalter(f, 130, 62, false, nullptr);
    beschriftung(f, "S2", 122, 66);
    // Verzweigung links und rechts
    linie(f, { P(30, OBEN), P(110, OBEN) });
    linie(f, { P(80, OBEN), P(80, 62), P(110, 62) });
    linie(f, { P(150, 62), P(180, 62), P(180, OBEN) });
    linie(f, { P(150, OBEN), P(250, OBEN) });
    punkt(f, 80, OBEN);
    punkt(f, 180, OBEN);
    bt_lampe(f, 250, MITTE, true, nullptr);
    stiele(f, 250);
    unten_bis(f, 250);
}


// --- Neue Schaltungen -----------------------------------------

// Zwei Anschlussklemmen bei x (oben und unten) mit Spannungspfeil
// dazwischen. Die Beschriftung steht links (links = true) oder
// rechts daneben.
static void klemmen(lv_obj_t *f, int x, bool links, const char *text)
{
    kreis(f, x, OBEN, 3);
    kreis(f, x, UNTEN, 3);
    pfeil(f, P(x, OBEN + 8), P(x, UNTEN - 8));
    beschriftung(f, text, links ? x - 24 : x + 8, MITTE - 8, COLOR_HIGHLIGHT);
}

static void s_gleichrichter(lv_obj_t *f)
{
    // Wechselspannungsquelle links
    bt_rund(f, 30, MITTE, true, "~");
    linie(f, { P(30, MITTE - 20), P(30, OBEN), P(80, OBEN) });
    linie(f, { P(30, MITTE + 20), P(30, UNTEN), P(80, UNTEN) });
    beschriftung(f, "12 V", 44, MITTE - 8);

    // Gleichrichter als Kasten: ~ rein, = raus
    rechteck(f, 80, 18, 44, 90);
    linie(f, { P(80, 108), P(124, 18) }, 1);
    beschriftung(f, "~", 84, 20);
    beschriftung(f, "=", 110, 86);
    beschriftung(f, "+", 130, 8);
    beschriftung(f, "-", 130, 80);

    // Glättungselko und Last
    bt_kondensator(f, 170, MITTE, true, "1000 µF");
    beschriftung(f, "+", 152, 42);
    bt_widerstand(f, 250, MITTE, true, "RL");
    linie(f, { P(124, OBEN), P(250, OBEN) });
    linie(f, { P(124, UNTEN), P(250, UNTEN) });
    stiele(f, 170);
    stiele(f, 250);
    punkt(f, 170, OBEN);
    punkt(f, 170, UNTEN);
}

static void s_regler(lv_obj_t *f)
{
    batterie_links(f, "12 V");
    rechteck(f, 105, 16, 50, 28);
    beschriftung(f, "7805", 114, 20);
    linie(f, { P(30, OBEN), P(105, OBEN) });
    linie(f, { P(155, OBEN), P(240, OBEN) });
    linie(f, { P(130, 44), P(130, UNTEN) });
    punkt(f, 130, UNTEN);
    bt_widerstand(f, 240, MITTE, true, "RL");
    stiele(f, 240);
    unten_bis(f, 240);
    strompfeil(f, 198, OBEN, "0,5 A");
}

static void s_entladen(lv_obj_t *f)
{
    bt_kondensator(f, 40, MITTE, true, "470 µF");
    beschriftung(f, "+", 20, 42);
    bt_schalter(f, 130, OBEN, false, "S1");
    bt_widerstand(f, 230, MITTE, true, "2,2 kΩ");
    linie(f, { P(40, OBEN), P(110, OBEN) });
    linie(f, { P(150, OBEN), P(230, OBEN) });
    stiele(f, 40);
    stiele(f, 230);
    linie(f, { P(40, UNTEN), P(230, UNTEN) });
}

static void s_stromteiler(lv_obj_t *f)
{
    batterie_links(f, "U = ?");
    bt_widerstand(f, 150, MITTE, true, "10 Ω");
    bt_widerstand(f, 230, MITTE, true, "40 Ω");
    linie(f, { P(30, OBEN), P(230, OBEN) });
    stiele(f, 150);
    stiele(f, 230);
    unten_bis(f, 230);
    punkt(f, 150, OBEN);
    punkt(f, 150, UNTEN);
    beschriftung(f, "R1", 122, 52);
    beschriftung(f, "R2", 202, 52);
    strompfeil(f, 96, OBEN, "0,5 A");
}

static void s_teiler_last(lv_obj_t *f)
{
    batterie_links(f, "12 V");
    bt_widerstand(f, 110, OBEN, false, "R1 10 kΩ");
    bt_widerstand(f, 170, MITTE, true, "10 kΩ");
    bt_widerstand(f, 250, MITTE, true, nullptr);
    linie(f, { P(30, OBEN), P(90, OBEN) });
    linie(f, { P(130, OBEN), P(250, OBEN) });
    stiele(f, 170);
    stiele(f, 250);
    unten_bis(f, 250);
    punkt(f, 170, OBEN);
    punkt(f, 170, UNTEN);
    beschriftung(f, "R2", 142, 52);
    beschriftung(f, "RL", 260, 52);
}

static void s_bruecke(lv_obj_t *f)
{
    batterie_links(f, "10 V");
    linie(f, { P(30, OBEN), P(210, OBEN) });
    unten_bis(f, 210);

    // Linker Zweig R1 / R2, rechter Zweig R3 / Rx
    bt_widerstand(f, 120, 50, true, "R1");
    bt_widerstand(f, 120, 80, true, "R2");
    bt_widerstand(f, 210, 50, true, "R3");
    bt_widerstand(f, 210, 80, true, "Rx");
    punkt(f, 120, OBEN);
    punkt(f, 120, UNTEN);

    // Voltmeter zwischen den beiden Mittelpunkten
    bt_rund(f, 165, MITTE, false, "V");
    linie(f, { P(120, MITTE), P(145, MITTE) });
    linie(f, { P(185, MITTE), P(210, MITTE) });
    punkt(f, 120, MITTE);
    punkt(f, 210, MITTE);
}

static void s_darlington(lv_obj_t *f)
{
    // Plus-Schiene und Lampe
    beschriftung(f, "+12 V", 146, 0);
    linie(f, { P(200, 8), P(244, 8) });
    bt_lampe(f, 220, 28, true, nullptr);
    linie(f, { P(220, 48), P(220, 54) });

    // T1 steuert T2, Kollektoren verbunden
    bt_npn(f, 170, 54, nullptr);
    bt_npn(f, 210, 74, "T2");
    linie(f, { P(180, 74), P(190, 74) });
    linie(f, { P(180, 34), P(200, 34), P(200, 51), P(220, 51) });
    punkt(f, 220, 51);
    beschriftung(f, "T1", 142, 30);
    bt_masse(f, 220, 94);

    // Basiswiderstand und GPIO
    bt_widerstand(f, 110, 54, false, "Rb");
    linie(f, { P(130, 54), P(150, 54) });
    linie(f, { P(60, 54), P(90, 54) });
    punkt(f, 60, 54);
    beschriftung(f, "GPIO", 4, 45);
}

static void s_pnp(lv_obj_t *f)
{
    beschriftung(f, "+5 V", 130, 0);
    linie(f, { P(170, 8), P(210, 8) });
    linie(f, { P(190, 8), P(190, 20) });
    bt_pnp(f, 180, 40, "T1");
    bt_lampe(f, 190, 74, true, nullptr);
    bt_masse(f, 190, 94);

    bt_widerstand(f, 120, 40, false, "Rb");
    linie(f, { P(140, 40), P(160, 40) });
    linie(f, { P(60, 40), P(100, 40) });
    punkt(f, 60, 40);
    beschriftung(f, "GPIO", 4, 31);
}

static void s_mosfet(lv_obj_t *f)
{
    beschriftung(f, "+12 V", 104, 0);
    linie(f, { P(160, 8), P(220, 8) });
    linie(f, { P(190, 8), P(190, 14) });
    bt_lampe(f, 190, 34, true, "36 W");
    bt_mosfet(f, 180, 74, false, false, "T1");
    bt_masse(f, 190, 94);

    bt_widerstand(f, 120, 74, false, "100 Ω");
    linie(f, { P(140, 74), P(160, 74) });
    linie(f, { P(60, 74), P(100, 74) });
    punkt(f, 60, 74);
    beschriftung(f, "GPIO", 4, 65);
}

static void s_tiefpass(lv_obj_t *f)
{
    klemmen(f, 40, true, "Ue");
    bt_widerstand(f, 120, OBEN, false, "1 kΩ");
    bt_kondensator(f, 180, MITTE, true, "100 nF");
    linie(f, { P(43, OBEN), P(100, OBEN) });
    linie(f, { P(140, OBEN), P(247, OBEN) });
    linie(f, { P(43, UNTEN), P(247, UNTEN) });
    stiele(f, 180);
    punkt(f, 180, OBEN);
    punkt(f, 180, UNTEN);
    klemmen(f, 250, false, "Ua");
}

static void s_hochpass(lv_obj_t *f)
{
    klemmen(f, 40, true, "Ue");
    bt_kondensator(f, 120, OBEN, false, "100 nF");
    bt_widerstand(f, 180, MITTE, true, "10 kΩ");
    linie(f, { P(43, OBEN), P(100, OBEN) });
    linie(f, { P(140, OBEN), P(247, OBEN) });
    linie(f, { P(43, UNTEN), P(247, UNTEN) });
    stiele(f, 180);
    punkt(f, 180, OBEN);
    punkt(f, 180, UNTEN);
    klemmen(f, 250, false, "Ua");
}

static void s_innenwiderstand(lv_obj_t *f)
{
    // Die echte Batterie: ideale Quelle und Ri im Kasten
    batterie_links(f, "4,5 V");
    bt_widerstand(f, 90, OBEN, false, nullptr);
    beschriftung(f, "Ri", 82, 38);
    gestrichelt(f, P(10, 12), P(118, 12), 1);
    gestrichelt(f, P(118, 12), P(118, 108), 1);
    gestrichelt(f, P(118, 108), P(10, 108), 1);
    gestrichelt(f, P(10, 108), P(10, 12), 1);

    linie(f, { P(30, OBEN), P(70, OBEN) });
    linie(f, { P(110, OBEN), P(240, OBEN) });
    bt_rund(f, 160, MITTE, true, "V");
    bt_widerstand(f, 240, MITTE, true, "4 Ω");
    stiele(f, 160);
    stiele(f, 240);
    unten_bis(f, 240);
    punkt(f, 160, OBEN);
    punkt(f, 160, UNTEN);
    beschriftung(f, "4,0 V", 174, MITTE - 8, COLOR_HIGHLIGHT);
}

static void s_led_waerme(lv_obj_t *f)
{
    batterie_links(f, "12 V");
    bt_widerstand(f, 130, OBEN, false, "470 Ω");
    bt_led(f, 230, MITTE, NACH_UNTEN, "weiß");
    linie(f, { P(30, OBEN), P(110, OBEN) });
    linie(f, { P(150, OBEN), P(230, OBEN) });
    stiele(f, 230);
    unten_bis(f, 230);
}

static void s_energie(lv_obj_t *f)
{
    batterie_links(f, "16 V");
    bt_widerstand(f, 130, OBEN, false, "100 Ω");
    bt_kondensator(f, 200, MITTE, true, "4700 µF");
    linie(f, { P(30, OBEN), P(110, OBEN) });
    linie(f, { P(150, OBEN), P(200, OBEN) });
    stiele(f, 200);
    unten_bis(f, 200);
}

static void s_akku(lv_obj_t *f)
{
    batterie_links(f, "3,7 V");
    beschriftung(f, "2000 mAh", 44, 76);
    rechteck(f, 195, 45, 60, 40);
    beschriftung(f, "ESP32", 205, 57);
    linie(f, { P(30, OBEN), P(225, OBEN), P(225, 45) });
    linie(f, { P(225, 85), P(225, UNTEN) });
    unten_bis(f, 225);
    strompfeil(f, 130, OBEN, "160 mA");
}

static void s_ntc(lv_obj_t *f)
{
    beschriftung(f, "+5 V", 60, 0);
    linie(f, { P(100, 8), P(140, 8) });
    bt_widerstand(f, 120, 28, true, "10 kΩ");
    linie(f, { P(120, 48), P(120, 52) });
    bt_ntc(f, 120, 72, true, "NTC");
    bt_masse(f, 120, 92);
    linie(f, { P(120, 50), P(190, 50) });
    punkt(f, 120, 50);
    beschriftung(f, "Uaus", 196, 41, COLOR_HIGHLIGHT);
}

static void s_pulldown(lv_obj_t *f)
{
    beschriftung(f, "+3,3 V", 46, 0);
    linie(f, { P(100, 8), P(140, 8) });
    bt_taster(f, 120, 28, true, "S1");
    linie(f, { P(120, 48), P(120, 52) });
    bt_widerstand(f, 120, 72, true, "10 kΩ");
    bt_masse(f, 120, 92);
    linie(f, { P(120, 50), P(190, 50) });
    punkt(f, 120, 50);
    beschriftung(f, "GPIO", 196, 41, COLOR_HIGHLIGHT);
}

static void s_gemischt(lv_obj_t *f)
{
    batterie_links(f, "11 V");
    bt_widerstand(f, 90, OBEN, false, "R1 100 Ω");
    bt_widerstand(f, 150, MITTE, true, "R2");
    bt_widerstand(f, 240, MITTE, true, "R3");
    linie(f, { P(30, OBEN), P(70, OBEN) });
    linie(f, { P(110, OBEN), P(240, OBEN) });
    stiele(f, 150);
    stiele(f, 240);
    unten_bis(f, 240);
    punkt(f, 150, OBEN);
    punkt(f, 150, UNTEN);
    beschriftung(f, "200 Ω", 98, 52);
    beschriftung(f, "300 Ω", 188, 52);
}


// ------------------------------------------------------------
// Namen der Bilder
// ------------------------------------------------------------

extern const BildEintrag BILDER_SCHALTUNG[] =
{
    { "schaltung.s_ohm", s_ohm },
    { "schaltung.s_led", s_led },
    { "schaltung.s_reihe", s_reihe },
    { "schaltung.s_parallel", s_parallel },
    { "schaltung.s_teiler", s_teiler },
    { "schaltung.s_leistung", s_leistung },
    { "schaltung.s_messen", s_messen },
    { "schaltung.s_transistor", s_transistor },
    { "schaltung.s_relais", s_relais },
    { "schaltung.s_pullup", s_pullup },
    { "schaltung.s_rc", s_rc },
    { "schaltung.s_zdiode", s_zdiode },
    { "schaltung.s_ldr", s_ldr },
    { "schaltung.s_verpol", s_verpol },
    { "schaltung.s_zwei_leds", s_zwei_leds },
    { "schaltung.s_kondensatoren", s_kondensatoren },
    { "schaltung.s_und", s_und },
    { "schaltung.s_oder", s_oder },
    { "schaltung.s_gleichrichter", s_gleichrichter },
    { "schaltung.s_regler", s_regler },
    { "schaltung.s_entladen", s_entladen },
    { "schaltung.s_stromteiler", s_stromteiler },
    { "schaltung.s_teiler_last", s_teiler_last },
    { "schaltung.s_bruecke", s_bruecke },
    { "schaltung.s_darlington", s_darlington },
    { "schaltung.s_pnp", s_pnp },
    { "schaltung.s_mosfet", s_mosfet },
    { "schaltung.s_tiefpass", s_tiefpass },
    { "schaltung.s_hochpass", s_hochpass },
    { "schaltung.s_innenwiderstand", s_innenwiderstand },
    { "schaltung.s_led_waerme", s_led_waerme },
    { "schaltung.s_energie", s_energie },
    { "schaltung.s_akku", s_akku },
    { "schaltung.s_ntc", s_ntc },
    { "schaltung.s_pulldown", s_pulldown },
    { "schaltung.s_gemischt", s_gemischt },
};

extern const int ANZAHL_BILDER_SCHALTUNG = ANZAHL_VON(BILDER_SCHALTUNG);
