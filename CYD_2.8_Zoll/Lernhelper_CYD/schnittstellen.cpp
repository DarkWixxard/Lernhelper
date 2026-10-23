// ============================================================
// ELEKTROTECHNIK: SCHNITTSTELLEN
//
// Wie Geräte miteinander reden: UART, I2C, SPI, CAN, USB, ...
// Jede Karte zeigt ein kleines Bild der Verbindung, einen
// Steckbrief und eine Erklärung.
//
//   +--------------------------------+
//   | <       SCHNITTSTELLEN         |
//   |  UART                          |
//   |   µC                  Modul    |
//   |  +----+             +-----+    |
//   |  |TX  |-----------> |   RX|    |
//   |  |RX  |<----------- |   TX|    |
//   |  |GND |------------ |  GND|    |
//   |  +----+             +-----+    |
//   |  Leitungen: TX, RX, GND ...    |
//   | [< Zurück]   1 / 23 [Weiter >] |
//   +--------------------------------+
// ============================================================

#include "screens.h"
#include "zeichnen.h"


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------

// Welche Art von Bild gezeichnet wird
enum class Bild
{
    Keins,    // Grundlagen-Karte ohne Bild
    Punkt,    // zwei Geräte, direkt verbunden
    Bus,      // mehrere Geräte an gemeinsamen Leitungen
    BusR,     // Bus mit Abschlusswiderständen an beiden Enden
    Funk      // ohne Kabel
};

// Eine Leitung im Bild.
// richtung: '>' von links nach rechts, '<' von rechts nach links,
//           '=' in beide Richtungen, '-' ohne Richtung (z. B. GND)
struct Leitung
{
    const char *links;    // Name am linken Gerät (beim Bus: Name der Leitung)
    const char *rechts;   // Name am rechten Gerät
    char        richtung;
};

struct Schnittstelle
{
    const char *name;
    Bild        bild;
    const char *geraet_links;    // Bus: drei Geräte "µC", "Sensor", "Display"
    const char *geraet_rechts;   // Funk: Text in der Mitte, z. B. "2,4 GHz"
    const char *geraet_drei;
    Leitung     leitungen[4];    // höchstens 4, leere am Ende weglassen
    const char *text;            // Steckbrief und Erklärung
};

