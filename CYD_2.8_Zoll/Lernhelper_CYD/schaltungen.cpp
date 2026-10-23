// ============================================================
// ELEKTROTECHNIK: ÜBUNGSSCHALTUNGEN
//
// Jede Karte zeigt einen Schaltplan und eine Aufgabe dazu.
// Antippen deckt die Lösung mit Rechenweg auf.
//
//   +--------------------------------+
//   | <    LED mit Vorwiderstand     |
//   |     +---[Rv]---+               |
//   |    _|_         |               |
//   |    ---  5 V    V  LED          |
//   |     |          |               |
//   |     +----------+               |
//   |  Die LED braucht UF = 2 V ...  |
//   |  Tippen für die Lösung         |
//   | [< Zurück]   2 / 36 [Weiter >] |
//   +--------------------------------+
//
// Jede Schaltung hat eine eigene Zeichenfunktion. Die Fläche
// ist 280 x 110 Punkte groß. Bauteile siehe zeichnen.h.
// ============================================================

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
// Inhalte
// ------------------------------------------------------------

struct Schaltung
{
    const char *titel;
    void      (*zeichnen)(lv_obj_t *f);
    const char *aufgabe;
    const char *loesung;
};

static const Schaltung SCHALTUNGEN[] =
{
    {
        "Ohmsches Gesetz", s_ohm,
        "Eine Batterie mit 9 V treibt Strom durch einen "
        "Widerstand mit 470 Ω. Wie groß ist der Strom I?",
        "I = U / R\n"
        "I = 9 V / 470 Ω ≈ 0,019 A = 19 mA\n"
        "Merkhilfe: U = R · I (\"URI\")"
    },
    {
        "LED mit Vorwiderstand", s_led,
        "Die LED braucht UF = 2 V und I = 20 mA. Die Batterie "
        "hat 5 V. Wie groß muss der Vorwiderstand Rv sein?",
        "Am Widerstand liegen 5 V - 2 V = 3 V.\n"
        "Rv = 3 V / 0,02 A = 150 Ω\n"
        "Ohne Rv würde die LED durchbrennen."
    },
    {
        "Reihenschaltung", s_reihe,
        "R1 = 100 Ω und R2 = 200 Ω liegen in Reihe an 12 V. "
        "Berechne Rges, den Strom I und die Spannungen U1 und U2.",
        "Rges = R1 + R2 = 300 Ω\n"
        "I = 12 V / 300 Ω = 40 mA (überall gleich)\n"
        "U1 = 100 Ω · 40 mA = 4 V\n"
        "U2 = 200 Ω · 40 mA = 8 V\n"
        "Probe: 4 V + 8 V = 12 V"
    },
    {
        "Parallelschaltung", s_parallel,
        "R1 = 100 Ω und R2 = 300 Ω liegen parallel an 12 V. "
        "Berechne I1, I2, den Gesamtstrom und Rges.",
        "I1 = 12 V / 100 Ω = 120 mA\n"
        "I2 = 12 V / 300 Ω = 40 mA\n"
        "Iges = I1 + I2 = 160 mA\n"
        "Rges = 12 V / 160 mA = 75 Ω\n"
        "Rges ist kleiner als der kleinste Widerstand."
    },
    {
        "Spannungsteiler", s_teiler,
        "R1 = 10 kΩ, R2 = 20 kΩ, U = 9 V. Welche Spannung "
        "zeigt das Voltmeter an R2?",
        "U2 = U · R2 / (R1 + R2)\n"
        "U2 = 9 V · 20 kΩ / 30 kΩ = 6 V\n"
        "An R1 bleiben 3 V. Der größere Widerstand "
        "bekommt die größere Spannung."
    },
    {
        "Elektrische Leistung", s_leistung,
        "Eine Lampe an 12 V zieht 0,5 A. Wie groß ist ihre "
        "Leistung? Wie viel Energie braucht sie in 2 Stunden?",
        "P = U · I = 12 V · 0,5 A = 6 W\n"
        "W = P · t = 6 W · 2 h = 12 Wh\n"
        "Ihr Widerstand: R = U / I = 24 Ω"
    },
    {
        "Messen mit A und V", s_messen,
        "Wie werden das Amperemeter (A) und das Voltmeter (V) "
        "richtig angeschlossen, und warum?",
        "A liegt in Reihe: Der ganze Strom muss hindurch. "
        "Es hat fast 0 Ω, sonst würde es den Strom bremsen.\n"
        "V liegt parallel zur Lampe: Es vergleicht zwei "
        "Punkte. Es hat einen sehr großen Widerstand."
    },
    {
        "Transistor als Schalter", s_transistor,
        "Der Motor braucht IC = 100 mA, der Transistor "
        "verstärkt B = 100. Der GPIO liefert 3,3 V, "
        "UBE = 0,7 V. Wie groß darf Rb höchstens sein?",
        "IB = IC / B = 100 mA / 100 = 1 mA\n"
        "Rb = (3,3 V - 0,7 V) / 1 mA = 2,6 kΩ\n"
        "In der Praxis nimmt man kleiner, z. B. 1 kΩ. "
        "Dann schaltet T1 sicher ganz durch."
    },
    {
        "Relais mit Freilaufdiode", s_relais,
        "Wozu ist die Diode D1 parallel zur Relaisspule K1 "
        "da? Was passiert ohne sie beim Abschalten?",
        "Beim Abschalten will die Spule den Strom weiter "
        "treiben und erzeugt eine hohe Spannung, oft über "
        "100 V. Das würde T1 zerstören.\n"
        "D1 lässt den Strom im Kreis weiterfließen, bis er "
        "abgeklungen ist. Strich der Diode an Plus!"
    },
    {
        "Taster mit Pull-up", s_pullup,
        "Der Pin ist ein Eingang. Was liest er, wenn S1 offen "
        "ist, und was, wenn S1 gedrückt ist?",
        "Offen: Der Widerstand zieht den Pin auf 3,3 V "
        "→ HIGH (1).\n"
        "Gedrückt: Der Pin hängt direkt an GND → LOW (0). "
        "Dabei fließen nur 3,3 V / 10 kΩ = 0,33 mA.\n"
        "Ohne Widerstand wäre der Pin offen und würde "
        "zufällige Werte lesen."
    },
    {
        "RC-Glied", s_rc,
        "R = 10 kΩ, C = 100 µF. S1 wird geschlossen. Wie lange "
        "dauert es, bis C fast ganz aufgeladen ist?",
        "Zeitkonstante τ = R · C\n"
        "τ = 10 000 Ω · 0,0001 F = 1 s\n"
        "Nach 1 τ: 63 % geladen\n"
        "Nach 5 τ = 5 s: über 99 %, also praktisch voll."
    },
    {
        "Z-Diode stabilisiert", s_zdiode,
        "Aus 12 V sollen stabile 5,1 V werden. Durch die "
        "Z-Diode sollen 20 mA fließen. Wie groß muss Rv sein?",
        "An Rv liegen 12 V - 5,1 V = 6,9 V.\n"
        "Rv = 6,9 V / 0,02 A = 345 Ω\n"
        "Normwert: 330 Ω (dann etwas mehr Strom).\n"
        "Leistung an Rv: 6,9 V · 21 mA ≈ 0,14 W"
    },
    {
        "Dämmerungsschalter", s_ldr,
        "Oben der LDR, unten 10 kΩ, an 5 V. Was passiert mit "
        "Uaus, wenn es dunkel wird?",
        "Dunkel: Der LDR hat viel Widerstand, z. B. 100 kΩ.\n"
        "Uaus = 5 V · 10 kΩ / 110 kΩ ≈ 0,45 V, also klein.\n"
        "Hell: LDR z. B. 1 kΩ → Uaus ≈ 4,5 V.\n"
        "Ein µC misst Uaus und macht bei Dunkelheit das "
        "Licht an."
    },
    {
        "Verpolschutz", s_verpol,
        "Was passiert, wenn man die Batterie falsch herum "
        "einsetzt? Und was kostet die Diode D1?",
        "Falsch herum sperrt D1. Es fließt kein Strom, die "
        "Schaltung bleibt heil.\n"
        "Richtig herum fallen an D1 etwa 0,7 V ab. Die "
        "Lampe bekommt also nur ca. 8,3 V."
    },
    {
        "Zwei LEDs in Reihe", s_zwei_leds,
        "Zwei rote LEDs (je UF = 2 V, I = 20 mA) liegen in "
        "Reihe an 9 V. Wie groß muss Rv sein?",
        "Beide LEDs zusammen: 2 V + 2 V = 4 V.\n"
        "Für Rv bleiben 9 V - 4 V = 5 V.\n"
        "Rv = 5 V / 0,02 A = 250 Ω\n"
        "Normwert: 270 Ω. Lieber etwas größer, dann wird "
        "der Strom nicht zu hoch."
    },
    {
        "Kondensatoren parallel", s_kondensatoren,
        "C1 = 10 µF und C2 = 22 µF liegen parallel. Wie groß ist "
        "die Gesamtkapazität? Und wenn sie in Reihe liegen?",
        "Parallel wird addiert:\n"
        "Cges = 10 µF + 22 µF = 32 µF\n"
        "In Reihe rechnet man wie bei R parallel:\n"
        "Cges = C1 · C2 / (C1 + C2) = 220 / 32 µF ≈ 6,9 µF"
    },
    {
        "UND mit Schaltern", s_und,
        "S1 und S2 liegen in Reihe. Wann leuchtet die Lampe? "
        "Gehe alle vier Fälle durch.",
        "Nur wenn S1 UND S2 geschlossen sind.\n"
        "S1 aus, S2 aus: aus\n"
        "S1 aus, S2 an: aus\n"
        "S1 an, S2 aus: aus\n"
        "S1 an, S2 an: AN\n"
        "Das ist ein UND-Gatter aus Schaltern."
    },
    {
        "ODER mit Schaltern", s_oder,
        "S1 und S2 liegen parallel. Wann leuchtet die Lampe? "
        "Gehe alle vier Fälle durch.",
        "Wenn S1 ODER S2 (oder beide) geschlossen sind.\n"
        "S1 aus, S2 aus: aus\n"
        "S1 aus, S2 an: AN\n"
        "S1 an, S2 aus: AN\n"
        "S1 an, S2 an: AN\n"
        "Das ist ein ODER-Gatter aus Schaltern."
    },

    // --- Neu: Netzteil und Kondensator --------------------
    {
        "Gleichrichter + Elko", s_gleichrichter,
        "Ein Trafo liefert 12 V~ (Effektivwert). Wie hoch ist die "
        "Gleichspannung am Elko ohne Last? Wie stark schwankt sie "
        "ungefähr, wenn RL 0,2 A zieht?",
        "Spitze: Us = 12 V · √2 ≈ 17 V\n"
        "Zwei Dioden leiten: 17 V - 1,4 V ≈ 15,6 V\n"
        "Die Brücke liefert 100 Buckel pro Sekunde (f = 100 Hz).\n"
        "Schwankung ΔU ≈ I / (f · C)\n"
        "ΔU ≈ 0,2 A / (100 Hz · 0,001 F) = 2 V\n"
        "Größerer Elko → weniger Schwankung."
    },
    {
        "7805-Spannungsregler", s_regler,
        "Der 7805 macht aus 12 V feste 5 V. Die Last zieht 0,5 A. "
        "Wie viel Leistung wird im 7805 zu Wärme?",
        "Am Regler bleiben 12 V - 5 V = 7 V.\n"
        "P = 7 V · 0,5 A = 3,5 W\n"
        "Das ist viel: Er braucht einen Kühlkörper.\n"
        "Die Last bekommt nur 5 V · 0,5 A = 2,5 W.\n"
        "Wirkungsgrad: 2,5 W / 6 W ≈ 42 %"
    },
    {
        "Kondensator entladen", s_entladen,
        "C ist auf 10 V geladen. S1 wird geschlossen. Wie groß ist "
        "der Strom am Anfang? Wie lange dauert das Entladen?",
        "Anfang: I = 10 V / 2200 Ω ≈ 4,5 mA\n"
        "τ = R · C = 2200 Ω · 0,00047 F ≈ 1 s\n"
        "Nach 1 τ: nur noch 37 % → ca. 3,7 V\n"
        "Nach 5 τ ≈ 5 s: unter 1 %, also praktisch leer.\n"
        "Der Strom wird dabei immer kleiner."
    },
    {
        "Energie im Kondensator", s_energie,
        "C = 4700 µF wird auf 16 V geladen. Wie viel Energie "
        "steckt darin? Was passiert bei doppelter Spannung?",
        "W = ½ · C · U²\n"
        "W = 0,5 · 0,0047 F · (16 V)² ≈ 0,6 J\n"
        "Doppelte Spannung: U² wird 4-mal so groß, also "
        "4-mal so viel Energie (2,4 J).\n"
        "Laden: τ = 100 Ω · 0,0047 F = 0,47 s, nach ca. 2,4 s voll."
    },

    // --- Neu: Widerstände geschickt verschalten -------------
    {
        "Stromteiler", s_stromteiler,
        "Insgesamt fließen 0,5 A. R1 = 10 Ω und R2 = 40 Ω liegen "
        "parallel. Wie teilt sich der Strom auf?",
        "Rges = 10 · 40 / (10 + 40) Ω = 8 Ω\n"
        "U = 8 Ω · 0,5 A = 4 V (an beiden gleich)\n"
        "I1 = 4 V / 10 Ω = 0,4 A\n"
        "I2 = 4 V / 40 Ω = 0,1 A\n"
        "Merke: Durch den kleineren Widerstand fließt "
        "mehr Strom."
    },
    {
        "Spannungsteiler + Last", s_teiler_last,
        "R1 = R2 = 10 kΩ an 12 V. Ohne Last sind es 6 V an R2. "
        "Was misst man, wenn eine Last RL = 10 kΩ dazukommt?",
        "RL liegt parallel zu R2:\n"
        "R2 || RL = 10 kΩ · 10 kΩ / 20 kΩ = 5 kΩ\n"
        "U2 = 12 V · 5 kΩ / (10 kΩ + 5 kΩ) = 4 V\n"
        "Die Last zieht die Spannung herunter. Faustregel: "
        "RL mindestens 10-mal größer als R2."
    },
    {
        "Gemischte Schaltung", s_gemischt,
        "R1 liegt in Reihe vor R2 || R3. U = 11 V. Berechne "
        "Rges, den Strom I und die Ströme durch R2 und R3.",
        "R2 || R3 = 200 · 300 / 500 Ω = 120 Ω\n"
        "Rges = 100 Ω + 120 Ω = 220 Ω\n"
        "I = 11 V / 220 Ω = 50 mA\n"
        "U1 = 100 Ω · 50 mA = 5 V, Rest: 6 V\n"
        "I2 = 6 V / 200 Ω = 30 mA\n"
        "I3 = 6 V / 300 Ω = 20 mA (Probe: 30 + 20 = 50)"
    },
    {
        "Wheatstone-Brücke", s_bruecke,
        "R1 = 1 kΩ, R2 = 2 kΩ, R3 = 3 kΩ. Wie groß muss Rx sein, "
        "damit das Voltmeter 0 V zeigt?",
        "Die Brücke ist im Gleichgewicht, wenn beide Teiler "
        "gleich teilen: R1 / R2 = R3 / Rx\n"
        "Rx = R2 · R3 / R1 = 2 kΩ · 3 kΩ / 1 kΩ = 6 kΩ\n"
        "Probe: links 10 V · 2/3 ≈ 6,67 V,\n"
        "rechts 10 V · 6/9 ≈ 6,67 V\n"
        "So misst man unbekannte Widerstände sehr genau."
    },
    {
        "Innenwiderstand", s_innenwiderstand,
        "Ohne Last misst man 4,5 V. Mit RL = 4 Ω zeigt das "
        "Voltmeter nur 4,0 V. Wie groß ist Ri der Batterie?",
        "Strom: I = 4,0 V / 4 Ω = 1 A\n"
        "An Ri fallen 4,5 V - 4,0 V = 0,5 V ab.\n"
        "Ri = 0,5 V / 1 A = 0,5 Ω\n"
        "Je mehr Strom, desto mehr Spannung geht in der "
        "Batterie selbst verloren."
    },
    {
        "Wärme im Widerstand", s_led_waerme,
        "Eine weiße LED (UF = 3 V) hängt mit 470 Ω an 12 V. "
        "Welche Leistung wird im Widerstand zu Wärme? "
        "Reicht ein 0,25-W-Widerstand?",
        "An R: 12 V - 3 V = 9 V\n"
        "I = 9 V / 470 Ω ≈ 19 mA\n"
        "P = 9 V · 0,019 A ≈ 0,17 W → 0,25 W reicht.\n"
        "Die LED bekommt nur 3 V · 0,019 A ≈ 0,06 W.\n"
        "In 1 h: 0,17 W · 3600 s ≈ 620 J Wärme im R."
    },
    {
        "Akku-Laufzeit", s_akku,
        "Ein Li-Ion-Akku (3,7 V, 2000 mAh) versorgt einen ESP32, "
        "der im Mittel 160 mA braucht. Wie lange hält er?",
        "t = Q / I = 2000 mAh / 160 mA = 12,5 h\n"
        "Energie: W = 3,7 V · 2 Ah = 7,4 Wh\n"
        "In echt nutzt man nur ca. 80 % → etwa 10 h.\n"
        "Mit Tiefschlaf (Deep Sleep) hält er viel länger."
    },

    // --- Neu: Transistoren als Schalter --------------------
    {
        "Darlington-Schalter", s_darlington,
        "T1: B1 = 100, T2: B2 = 50. Die Lampe zieht 1 A. Der "
        "GPIO hat 5 V, UBE = 1,4 V. Wie groß darf Rb höchstens sein?",
        "B = B1 · B2 = 100 · 50 = 5000\n"
        "IB = 1 A / 5000 = 0,2 mA\n"
        "Rb = (5 V - 1,4 V) / 0,2 mA = 18 kΩ\n"
        "Sicherer kleiner, z. B. 4,7 kΩ.\n"
        "Nachteil: Am Darlington bleibt ca. 1 V, er wird warm."
    },
    {
        "PNP auf der Plus-Seite", s_pnp,
        "Der PNP-Transistor schaltet die Lampe (100 mA, B = 100). "
        "Leuchtet sie bei GPIO HIGH (5 V) oder LOW (0 V)? "
        "Wie groß darf Rb sein?",
        "LOW: Die Basis ist 0,7 V unter dem Emitter → T1 leitet, "
        "die Lampe leuchtet.\n"
        "HIGH: Basis und Emitter haben 5 V → T1 sperrt.\n"
        "IB = 100 mA / 100 = 1 mA\n"
        "Rb = (5 V - 0,7 V) / 1 mA = 4,3 kΩ → z. B. 2,2 kΩ\n"
        "Achtung: Ein GPIO mit 3,3 V (ESP32) kann den PNP an 5 V "
        "nicht sperren. Dann schaltet man einen NPN davor."
    },
    {
        "MOSFET schaltet Lampe", s_mosfet,
        "Ein Logic-Level-MOSFET schaltet eine Lampe mit 12 V / "
        "36 W. RDS(on) = 0,05 Ω. Wie viel Wärme entsteht im MOSFET?",
        "Strom: I = 36 W / 12 V = 3 A\n"
        "P = I² · RDS(on) = (3 A)² · 0,05 Ω = 0,45 W\n"
        "Am MOSFET fallen nur 3 A · 0,05 Ω = 0,15 V ab.\n"
        "Der 100-Ω-Widerstand bremst den Ladestrom ins Gate. "
        "Ein Pull-down (z. B. 10 kΩ) vom Gate nach GND hält "
        "ihn aus, solange der GPIO noch offen ist."
    },

    // --- Neu: Filter ----------------------------------------
    {
        "RC-Tiefpass", s_tiefpass,
        "R = 1 kΩ, C = 100 nF. Wie groß ist die Grenzfrequenz? "
        "Welche Frequenzen kommen gut durch?",
        "fg = 1 / (2π · R · C)\n"
        "fg = 1 / (2π · 1000 Ω · 0,0000001 F) ≈ 1,6 kHz\n"
        "Bei fg ist Ua nur noch ca. 71 % von Ue.\n"
        "Tiefe Frequenzen kommen durch, hohe werden "
        "gedämpft (C schließt sie kurz)."
    },
    {
        "RC-Hochpass", s_hochpass,
        "C = 100 nF, R = 10 kΩ. Wie groß ist die Grenzfrequenz? "
        "Was passiert mit Gleichspannung?",
        "fg = 1 / (2π · R · C)\n"
        "fg = 1 / (2π · 10 000 Ω · 0,0000001 F) ≈ 159 Hz\n"
        "Hohe Frequenzen kommen durch, tiefe werden gedämpft.\n"
        "Gleichspannung sperrt der Kondensator ganz: "
        "Ua = 0 V."
    },

    // --- Neu: Sensoren und Eingänge -----------------------
    {
        "NTC als Thermometer", s_ntc,
        "Oben 10 kΩ, unten ein NTC (10 kΩ bei 25 °C, ca. 3,6 kΩ "
        "bei 50 °C). Wie groß ist Uaus bei 25 °C und bei 50 °C?",
        "25 °C: Uaus = 5 V · 10 kΩ / 20 kΩ = 2,5 V\n"
        "50 °C: Uaus = 5 V · 3,6 kΩ / 13,6 kΩ ≈ 1,3 V\n"
        "Wärmer → NTC kleiner → Uaus kleiner.\n"
        "Ein µC misst Uaus und rechnet die Temperatur aus."
    },
    {
        "Taster mit Pull-down", s_pulldown,
        "Jetzt liegt der Taster oben und der Widerstand unten. "
        "Was liest der Pin, wenn S1 offen bzw. gedrückt ist?",
        "Offen: Der Widerstand zieht den Pin auf GND "
        "→ LOW (0).\n"
        "Gedrückt: Der Pin hängt an 3,3 V → HIGH (1). "
        "Dabei fließen 3,3 V / 10 kΩ = 0,33 mA.\n"
        "Also genau andersherum als beim Pull-up."
    },
};

