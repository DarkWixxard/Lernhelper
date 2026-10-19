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
//   | [< Zurück]   2 / 18 [Weiter >] |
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
};

static constexpr int ANZAHL = ANZAHL_VON(SCHALTUNGEN);


// ------------------------------------------------------------
// Seite
// ------------------------------------------------------------

constexpr int BILD_W = 280;
constexpr int BILD_H = 110;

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
                             "Tippen für die Lösung", 0 };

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