static const Schnittstelle SCHNITTSTELLEN[] =
{
    // --- Grundlagen -------------------------------------------
    {
        "Seriell / parallel", Bild::Keins, nullptr, nullptr, nullptr, {},
        "Seriell: Die Bits gehen nacheinander über eine "
        "Leitung, z. B. UART, USB, CAN.\n"
        "Parallel: Mehrere Bits gehen gleichzeitig über "
        "mehrere Leitungen, z. B. 8 Datenleitungen.\n\n"
        "Heute ist fast alles seriell: weniger Leitungen, "
        "und es geht trotzdem sehr schnell."
    },
    {
        "Mit oder ohne Takt", Bild::Keins, nullptr, nullptr, nullptr, {},
        "Synchron: Eine eigene Taktleitung sagt, wann ein "
        "Bit gilt (I2C, SPI).\n"
        "Asynchron: Kein Takt. Beide Seiten müssen vorher "
        "dieselbe Geschwindigkeit kennen, die Baudrate (UART)."
    },
    {
        "Bus oder direkt", Bild::Keins, nullptr, nullptr, nullptr, {},
        "Punkt-zu-Punkt: genau zwei Geräte (UART, USB-Kabel).\n"
        "Bus: viele Geräte an denselben Leitungen (I2C, CAN). "
        "Jedes Gerät hat eine Adresse, damit es weiß, "
        "ob eine Nachricht für es ist."
    },
    {
        "Differenziell", Bild::Keins, nullptr, nullptr, nullptr, {},
        "Das Signal geht über zwei Leitungen, eine mit +, "
        "eine mit - (z. B. CAN_H und CAN_L).\n"
        "Der Empfänger schaut nur auf den Unterschied. "
        "Störungen treffen beide Leitungen gleich und "
        "heben sich auf. Dadurch sind lange Kabel möglich."
    },

    // --- Kabel, zwei Geräte ----------------------------------
    {
        "UART", Bild::Punkt, "µC", "Modul", nullptr,
        { { "TX", "RX", '>' }, { "RX", "TX", '<' }, { "GND", "GND", '-' } },
        "Leitungen: TX, RX, GND\n"
        "Art: seriell, asynchron\n"
        "Tempo: meist 9600 oder 115200 Baud\n"
        "Reichweite: ca. 1 m\n\n"
        "TX (senden) kommt immer an RX (empfangen), also "
        "über Kreuz. Beide Seiten brauchen dieselbe "
        "Baudrate. So redet der ESP32 mit dem PC."
    },
    {
        "RS-232", Bild::Punkt, "PC", "Gerät", nullptr,
        { { "TxD", "RxD", '>' }, { "RxD", "TxD", '<' }, { "GND", "GND", '-' } },
        "Leitungen: TxD, RxD, GND (Stecker D-Sub 9)\n"
        "Art: seriell, asynchron\n"
        "Pegel: +3 bis +15 V und -3 bis -15 V\n"
        "Reichweite: ca. 15 m\n\n"
        "Wie UART, aber mit höheren Spannungen, damit es "
        "über längere Kabel klappt. Alte PCs hatten einen "
        "COM-Port dafür. Wandler-Chip: MAX232."
    },
    {
        "SPI", Bild::Punkt, "µC", "Display", nullptr,
        { { "SCK", "SCK", '>' }, { "MOSI", "MOSI", '>' },
          { "MISO", "MISO", '<' }, { "CS", "CS", '>' } },
        "Leitungen: SCK, MOSI, MISO, CS (+ GND)\n"
        "Art: seriell, synchron\n"
        "Tempo: bis über 50 MHz\n"
        "Reichweite: wenige cm\n\n"
        "Der Controller gibt den Takt SCK vor. MOSI geht "
        "hin, MISO kommt zurück, gleichzeitig. Jedes Gerät "
        "hat eine eigene CS-Leitung, Low = gemeint. "
        "Das CYD-Display hängt an SPI."
    },
    {
        "I2S", Bild::Punkt, "µC", "DAC", nullptr,
        { { "BCLK", "BCLK", '>' }, { "WS", "WS", '>' }, { "SD", "SD", '>' } },
        "Leitungen: BCLK, WS, SD (+ GND)\n"
        "Art: seriell, synchron\n"
        "Für: digitalen Ton\n\n"
        "BCLK ist der Takt, WS sagt, ob gerade der linke "
        "oder der rechte Kanal kommt, SD sind die Daten. "
        "Z. B. für das Mikrofon INMP441 oder den "
        "Verstärker MAX98357A."
    },
    {
        "USB", Bild::Punkt, "PC", "Gerät", nullptr,
        { { "VBUS", "5 V", '>' }, { "D+", "D+", '=' },
          { "D-", "D-", '=' }, { "GND", "GND", '-' } },
        "Leitungen: VBUS (5 V), D+, D-, GND\n"
        "Art: seriell, differenziell (D+ und D-)\n"
        "Tempo: USB 2.0 bis 480 Mbit/s\n"
        "Reichweite: bis 5 m\n\n"
        "Der Host (PC) fragt, das Gerät antwortet. Über "
        "VBUS bekommt das Gerät Strom. USB-C kann man "
        "beidseitig einstecken und bis 240 W laden."
    },
    {
        "Ethernet (LAN)", Bild::Punkt, "PC", "Router", nullptr,
        { { "TX+", "RX+", '>' }, { "TX-", "RX-", '>' },
          { "RX+", "TX+", '<' }, { "RX-", "TX-", '<' } },
        "Leitungen: verdrillte Paare (Stecker RJ45)\n"
        "Art: seriell, differenziell\n"
        "Tempo: 100 Mbit/s bis 1 Gbit/s und mehr\n"
        "Reichweite: bis 100 m\n\n"
        "Das Netzwerkkabel. Jedes Gerät hat eine feste "
        "MAC-Adresse. Darüber läuft meist das Internet-"
        "Protokoll (IP). Bei 1 Gbit/s werden alle 4 Paare "
        "benutzt."
    },
    {
        "JTAG", Bild::Punkt, "Debug", "µC", nullptr,
        { { "TCK", "TCK", '>' }, { "TMS", "TMS", '>' },
          { "TDI", "TDI", '>' }, { "TDO", "TDO", '<' } },
        "Leitungen: TCK, TMS, TDI, TDO (+ GND)\n"
        "Art: seriell, synchron\n"
        "Für: Fehlersuche und Programmieren\n\n"
        "Mit einem Debugger kann man das Programm im "
        "Chip anhalten, Schritt für Schritt laufen lassen "
        "und Variablen ansehen."
    },
    {
        "SWD", Bild::Punkt, "ST-Link", "µC", nullptr,
        { { "SWCLK", "SWCLK", '>' }, { "SWDIO", "SWDIO", '=' }, { "GND", "GND", '-' } },
        "Leitungen: SWCLK, SWDIO (+ GND)\n"
        "Art: seriell, synchron\n"
        "Für: ARM-Chips, z. B. STM32\n\n"
        "Die Sparversion von JTAG mit nur zwei Leitungen. "
        "Damit programmiert und debuggt man z. B. ein "
        "STM32-Board mit dem ST-Link."
    },

    // --- Busse ------------------------------------------------
    {
        "I2C", Bild::Bus, "µC", "Sensor", "Display",
        { { "SDA", nullptr, '-' }, { "SCL", nullptr, '-' } },
        "Leitungen: SDA (Daten), SCL (Takt) + GND\n"
        "Art: seriell, synchron, Bus\n"
        "Tempo: 100 kHz oder 400 kHz\n"
        "Reichweite: unter 1 m\n\n"
        "Jedes Gerät hat eine Adresse, z. B. 0x3C. Die "
        "Leitungen brauchen Pull-up-Widerstände, oft "
        "4,7 kΩ nach 3,3 V. Sehr beliebt für Sensoren."
    },
    {
        "1-Wire", Bild::Bus, "µC", "Sensor 1", "Sensor 2",
        { { "DQ", nullptr, '-' } },
        "Leitungen: DQ (Daten) + GND\n"
        "Art: seriell, Bus\n"
        "Tempo: ca. 16 kbit/s\n"
        "Reichweite: bis ca. 100 m\n\n"
        "Nur eine Datenleitung mit 4,7 kΩ Pull-up. Jeder "
        "Sensor hat eine feste, weltweit einmalige Nummer. "
        "Bekanntestes Beispiel: Temperatursensor DS18B20."
    },
    {
        "CAN", Bild::BusR, "Motor", "ABS", "Radio",
        { { "CAN_H", nullptr, '-' }, { "CAN_L", nullptr, '-' } },
        "Leitungen: CAN_H, CAN_L (verdrillt)\n"
        "Art: seriell, differenziell, Bus\n"
        "Tempo: bis 1 Mbit/s\n"
        "Abschluss: 120 Ω an beiden Enden\n\n"
        "Der Bus im Auto. Jede Nachricht hat eine Nummer "
        "(ID). Senden zwei gleichzeitig, gewinnt die "
        "kleinere ID, ohne dass Daten verloren gehen. "
        "Der ESP32 hat CAN eingebaut (TWAI)."
    },
    {
        "LIN", Bild::Bus, "Master", "Fenster", "Spiegel",
        { { "LIN", nullptr, '-' } },
        "Leitungen: LIN + Masse, 12 V\n"
        "Art: seriell, Bus mit einem Master\n"
        "Tempo: bis 20 kbit/s\n"
        "Reichweite: bis 40 m\n\n"
        "Die billige Ergänzung zu CAN im Auto, z. B. für "
        "Fensterheber, Spiegel und Sitze. Der Master fragt "
        "die Teilnehmer der Reihe nach ab."
    },
    {
        "RS-485", Bild::BusR, "SPS", "Zähler", "Sensor",
        { { "A", nullptr, '-' }, { "B", nullptr, '-' } },
        "Leitungen: A, B (verdrillt) + GND\n"
        "Art: seriell, differenziell, Bus\n"
        "Tempo: bis 10 Mbit/s (kurz)\n"
        "Reichweite: bis 1200 m\n\n"
        "Für lange Leitungen in der Industrie. Bis zu 32 "
        "Geräte an einem Kabel, 120 Ω an beiden Enden. "
        "Wandler-Chip z. B. MAX485."
    },
    {
        "Modbus", Bild::BusR, "Master", "Slave 1", "Slave 2",
        { { "A", nullptr, '-' }, { "B", nullptr, '-' } },
        "Läuft über: RS-485 (Modbus RTU) oder\n"
        "Ethernet (Modbus TCP)\n"
        "Adressen: 1 bis 247\n\n"
        "Kein Kabel, sondern eine Sprache: Der Master "
        "fragt, z. B. \"Slave 3, gib mir Register 100\", "
        "und nur Slave 3 antwortet. Sehr verbreitet bei "
        "Stromzählern und Heizungen."
    },

    // --- Funk und Licht ---------------------------------------
    {
        "WLAN", Bild::Funk, "ESP32", "Router", "2,4 GHz",
        {},
        "Frequenz: 2,4 GHz und 5 GHz\n"
        "Tempo: bis mehrere 100 Mbit/s\n"
        "Reichweite: ca. 30 m im Haus\n\n"
        "Drahtloses Netzwerk mit IP-Adressen wie beim LAN. "
        "Der ESP32 kann nur 2,4 GHz. Er kann sich mit "
        "einem Router verbinden oder selbst einer sein."
    },
    {
        "Bluetooth", Bild::Funk, "Handy", "ESP32", "2,4 GHz",
        {},
        "Frequenz: 2,4 GHz\n"
        "Arten: Classic und BLE (Low Energy)\n"
        "Reichweite: ca. 10 m\n\n"
        "Für kurze Strecken, z. B. Kopfhörer oder Fitness-"
        "Uhr. BLE braucht sehr wenig Strom. Der ESP32 vom "
        "CYD kann beides, der ESP32-S3 nur BLE."
    },
    {
        "LoRa", Bild::Funk, "Sensor", "Gateway", "868 MHz",
        {},
        "Frequenz: 868 MHz (Europa)\n"
        "Tempo: sehr langsam, wenige kbit/s\n"
        "Reichweite: mehrere km\n\n"
        "Long Range: kleine Datenmengen sehr weit funken, "
        "mit wenig Strom. Ideal für Sensoren auf dem Feld, "
        "die jahrelang mit einer Batterie laufen."
    },
    {
        "NFC / RFID", Bild::Funk, "Leser", "Karte", "13,56 MHz",
        {},
        "Frequenz: 13,56 MHz (NFC)\n"
        "Reichweite: wenige cm\n\n"
        "Die Karte hat keine Batterie: Das Feld vom Leser "
        "versorgt sie mit Energie. So funktionieren "
        "Bankkarten, Schlüsselkarten und Bezahlen mit "
        "dem Handy. Lesemodul z. B. RC522."
    },
    {
        "Infrarot", Bild::Funk, "Fernbed.", "TV", "38 kHz",
        {},
        "Träger: unsichtbares Licht, 940 nm\n"
        "Reichweite: ca. 10 m, nur mit Sichtkontakt\n\n"
        "Die LED blinkt 38 000-mal pro Sekunde. Der "
        "Empfänger achtet nur auf dieses Blinken, so "
        "stört normales Licht nicht. Jede Taste sendet "
        "einen eigenen Code."
    },
};