static constexpr int ANZAHL = ANZAHL_VON(SCHALTUNGEN);


// ------------------------------------------------------------
// Seite
// ------------------------------------------------------------

// Bildfläche: BILD_W x BILD_H (screens.h)

static Lernkarte karte(int index)
{
    const Schaltung &s = SCHALTUNGEN[index];
    return Lernkarte{ s.titel, nullptr, s.aufgabe, s.loesung };
}

static void zeichne(lv_obj_t *flaeche, int index)
{
    // Die Schaltung mittig auf die Fläche setzen (beim Waveshare
    // ist die Fläche breiter als 280 Punkte)
    lv_obj_update_layout(flaeche);
    int w = lv_obj_get_width(flaeche) / SKALIERUNG;
    zeichnung_verschieben((w - BILD_W) / 2, 0);

    SCHALTUNGEN[index].zeichnen(flaeche);
}

static Lernstapel stapel = { "SCHALTUNGEN", ANZAHL, karte, zeichne, BILD_H,
                             "Tippen für die Lösung", 0, nullptr };

static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

void show_schaltungen()
{
    show_lernkarten(stapel, back_to_elektro);
}

void schaltungen_fortschritt_zuruecksetzen() { stapel.current = 0; }

int anzahl_schaltungen() { return ANZAHL; }


// Für die Suchliste (elektrotechnik.cpp)
static int  liste_anzahl() { return ANZAHL; }
static void liste_text(int i, const char **a, const char **b) { *a = karte(i).titel; *b = "Schaltung"; }
static void liste_oeffnen(int i, lv_event_cb_t z) { stapel.current = i; show_lernkarten(stapel, z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle SCHALTUNGEN_QUELLE = { liste_anzahl, liste_text, liste_oeffnen };