static constexpr int ANZAHL = ANZAHL_VON(SCHNITTSTELLEN);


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


static void zeichne(lv_obj_t *flaeche, int index)
{
    const Schnittstelle &s = SCHNITTSTELLEN[index];

    // Breite der Fläche in Punkten (erst nach dem Layout bekannt)
    lv_obj_update_layout(flaeche);
    int w = lv_obj_get_width(flaeche) / SKALIERUNG;

    switch (s.bild)
    {
        case Bild::Keins:
            // Bei den Grundlagen gibt es kein Bild: Fläche ausblenden,
            // dann rückt der Text nach oben
            lv_obj_add_flag(flaeche, LV_OBJ_FLAG_HIDDEN);
            break;
        case Bild::Punkt:
            lv_obj_set_height(flaeche, px(hoehe_punkt(s)));
            zeichne_punkt(flaeche, w, s);
            break;
        case Bild::Bus:   zeichne_bus(flaeche, w, s, false); break;
        case Bild::BusR:  zeichne_bus(flaeche, w, s, true); break;
        case Bild::Funk:  zeichne_funk(flaeche, w, s); break;
    }
}


// ------------------------------------------------------------
// Seite
// ------------------------------------------------------------

static Lernkarte karte(int index)
{
    const Schnittstelle &s = SCHNITTSTELLEN[index];
    return Lernkarte{ s.name, nullptr, s.text, nullptr };
}

static Lernstapel stapel = { "SCHNITTSTELLEN", ANZAHL, karte, zeichne, SST_BILD_H, nullptr, 0, nullptr };

static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

void show_schnittstellen()
{
    show_lernkarten(stapel, back_to_elektro);
}

void schnittstellen_fortschritt_zuruecksetzen() { stapel.current = 0; }

int anzahl_schnittstellen() { return ANZAHL; }


// Für die Suchliste (elektrotechnik.cpp)
static int  liste_anzahl() { return ANZAHL; }
static void liste_text(int i, const char **a, const char **b) { *a = karte(i).titel; *b = "Schnittstelle"; }
static void liste_oeffnen(int i, lv_event_cb_t z) { stapel.current = i; show_lernkarten(stapel, z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle SCHNITTSTELLEN_QUELLE = { liste_anzahl, liste_text, liste_oeffnen };
