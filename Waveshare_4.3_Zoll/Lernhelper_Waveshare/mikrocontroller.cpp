// ============================================================
// MIKROCONTROLLER
//
// Untermenü mit vier Bereichen:
//
//   +--------------------------------+
//   | <      MIKROCONTROLLER     [Q]  |
//   |   +------------------------+   |
//   |   |    GRUNDLAGEN (25)     |   |
//   |   +------------------------+   |
//   |   |      ARDUINO (30)      |   |
//   |   +------------------------+   |
//   |   |       ESP32 (30)       |   |
//   |   +------------------------+   |
//   |   |   RASPBERRY PI (30)    |   |
//   |   +------------------------+   |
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

// --- Grundlagen ---

// Blockbild: CPU, Speicher und Peripherie auf einem Chip
static void mg_aufbau(lv_obj_t *f)
{
    rechteck(f, 1, 1, 278, 108);
    beschriftung(f, "Mikrocontroller", 80, 4, COLOR_HIGHLIGHT);

    // Oben: Rechenwerk, Speicher, Takt
    rechteck(f, 12, 26, 60, 26);
    beschriftung(f, "CPU", 30, 31);
    rechteck(f, 80, 26, 64, 26);
    beschriftung(f, "Flash", 92, 31);
    rechteck(f, 152, 26, 56, 26);
    beschriftung(f, "RAM", 168, 31);
    rechteck(f, 216, 26, 52, 26);
    beschriftung(f, "Takt", 226, 31);

    // Bus verbindet alles
    linie(f, { P(42, 66), P(240, 66) });
    linie(f, { P(42, 52), P(42, 78) });
    linie(f, { P(112, 52), P(112, 78) });
    linie(f, { P(180, 52), P(180, 66) });
    linie(f, { P(240, 52), P(240, 78) });
    linie(f, { P(176, 66), P(176, 78) });

    // Unten: Peripherie
    rechteck(f, 12, 78, 60, 26);
    beschriftung(f, "GPIO", 26, 83);
    rechteck(f, 82, 78, 60, 26);
    beschriftung(f, "ADC", 100, 83);
    rechteck(f, 146, 78, 60, 26);
    beschriftung(f, "Timer", 156, 83);
    rechteck(f, 210, 78, 60, 26);
    beschriftung(f, "UART", 222, 83);
}

// LED an einem Pin mit Vorwiderstand nach Masse
static void mg_led(lv_obj_t *f)
{
    rechteck(f, 10, 20, 60, 50);
    beschriftung(f, "µC", 28, 36);
    bt_masse(f, 40, 70);

    linie(f, { P(70, 40), P(110, 40) });
    beschriftung(f, "D13", 76, 18);
    bt_widerstand(f, 130, 40, false, "220 Ω");
    linie(f, { P(150, 40), P(190, 40) });
    bt_led(f, 190, 60, NACH_UNTEN, "LED");
    bt_masse(f, 190, 80);
}

// Taster nach Masse, Widerstand zieht den Pin nach +5 V
static void mg_pullup(lv_obj_t *f)
{
    rechteck(f, 10, 30, 60, 50);
    beschriftung(f, "µC", 28, 46);
    linie(f, { P(70, 50), P(150, 50) });
    beschriftung(f, "Pin", 80, 30);
    punkt(f, 150, 50);

    beschriftung(f, "+5 V", 96, 2);
    linie(f, { P(134, 10), P(150, 10) });
    bt_widerstand(f, 150, 30, true, "10 kΩ");
    bt_taster(f, 150, 70, true, nullptr);
    bt_masse(f, 150, 90);
    beschriftung(f, "Pull-up", 196, 84, COLOR_HIGHLIGHT);
}

// Taster nach +5 V, Widerstand zieht den Pin nach Masse
static void mg_pulldown(lv_obj_t *f)
{
    rechteck(f, 10, 30, 60, 50);
    beschriftung(f, "µC", 28, 46);
    linie(f, { P(70, 50), P(150, 50) });
    beschriftung(f, "Pin", 80, 30);
    punkt(f, 150, 50);

    beschriftung(f, "+5 V", 96, 2);
    linie(f, { P(134, 10), P(150, 10) });
    bt_taster(f, 150, 30, true, nullptr);
    bt_widerstand(f, 150, 70, true, "10 kΩ");
    bt_masse(f, 150, 90);
    beschriftung(f, "Pull-down", 196, 22, COLOR_HIGHLIGHT);
}

// Prellender Kontakt: das Signal springt mehrmals hin und her
static void mg_prellen(lv_obj_t *f)
{
    pfeil(f, P(10, 100), P(272, 100), 1);
    beschriftung(f, "t", 262, 78);
    beschriftung(f, "LOW", 10, 64);
    beschriftung(f, "HIGH", 200, 34);
    beschriftung(f, "Prellen", 88, 4, COLOR_HIGHLIGHT);

    linie(f, { P(10, 90), P(90, 90), P(90, 30), P(96, 30), P(96, 86),
               P(102, 86), P(102, 30), P(108, 30), P(108, 74),
               P(113, 74), P(113, 30), P(120, 30), P(120, 58),
               P(124, 58), P(124, 30), P(260, 30) });
}

// Treppe eines ADC mit 3 Bit (8 Stufen)
static void mg_adc(lv_obj_t *f)
{
    pfeil(f, P(36, 100), P(36, 4));
    pfeil(f, P(36, 100), P(272, 100));
    beschriftung(f, "Wert", 44, 0);
    beschriftung(f, "U", 262, 80);

    lv_point_precise_t p[17];
    int n = 0;
    for (int k = 0; k < 8; k++)
    {
        p[n].x = 36 + 28 * k;
        p[n].y = 96 - 11 * k;
        n++;
        p[n].x = 36 + 28 * (k + 1);
        p[n].y = 96 - 11 * k;
        n++;
    }
    linie(f, p, n, 2);
    beschriftung(f, "3 Bit = 8 Stufen", 128, 80, COLOR_HIGHLIGHT);
}

// Eine PWM-Spur mit 4 Perioden zu je 48 Punkten
static void pwm_spur(lv_obj_t *f, int oben, int ein)
{
    int unten = oben + 28;
    lv_point_precise_t p[17];
    int n = 0;
    for (int i = 0; i < 4; i++)
    {
        int x = 20 + 48 * i;
        p[n].x = x;       p[n].y = unten; n++;
        p[n].x = x;       p[n].y = oben;  n++;
        p[n].x = x + ein; p[n].y = oben;  n++;
        p[n].x = x + ein; p[n].y = unten; n++;
    }
    p[n].x = 212;
    p[n].y = unten;
    n++;
    linie(f, p, n, 2);
}

static void mg_pwm(lv_obj_t *f)
{
    pwm_spur(f, 10, 12);
    beschriftung(f, "25 %", 226, 16, COLOR_HIGHLIGHT);
    pwm_spur(f, 66, 36);
    beschriftung(f, "75 %", 226, 72, COLOR_HIGHLIGHT);
}

// Relais über NPN-Transistor mit Freilaufdiode
static void mg_relais(lv_obj_t *f)
{
    beschriftung(f, "Pin", 8, 62);
    linie(f, { P(40, 70), P(60, 70) });
    bt_widerstand(f, 80, 70, false, "1 kΩ");
    bt_npn(f, 120, 70, nullptr);
    bt_masse(f, 130, 90);

    beschriftung(f, "+5 V", 58, 2);
    linie(f, { P(96, 10), P(190, 10) });
    punkt(f, 130, 10);
    bt_relais(f, 130, 30, true, "K1");
    linie(f, { P(130, 50), P(190, 50) });
    punkt(f, 130, 50);
    bt_diode(f, 190, 30, NACH_OBEN, nullptr);
    beschriftung(f, "Freilauf-", 202, 14, COLOR_HIGHLIGHT);
    beschriftung(f, "diode", 202, 32, COLOR_HIGHLIGHT);
}

// --- Arduino ---

// Arduino Uno stark vereinfacht
static void ma_uno(lv_obj_t *f)
{
    rechteck(f, 42, 20, 234, 70);
    rechteck(f, 0, 26, 42, 22);
    beschriftung(f, "USB", 4, 29);
    rechteck(f, 0, 58, 42, 22);
    beschriftung(f, "DC", 10, 61);

    // Digitale Pins oben, D13 links bis D0 rechts
    for (int i = 0; i < 14; i++)
    {
        rechteck(f, 100 + 12 * i, 24, 8, 8, 1, true);
    }
    beschriftung(f, "D13", 94, 3);
    beschriftung(f, "digital", 150, 3);
    beschriftung(f, "D0", 252, 3);

    rechteck(f, 100, 44, 120, 24);
    beschriftung(f, "ATmega328P", 108, 48);

    // Unten: Versorgung und analoge Eingänge
    for (int i = 0; i < 6; i++)
    {
        rechteck(f, 60 + 12 * i, 78, 8, 8, 1, true);
        rechteck(f, 176 + 12 * i, 78, 8, 8, 1, true);
    }
    beschriftung(f, "5V GND Vin", 52, 93);
    beschriftung(f, "A0-A5", 188, 93);
}

// Taster am Pin mit internem Pull-up
static void ma_taster(lv_obj_t *f)
{
    rechteck(f, 10, 2, 120, 104);
    beschriftung(f, "+5 V", 26, 6);
    linie(f, { P(64, 14), P(90, 14) });
    bt_widerstand(f, 90, 34, true, nullptr);
    beschriftung(f, "20-50 kΩ", 16, 26);
    beschriftung(f, "intern", 22, 80, COLOR_HIGHLIGHT);

    linie(f, { P(90, 54), P(180, 54) });
    beschriftung(f, "D2", 140, 34);
    bt_taster(f, 180, 74, true, nullptr);
    bt_masse(f, 180, 94);
}

// Poti als Spannungsteiler an A0
static void ma_poti(lv_obj_t *f)
{
    rechteck(f, 10, 30, 60, 50);
    beschriftung(f, "Uno", 24, 46);
    bt_masse(f, 40, 80);

    linie(f, { P(70, 55), P(130, 55) });
    beschriftung(f, "A0", 90, 34);
    beschriftung(f, "+5 V", 160, 4);
    linie(f, { P(150, 12), P(150, 35) });
    bt_poti(f, 150, 55, true, "10 kΩ");
    bt_masse(f, 150, 75);
}

// LDR mit festem Widerstand als Spannungsteiler an A0
static void ma_ldr(lv_obj_t *f)
{
    rechteck(f, 10, 25, 60, 50);
    beschriftung(f, "Uno", 24, 41);
    bt_masse(f, 40, 75);

    beschriftung(f, "+5 V", 98, 2);
    linie(f, { P(136, 10), P(150, 10) });
    bt_widerstand(f, 150, 30, true, "10 kΩ");
    linie(f, { P(70, 50), P(150, 50) });
    punkt(f, 150, 50);
    beschriftung(f, "A0", 90, 30);
    bt_ldr(f, 150, 70, true, "LDR");
    bt_masse(f, 150, 90);
}
// INHALT-BILDER-ENDE

// Bilder für ESP32 und Raspberry Pi
// INHALT-BILDER2-ANFANG
// INHALT-BILDER2-ENDE


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------
//
// Titel, Bild, Code, Text, Lösung

static const Thema GRUNDLAGEN[] =
{
// INHALT-GRUNDLAGEN-ANFANG
    {
        "Was ist ein µC?", nullptr, nullptr,
        "Ein Mikrocontroller (kurz µC oder MCU) ist ein kompletter kleiner "
        "Computer auf einem einzigen Chip: Prozessor, Speicher und Ein- und "
        "Ausgänge sind schon eingebaut. Ein Mikroprozessor im PC ist nur das "
        "Rechenwerk, RAM und Festplatte sitzen außen. µCs stecken in "
        "Waschmaschinen, Autos, Fernbedienungen und Spielzeug. Sie sind "
        "billig, sparsam und erledigen meist genau eine Aufgabe.",
        nullptr
    },
    {
        "Aufbau", mg_aufbau, nullptr,
        "CPU: führt das Programm Befehl für Befehl aus.\n"
        "Flash: speichert das Programm, bleibt ohne Strom erhalten.\n"
        "RAM: Arbeitsspeicher für Variablen, ist nach dem Ausschalten leer.\n"
        "Takt: gibt den Rhythmus für alles vor.\n"
        "Peripherie: Bausteine für die Außenwelt, z. B. GPIO-Pins, ADC, "
        "Timer und UART. Ein interner Bus verbindet alles.",
        nullptr
    },
    {
        "Taktfrequenz", nullptr,
        "Arduino Uno       16 MHz\n"
        "ESP8266      80/160 MHz\n"
        "ESP32       bis 240 MHz\n"
        "PC-Prozessor  ca. 4 GHz",
        "Der Takt ist wie ein Metronom: Bei jedem Takt macht die CPU einen "
        "kleinen Arbeitsschritt. 16 MHz heißt 16 Millionen Takte pro "
        "Sekunde, ein Takt dauert also 1 / 16 MHz = 62,5 ns. Mehr Takt "
        "ist schneller, braucht aber auch mehr Strom.",
        nullptr
    },
    {
        "GPIO", nullptr, nullptr,
        "GPIO heißt General Purpose Input/Output: ein Pin, den du per "
        "Programm als Eingang oder Ausgang einstellst.\n"
        "Ausgang: Der µC legt den Pin auf HIGH (Betriebsspannung) oder "
        "LOW (0 V), z. B. für eine LED.\n"
        "Eingang: Der µC liest, ob am Pin HIGH oder LOW anliegt, z. B. "
        "von einem Taster.",
        nullptr
    },
    {
        "HIGH und LOW", nullptr,
        "       Uno (5 V)  ESP32 (3,3 V)\n"
        "HIGH   ab 3,0 V   ab 2,5 V\n"
        "LOW   bis 1,5 V  bis 0,8 V",
        "Digital gibt es nur zwei Zustände: HIGH (1) und LOW (0). Ein "
        "Eingang erkennt HIGH sicher erst ab einer Schwelle, LOW nur "
        "unterhalb einer zweiten Schwelle (ungefähre Werte oben). "
        "Dazwischen ist das Ergebnis zufällig – diesen Bereich muss "
        "eine Schaltung vermeiden.",
        nullptr
    },
    {
        "5 V und 3,3 V", nullptr, nullptr,
        "Der Arduino Uno arbeitet mit 5 V. ESP32, ESP8266, Raspberry Pi "
        "und Pico arbeiten mit 3,3 V, ihre Pins vertragen KEINE 5 V! Ein "
        "5-V-Signal kann den Pin zerstören. Abhilfe: ein Pegelwandler "
        "(Level Shifter) oder ein Spannungsteiler, z. B. 1 kΩ in Reihe "
        "und 2 kΩ nach GND: 5 V · 2/3 ≈ 3,3 V. Umgekehrt erkennt der Uno "
        "3,3 V meist noch als HIGH (ab 3,0 V), aber nur knapp.",
        nullptr
    },
    {
        "Strom pro Pin", nullptr, nullptr,
        "Ein Pin ist kein Netzteil! Beim Arduino Uno sind 40 mA pro Pin "
        "die absolute Grenze, sicher sind ca. 20 mA. Alle Pins zusammen "
        "höchstens ca. 200 mA. Beim ESP32 rechnet man mit höchstens ca. "
        "20 mA, beim Raspberry Pi mit ca. 16 mA pro Pin. Für mehr Strom "
        "schaltet der Pin einen Transistor.",
        nullptr
    },
    {
        "LED am Pin", mg_led, nullptr,
        "Eine LED braucht immer einen Vorwiderstand, sonst fließt zu viel "
        "Strom und LED oder Pin gehen kaputt. Ist der Pin HIGH, fließt "
        "Strom vom Pin durch Widerstand und LED nach GND: Die LED "
        "leuchtet.\n"
        "R = (U - UF) / I\n"
        "U: Spannung am Pin, UF: Durchlassspannung der LED (rot ca. 2 V), "
        "I: gewünschter Strom.",
        nullptr
    },
    {
        "Aufgabe: R für LED", nullptr, nullptr,
        "Ein Uno (5 V) soll eine rote LED (UF = 2 V) mit 15 mA betreiben. "
        "Wie groß muss der Vorwiderstand sein? Welchen Normwert nimmst du?",
        "R = (5 V - 2 V) / 0,015 A = 200 Ω\n"
        "Normwert: 220 Ω (der nächstgrößere aus der E12-Reihe)\n"
        "Dann fließen I = 3 V / 220 Ω ≈ 13,6 mA."
    },
    {
        "Pull-up", mg_pullup, nullptr,
        "Ein offener Eingang „schwebt“: Er fängt Störungen ein und liest "
        "zufällig HIGH oder LOW. Ein Pull-up-Widerstand (z. B. 10 kΩ) "
        "zieht den Pin nach +5 V: Offen liest er HIGH. Drückst du den "
        "Taster, verbindet er den Pin mit GND: LOW. Viele µCs haben "
        "Pull-ups schon eingebaut (intern, beim Uno ca. 20–50 kΩ).",
        nullptr
    },
    {
        "Pull-down", mg_pulldown, nullptr,
        "Umgekehrt geht es auch: Der Widerstand zieht den Pin nach GND, "
        "der Taster liegt zwischen Pin und +5 V. Offen: LOW, gedrückt: "
        "HIGH. Der Uno hat keine internen Pull-downs, du brauchst also "
        "einen externen Widerstand. Der ESP32 hat an den meisten Pins "
        "interne Pull-ups und Pull-downs.",
        nullptr
    },
    {
        "Entprellen", mg_prellen, nullptr,
        "Ein mechanischer Kontakt federt beim Schließen kurz nach: Einige "
        "Millisekunden springt das Signal zwischen HIGH und LOW hin und "
        "her. Der µC ist so schnell, dass er mehrere Drücke zählt.\n"
        "Software: nach einer Änderung ca. 20–50 ms warten und erst dann "
        "den Zustand übernehmen.\n"
        "Hardware: kleiner Kondensator am Pin (RC-Glied).",
        nullptr
    },
    {
        "Analoge Eingänge", mg_adc, nullptr,
        "Ein ADC (Analog-Digital-Wandler) misst eine Spannung und macht "
        "daraus eine Zahl. Die Auflösung sagt, wie viele Stufen es gibt:\n"
        "10 Bit = 1024 Stufen (0 bis 1023), z. B. Uno\n"
        "12 Bit = 4096 Stufen (0 bis 4095), z. B. ESP32\n"
        "Das Bild zeigt nur 3 Bit = 8 Stufen. Der größte Wert entspricht "
        "ungefähr der Referenzspannung (Uno: 5 V).",
        nullptr
    },
    {
        "Aufgabe: ADC", nullptr, nullptr,
        "a) Ein Uno (10 Bit, 5 V) liest den Wert 614. Wie groß ist eine "
        "Stufe, wie groß die Spannung?\n"
        "b) Ein ESP32 (12 Bit, 3,3 V) liest 2048. Welche Spannung ist das?",
        "a) Stufe: 5 V / 1024 ≈ 4,9 mV\n"
        "U = 614 · 5 V / 1024 ≈ 3,0 V\n"
        "b) U = 2048 · 3,3 V / 4096 = 1,65 V\n"
        "(Der ADC des ESP32 ist allerdings recht ungenau.)"
    },
    {
        "PWM", mg_pwm, nullptr,
        "Viele µCs können keine echte Zwischenspannung ausgeben. Bei PWM "
        "(Pulsweitenmodulation) schaltet der Pin sehr schnell ein und aus. "
        "Der Tastgrad sagt, welcher Anteil einer Periode HIGH ist. Bei "
        "25 % leuchtet eine LED schwächer, ein Motor läuft langsamer.\n"
        "Mittelwert: U = Tastgrad · U(HIGH)",
        nullptr
    },
    {
        "Aufgabe: PWM", nullptr, nullptr,
        "Ein PWM-Signal hat 5 V und 500 Hz. Pro Periode ist es 0,5 ms "
        "lang HIGH. Wie groß sind Periodendauer, Tastgrad und Mittelwert "
        "der Spannung?",
        "T = 1 / 500 Hz = 2 ms\n"
        "Tastgrad = 0,5 ms / 2 ms = 25 %\n"
        "Mittelwert = 0,25 · 5 V = 1,25 V"
    },
    {
        "DAC", nullptr, nullptr,
        "Ein DAC (Digital-Analog-Wandler) macht das Gegenteil des ADC: "
        "Aus einer Zahl wird eine echte Spannung. Damit kann man z. B. "
        "Töne oder Kurven ausgeben. Der Arduino Uno (R3) hat keinen DAC, "
        "nur PWM. Der klassische ESP32 hat zwei DACs mit 8 Bit (GPIO 25 "
        "und 26): Wert 0 bis 255 ergibt 0 bis ca. 3,3 V.",
        nullptr
    },
    {
        "Interrupts", nullptr, nullptr,
        "Ein Interrupt (Unterbrechung) hält das laufende Programm sofort "
        "an. Der µC springt in eine kleine Funktion, die ISR (Interrupt "
        "Service Routine), und macht danach dort weiter, wo er war. So "
        "verpasst er keine kurzen Ereignisse, z. B. einen Impuls von "
        "einem Sensor. Eine ISR muss sehr kurz sein: kein delay(), kein "
        "Serial.print().",
        nullptr
    },
    {
        "Timer", nullptr, nullptr,
        "Ein Timer ist ein Zähler in der Hardware, der mit dem Takt "
        "hochzählt – ganz unabhängig vom Programm. Damit misst man Zeiten "
        "(millis() nutzt einen Timer), erzeugt PWM oder löst regelmäßig "
        "einen Interrupt aus. Der Uno hat drei Timer: Timer0 und Timer2 "
        "mit 8 Bit, Timer1 mit 16 Bit.",
        nullptr
    },
    {
        "UART, I2C, SPI", nullptr,
        "UART  2 Leitungen  TX, RX\n"
        "I2C   2 Leitungen  SDA, SCL\n"
        "SPI   4 Leitungen  MOSI, MISO,\n"
        "                   SCK, CS",
        "Über serielle Schnittstellen spricht der µC mit Sensoren, "
        "Displays und dem PC. Dazu kommt immer GND.\n"
        "UART: zwei Geräte, TX an RX über Kreuz.\n"
        "I2C: Bus mit Adressen, viele Geräte an zwei Leitungen.\n"
        "SPI: schnell, jedes Gerät hat eine eigene CS-Leitung.\n"
        "Mehr dazu unter Elektrotechnik → Schnittstellen.",
        nullptr
    },
    {
        "Versorgung", nullptr, nullptr,
        "Arduino Uno: über USB (5 V) oder über Hohlbuchse bzw. Vin mit "
        "7–12 V. Ein Spannungsregler auf dem Board macht daraus 5 V und "
        "3,3 V. Am 5V-Pin darf man auch direkt geregelte 5 V einspeisen, "
        "aber nie mehr!\n"
        "ESP32-Boards: USB (5 V) oder 5 V am 5V/VIN-Pin, ein Regler macht "
        "3,3 V.\n"
        "Wichtig: Alle Teile brauchen eine gemeinsame Masse (GND).",
        nullptr
    },
    {
        "Bootloader", nullptr, nullptr,
        "Der Bootloader ist ein kleines Programm, das fest im Flash "
        "sitzt. Nach einem Reset wartet er kurz, ob über USB ein neues "
        "Programm kommt, und schreibt es in den Flash („flashen“). Kommt "
        "nichts, startet er dein Programm. Deshalb brauchst du beim "
        "Arduino kein extra Programmiergerät. Ohne Bootloader flasht man "
        "über ISP (Uno) oder SWD (ARM-Chips wie STM32).",
        nullptr
    },
    {
        "setup() und loop()", nullptr,
        "void setup() {\n"
        "  // einmal beim Start\n"
        "}\n"
        "\n"
        "void loop() {\n"
        "  // immer wieder\n"
        "}",
        "Fast jedes µC-Programm hat diese Form: Erst wird alles "
        "eingestellt (Pins, Schnittstellen), dann läuft eine "
        "Endlosschleife. Ein µC hat kein Betriebssystem, zu dem er "
        "zurückkehren könnte – das Programm endet nie. Beim Arduino ruft "
        "eine versteckte main()-Funktion setup() einmal und loop() immer "
        "wieder auf.",
        nullptr
    },
    {
        "Speicherarten", nullptr,
        "          Uno     ESP32\n"
        "Flash   32 KB     4 MB *\n"
        "RAM      2 KB   520 KB\n"
        "EEPROM   1 KB      -",
        "Flash: Programm, bleibt ohne Strom erhalten.\n"
        "RAM: Variablen, nach dem Ausschalten leer. 2 KB beim Uno sind "
        "schnell voll!\n"
        "EEPROM: kleiner Speicher für Daten, die bleiben sollen (z. B. "
        "Einstellungen), ca. 100 000 Schreibvorgänge pro Zelle. Der ESP32 "
        "speichert solche Daten im Flash.\n"
        "* Flash-Chip auf dem Modul, meist 4 MB",
        nullptr
    },
    {
        "Schlafmodus", nullptr, nullptr,
        "Im Schlafmodus schaltet der µC CPU und Takt teilweise ab und "
        "braucht dann nur noch Mikroampere statt Milliampere. Er wacht "
        "durch einen Interrupt auf, z. B. von einem Taster, einem Timer "
        "oder dem Watchdog. Wichtig für Geräte mit Batterie. Achtung: Ein "
        "ganzes Board (USB-Chip, Regler, Power-LED) braucht oft viel mehr "
        "Strom als der µC selbst.",
        nullptr
    },
    {
        "Watchdog", nullptr,
        "#include <avr/wdt.h>\n"
        "\n"
        "void setup() {\n"
        "  wdt_enable(WDTO_2S);\n"
        "}\n"
        "void loop() {\n"
        "  wdt_reset(); // füttern\n"
        "}",
        "Der Watchdog („Wachhund“) ist ein Timer, der den µC neu startet, "
        "wenn das Programm hängt. Das Programm muss ihn regelmäßig "
        "zurücksetzen („füttern“). Hängt es z. B. in einer Endlosschleife, "
        "läuft der Watchdog ab (hier nach 2 s) und löst einen Reset aus. "
        "So läuft ein Gerät nach einem Fehler von selbst weiter.",
        nullptr
    },
    {
        "Last schalten", mg_relais, nullptr,
        "Relais, Motoren und Lampen brauchen viel mehr Strom, als ein Pin "
        "liefern kann. Der Pin schaltet deshalb nur einen Transistor (über "
        "ca. 1 kΩ an der Basis), und der Transistor schaltet die Last. "
        "Bei Spulen (Relais, Motor) gehört eine Freilaufdiode parallel: "
        "Beim Abschalten erzeugt die Spule eine hohe Spannung, die Diode "
        "leitet sie ab. Statt NPN geht auch ein Logic-Level-MOSFET.",
        nullptr
    },
    {
        "Typische Fehler", nullptr, nullptr,
        "• GND nicht verbunden: Sensor liefert Unsinn.\n"
        "• 5 V an einen 3,3-V-Pin: Pin oder Chip kaputt.\n"
        "• LED ohne Vorwiderstand.\n"
        "• Motor oder Relais direkt am Pin.\n"
        "• Eingang ohne Pull-up/-down: zufällige Werte.\n"
        "• UART: TX an TX statt TX an RX.\n"
        "• Kurzschluss zwischen 5 V und GND auf dem Steckbrett.\n"
        "• Falsches Board oder falscher Port gewählt.",
        nullptr
    },
    {
        "Beliebte Boards", nullptr,
        "Uno/Nano  ATmega328P, 5 V\n"
        "ESP8266   WLAN, 3,3 V\n"
        "ESP32     WLAN+BT, 3,3 V\n"
        "Pico      RP2040, 3,3 V\n"
        "STM32     ARM Cortex-M, 3,3 V",
        "Uno/Nano: ideal zum Einstieg, robust, viele Anleitungen.\n"
        "ESP8266/ESP32: günstig und mit WLAN, für das Internet der Dinge "
        "(IoT).\n"
        "Raspberry Pi Pico: schnell, günstig, auch mit MicroPython.\n"
        "STM32: viel Leistung, oft in der Industrie.\n"
        "Der „große“ Raspberry Pi ist dagegen kein µC, sondern ein kleiner "
        "Linux-Computer.",
        nullptr
    },
// INHALT-GRUNDLAGEN-ENDE
};

static const Thema ARDUINO[] =
{
// INHALT-ARDUINO-ANFANG
    {
        "Arduino Uno", ma_uno, nullptr,
        "Das bekannteste Board (Uno R3):\n"
        "µC ATmega328P, 16 MHz, 5 V\n"
        "14 digitale Pins D0–D13, davon 6 mit PWM (~)\n"
        "6 analoge Eingänge A0–A5 (10 Bit)\n"
        "32 KB Flash, 2 KB RAM, 1 KB EEPROM\n"
        "D0 und D1 sind die serielle Schnittstelle zum USB. An D13 hängt "
        "eine kleine LED auf dem Board.",
        nullptr
    },
    {
        "Arduino IDE", nullptr, nullptr,
        "Die Arduino IDE ist das kostenlose Programm, in dem du Programme "
        "schreibst und hochlädst (arduino.cc). Ein Programm heißt bei "
        "Arduino „Sketch“ und hat die Endung .ino.\n"
        "Haken: Überprüfen (kompilieren)\n"
        "Pfeil →: Hochladen\n"
        "Lupe oben rechts: serieller Monitor",
        nullptr
    },
    {
        "Board und Port", nullptr, nullptr,
        "Vor dem ersten Hochladen: Werkzeuge → Board → „Arduino Uno“ "
        "wählen. Dann unter Werkzeuge → Port den Anschluss wählen: Windows "
        "COM3, COM4 ..., Linux /dev/ttyACM0 oder /dev/ttyUSB0. Kein Port "
        "zu sehen? Anderes USB-Kabel probieren (manche können nur laden) "
        "oder den Treiber installieren (z. B. CH340 bei Nachbauten).",
        nullptr
    },
    {
        "Blink", mg_led,
        "void setup() {\n"
        "  pinMode(13, OUTPUT);\n"
        "}\n"
        "void loop() {\n"
        "  digitalWrite(13, HIGH);\n"
        "  delay(1000);\n"
        "  digitalWrite(13, LOW);\n"
        "  delay(1000);\n"
        "}",
        "Das „Hallo Welt“ der Mikrocontroller: Die LED an Pin 13 ist 1 s "
        "an und 1 s aus. delay(1000) wartet 1000 ms. Die LED auf dem "
        "Board (LED_BUILTIN) hängt schon an Pin 13, eine eigene LED "
        "schließt du wie im Bild an.",
        nullptr
    },
    {
        "pinMode()", nullptr,
        "pinMode(7, OUTPUT);\n"
        "pinMode(2, INPUT);\n"
        "pinMode(3, INPUT_PULLUP);",
        "Legt fest, was ein Pin tut. Steht meist in setup().\n"
        "OUTPUT: Ausgang.\n"
        "INPUT: Eingang ohne Widerstand, braucht einen externen Pull-up "
        "oder Pull-down.\n"
        "INPUT_PULLUP: Eingang mit internem Pull-up, ein offener Pin "
        "liest HIGH.",
        nullptr
    },
    {
        "digitalWrite()", nullptr,
        "digitalWrite(7, HIGH); // 5 V\n"
        "digitalWrite(7, LOW);  // 0 V",
        "Schaltet einen Ausgang auf HIGH (beim Uno 5 V) oder LOW (0 V). "
        "Der Pin muss vorher mit pinMode(7, OUTPUT) zum Ausgang werden. "
        "Vergisst du das, schaltet digitalWrite() nur den internen Pull-up "
        "ein und aus – eine LED glimmt dann nur schwach.",
        nullptr
    },
    {
        "digitalRead()", nullptr,
        "int s = digitalRead(2);\n"
        "if (s == HIGH) {\n"
        "  // Pin 2 ist HIGH\n"
        "}",
        "Liest einen digitalen Eingang und liefert HIGH (1) oder LOW (0). "
        "Der Pin sollte nie offen sein: Nimm INPUT_PULLUP oder einen "
        "externen Pull-up bzw. Pull-down.",
        nullptr
    },
    {
        "Taster abfragen", ma_taster,
        "void setup() {\n"
        "  pinMode(2, INPUT_PULLUP);\n"
        "  pinMode(13, OUTPUT);\n"
        "}\n"
        "void loop() {\n"
        "  bool gedrueckt =\n"
        "    digitalRead(2) == LOW;\n"
        "  digitalWrite(13, gedrueckt);\n"
        "}",
        "Am einfachsten: Taster zwischen Pin und GND, interner Pull-up an. "
        "Offen liest der Pin HIGH, gedrückt LOW – also „verkehrt herum“. "
        "Hier leuchtet die LED, solange der Taster gedrückt ist. Ein "
        "externer Widerstand ist nicht nötig.",
        nullptr
    },
    {
        "delay() blockiert", nullptr, nullptr,
        "delay(1000) hält das ganze Programm 1 s an. In dieser Zeit "
        "reagiert der Arduino auf nichts: Ein Tastendruck wird verpasst, "
        "eine zweite LED blinkt nicht weiter. Für kleine Tests ist delay() "
        "in Ordnung. Sollen mehrere Dinge gleichzeitig passieren, nimm "
        "millis().",
        nullptr
    },
    {
        "millis()", nullptr,
        "unsigned long t0 = 0;\n"
        "bool an = false;\n"
        "\n"
        "void loop() {\n"
        "  if (millis() - t0 >= 500) {\n"
        "    t0 = millis();\n"
        "    an = !an;\n"
        "    digitalWrite(13, an);\n"
        "  }\n"
        "  // hier läuft anderes weiter\n"
        "}",
        "millis() liefert die Millisekunden seit dem Start. Statt zu "
        "warten, prüft loop() immer wieder, ob 500 ms vergangen sind – "
        "nicht blockierend. Nimm unsigned long und rechne immer „jetzt "
        "minus Start“: Dann klappt es auch beim Überlauf nach ca. 49,7 "
        "Tagen. (pinMode() in setup() nicht vergessen.)",
        nullptr
    },
    {
        "Serieller Monitor", nullptr,
        "void setup() {\n"
        "  Serial.begin(9600);\n"
        "}\n"
        "void loop() {\n"
        "  Serial.print(\"Wert: \");\n"
        "  Serial.println(42);\n"
        "  delay(1000);\n"
        "}",
        "Serial.begin(9600) startet die serielle Schnittstelle mit 9600 "
        "Baud. print() schreibt Text oder Zahlen, println() hängt einen "
        "Zeilenumbruch an. Im seriellen Monitor muss dieselbe Baudrate "
        "eingestellt sein, sonst siehst du nur Zeichensalat. Ideal für "
        "die Fehlersuche.",
        nullptr
    },
    {
        "Serial.read()", nullptr,
        "if (Serial.available() > 0) {\n"
        "  char c = Serial.read();\n"
        "  if (c == 'a') {\n"
        "    digitalWrite(13, HIGH);\n"
        "  } else if (c == 'b') {\n"
        "    digitalWrite(13, LOW);\n"
        "  }\n"
        "}",
        "Serial.available() sagt, wie viele Zeichen angekommen sind. "
        "Serial.read() holt das nächste Zeichen (oder -1, wenn keins da "
        "ist). Tippst du im seriellen Monitor „a“ und Enter, geht die LED "
        "an, bei „b“ aus. Für ganze Zahlen gibt es Serial.parseInt().",
        nullptr
    },
    {
        "analogRead()", nullptr,
        "int wert = analogRead(A0);\n"
        "float u = wert * 5.0 / 1024;\n"
        "Serial.println(u);",
        "Liest die Spannung an einem analogen Eingang (A0 bis A5). "
        "Ergebnis: 0 bis 1023 (10 Bit) für 0 bis 5 V. Eine Messung dauert "
        "ca. 0,1 ms, pinMode() ist nicht nötig. 5.0 statt 5 sorgt dafür, "
        "dass mit Kommazahlen gerechnet wird (5 / 1024 wäre 0).",
        nullptr
    },
    {
        "Aufgabe: analogRead", nullptr, nullptr,
        "analogRead(A0) liefert 300. Welche Spannung liegt an A0? Und "
        "welchen Wert erwartest du bei 4 V? (Uno, 5 V)",
        "U = 300 · 5 V / 1024 ≈ 1,46 V\n"
        "Wert = 4 V / 5 V · 1024 ≈ 819"
    },
    {
        "analogWrite()", nullptr,
        "// nur an ~Pins: 3,5,6,9,10,11\n"
        "analogWrite(9, 0);   // aus\n"
        "analogWrite(9, 128); // ca. 50 %\n"
        "analogWrite(9, 255); // voll",
        "Erzeugt ein PWM-Signal, keine echte analoge Spannung. Wert 0 bis "
        "255 ergibt einen Tastgrad von 0 bis 100 %. Frequenz ca. 490 Hz "
        "(Pin 5 und 6: ca. 980 Hz). Gut zum Dimmen einer LED oder für die "
        "Drehzahl eines Motors (mit Transistor!). pinMode() ist nicht "
        "nötig.",
        nullptr
    },
    {
        "map(), constrain()", nullptr,
        "int p = analogRead(A0);\n"
        "int h = map(p, 0, 1023, 0, 255);\n"
        "h = constrain(h, 0, 255);\n"
        "analogWrite(9, h);",
        "map() rechnet einen Bereich in einen anderen um, hier 0–1023 in "
        "0–255: Das Poti stellt die LED-Helligkeit ein. map() rechnet nur "
        "mit ganzen Zahlen und schneidet Werte außerhalb nicht ab. Das "
        "macht constrain(x, min, max): Es begrenzt x auf den Bereich.",
        nullptr
    },
    {
        "Poti auslesen", ma_poti,
        "void loop() {\n"
        "  int w = analogRead(A0);\n"
        "  Serial.println(w);\n"
        "  delay(200);\n"
        "}",
        "Ein Potentiometer (Poti) ist ein einstellbarer Spannungsteiler. "
        "Die äußeren Anschlüsse kommen an 5 V und GND, der mittlere "
        "(Schleifer) an A0. Beim Drehen ändert sich die Spannung von 0 "
        "bis 5 V, analogRead() liefert 0 bis 1023. Typisch sind 10 kΩ. "
        "Serial.begin() in setup() nicht vergessen.",
        nullptr
    },
    {
        "Helligkeit (LDR)", ma_ldr,
        "int licht = analogRead(A0);\n"
        "if (licht > 700) {   // dunkel\n"
        "  digitalWrite(13, HIGH);\n"
        "} else {\n"
        "  digitalWrite(13, LOW);\n"
        "}",
        "Ein LDR (Fotowiderstand) hat bei Licht einen kleinen, im Dunkeln "
        "einen großen Widerstand. Mit einem festen Widerstand bildet er "
        "einen Spannungsteiler. In dieser Schaltung steigt die Spannung an "
        "A0, wenn es dunkel wird. Den Schwellwert (hier 700) probierst du "
        "mit dem seriellen Monitor aus.",
        nullptr
    },
    {
        "Temperatur TMP36", nullptr,
        "int w = analogRead(A0);\n"
        "float u = w * 5.0 / 1024;\n"
        "float t = (u - 0.5) * 100;\n"
        "Serial.print(t);\n"
        "Serial.println(\" °C\");",
        "Der TMP36 gibt eine Spannung aus: 0,5 V bei 0 °C und pro Grad "
        "10 mV mehr. Also T = (U - 0,5 V) · 100 °C/V. Beispiel: 0,75 V "
        "ergibt 25 °C. Anschlüsse (flache Seite zu dir): links +Vs an "
        "5 V, Mitte Vout an A0, rechts GND.",
        nullptr
    },
    {
        "DHT22", nullptr,
        "#include <DHT.h>\n"
        "DHT dht(2, DHT22);\n"
        "void setup() {\n"
        "  Serial.begin(9600);\n"
        "  dht.begin();\n"
        "}\n"
        "void loop() {\n"
        "  Serial.println(\n"
        "    dht.readTemperature());\n"
        "  delay(2000);\n"
        "}",
        "Der DHT22 misst Temperatur und Luftfeuchte und sendet die Werte "
        "digital über eine Datenleitung (hier Pin 2, mit ca. 10 kΩ "
        "Pull-up – Module haben ihn oft schon). readHumidity() liefert "
        "die Feuchte in %. Höchstens alle 2 s messen. Bei einem Fehler "
        "kommt „nan“. Bibliothek: „DHT sensor library“ von Adafruit.",
        nullptr
    },
    {
        "Servo", nullptr,
        "#include <Servo.h>\n"
        "Servo s;\n"
        "void setup() {\n"
        "  s.attach(9);\n"
        "}\n"
        "void loop() {\n"
        "  s.write(0);   delay(1000);\n"
        "  s.write(90);  delay(1000);\n"
        "  s.write(180); delay(1000);\n"
        "}",
        "Ein Modellbau-Servo dreht auf einen Winkel von 0 bis 180°. Drei "
        "Kabel: braun = GND, rot = 5 V, orange = Signal. write() stellt "
        "den Winkel ein. Größere Servos nicht aus dem 5V-Pin versorgen, "
        "sondern aus einem eigenen Netzteil (GND verbinden!). Servo.h "
        "belegt Timer1: analogWrite() an Pin 9 und 10 geht dann nicht.",
        nullptr
    },
    {
        "Schrittmotor", nullptr,
        "#include <Stepper.h>\n"
        "// 28BYJ-48 mit ULN2003\n"
        "Stepper m(2048, 8, 10, 9, 11);\n"
        "void setup() {\n"
        "  m.setSpeed(10); // U/min\n"
        "}\n"
        "void loop() {\n"
        "  m.step(2048);  // 1 Umdrehung\n"
        "  m.step(-2048); // zurück\n"
        "}",
        "Ein Schrittmotor dreht in festen kleinen Schritten, ideal für "
        "genaue Positionen. Er braucht immer einen Treiber, nie direkt an "
        "die Pins! Der 28BYJ-48 hat ca. 2048 Schritte pro Umdrehung, "
        "IN1–IN4 des ULN2003 kommen an Pin 8, 9, 10, 11 (im Code steht "
        "bei diesem Motor 8, 10, 9, 11). Gleichstrommotoren steuert man "
        "mit einer H-Brücke wie L298N oder TB6612.",
        nullptr
    },
    {
        "tone() und Summer", nullptr,
        "tone(8, 440);       // an\n"
        "delay(500);\n"
        "noTone(8);          // aus\n"
        "tone(8, 1000, 200); // 200 ms",
        "tone(pin, frequenz) erzeugt ein Rechtecksignal, z. B. 440 Hz = "
        "Kammerton a. Mit einem dritten Wert endet der Ton nach so vielen "
        "ms. Dafür brauchst du einen passiven Summer (Piezo). Ein aktiver "
        "Summer piept schon bei HIGH, aber immer gleich hoch. tone() stört "
        "PWM an Pin 3 und 11.",
        nullptr
    },
    {
        "Bibliotheken", nullptr,
        "#include <Servo.h>\n"
        "#include \"sensor.h\"",
        "Eine Bibliothek (Library) ist fertiger Code, z. B. für Displays "
        "oder Sensoren. Installieren: Werkzeuge → Bibliotheken verwalten, "
        "Namen suchen, „Installieren“. Einbinden mit #include ganz oben im "
        "Sketch: < > für installierte Bibliotheken, \" \" für eigene "
        "Dateien im Sketch-Ordner. Beispiele: Datei → Beispiele.",
        nullptr
    },
    {
        "I2C mit Wire", nullptr,
        "#include <Wire.h>\n"
        "void setup() {\n"
        "  Serial.begin(9600);\n"
        "  Wire.begin();\n"
        "  for (byte a=1; a<127; a++) {\n"
        "    Wire.beginTransmission(a);\n"
        "    if (!Wire.endTransmission())\n"
        "      Serial.println(a, HEX);\n"
        "  }\n"
        "}\n"
        "void loop() {}",
        "Die Bibliothek Wire steuert den I2C-Bus. Beim Uno: SDA = A4, "
        "SCL = A5. Jedes Gerät hat eine Adresse, z. B. 0x3C (OLED) oder "
        "0x27 (LCD mit PCF8574). Dieser Scanner zeigt alle gefundenen "
        "Adressen: endTransmission() liefert 0, wenn ein Gerät antwortet. "
        "Für das Gerät selbst nimmst du meist eine fertige Bibliothek.",
        nullptr
    },
    {
        "OLED-Display", nullptr,
        "#include <Adafruit_SSD1306.h>\n"
        "Adafruit_SSD1306 d(128, 64);\n"
        "void setup() {\n"
        "  d.begin(SSD1306_SWITCHCAPVCC,\n"
        "          0x3C);\n"
        "  d.clearDisplay();\n"
        "  d.setTextColor(SSD1306_WHITE);\n"
        "  d.setCursor(0, 0);\n"
        "  d.print(\"Hallo!\");\n"
        "  d.display();\n"
        "}",
        "Kleine OLED-Displays (0,96 Zoll, 128 × 64 Pixel, Chip SSD1306) "
        "hängen am I2C-Bus: VCC, GND, SDA an A4, SCL an A5. Bibliotheken: "
        "„Adafruit SSD1306“ und „Adafruit GFX“. Gezeichnet wird erst im "
        "RAM, display() schickt alles zum Display. Der Puffer braucht "
        "1 KB – die Hälfte des RAMs vom Uno!",
        nullptr
    },
    {
        "Datentypen", nullptr,
        "Typ    Bit  Bereich (Uno)\n"
        "bool     8  true / false\n"
        "byte     8  0 bis 255\n"
        "int     16  -32768 bis 32767\n"
        "long    32  ca. ±2,1 Mrd.\n"
        "float   32  ca. 7 Stellen",
        "Achtung: Auf dem Uno hat int nur 16 Bit! Über 32767 geht es "
        "nicht, der Wert springt dann ins Negative (Überlauf). Für große "
        "Zahlen und millis() nimm long bzw. unsigned long. double ist auf "
        "dem Uno dasselbe wie float. Auf dem ESP32 hat int 32 Bit.",
        nullptr
    },
    {
        "Aufgabe: Überlauf", nullptr,
        "int a = 300;\n"
        "int b = 200;\n"
        "int c = a * b;\n"
        "Serial.println(c);",
        "Was gibt dieses Programm auf dem Uno aus? Warum?",
        "Ausgabe: -5536\n"
        "300 · 200 = 60000 passt nicht in int (höchstens 32767). Mit "
        "16 Bit gerechnet ergibt sich 60000 - 65536 = -5536.\n"
        "Abhilfe: long c = (long)a * b;"
    },
    {
        "if und else", nullptr,
        "int t = analogRead(A0);\n"
        "if (t > 800) {\n"
        "  Serial.println(\"hoch\");\n"
        "} else if (t > 300) {\n"
        "  Serial.println(\"mittel\");\n"
        "} else {\n"
        "  Serial.println(\"niedrig\");\n"
        "}",
        "if prüft eine Bedingung. Vergleiche: == gleich, != ungleich, "
        "<, >, <=, >=. Verknüpfen mit && (und), || (oder), ! (nicht). "
        "Achtung: = ist eine Zuweisung, == ein Vergleich. if (x = 5) ist "
        "ein typischer Fehler – die Bedingung ist dann immer wahr.",
        nullptr
    },
    {
        "for und while", nullptr,
        "for (int i = 0; i < 5; i++) {\n"
        "  digitalWrite(13, HIGH);\n"
        "  delay(100);\n"
        "  digitalWrite(13, LOW);\n"
        "  delay(100);\n"
        "}\n"
        "while (digitalRead(2) == HIGH) {\n"
        "  // warten bis gedrückt\n"
        "}",
        "for wiederholt eine feste Anzahl: Hier blinkt die LED 5-mal "
        "(i = 0, 1, 2, 3, 4). while wiederholt, solange die Bedingung "
        "wahr ist: Hier wartet das Programm, bis der Taster an Pin 2 "
        "(INPUT_PULLUP) gedrückt wird. Vorsicht: Auch while kann "
        "blockieren wie delay().",
        nullptr
    },
    {
        "Eigene Funktionen", nullptr,
        "void blinken(int pin, int n) {\n"
        "  for (int i = 0; i < n; i++) {\n"
        "    digitalWrite(pin, HIGH);\n"
        "    delay(200);\n"
        "    digitalWrite(pin, LOW);\n"
        "    delay(200);\n"
        "  }\n"
        "}\n"
        "int doppelt(int x) {\n"
        "  return x * 2;\n"
        "}",
        "Eine Funktion fasst Code unter einem Namen zusammen. Vor dem "
        "Namen steht der Rückgabetyp (void = gibt nichts zurück), in "
        "Klammern stehen die Parameter. Aufruf: blinken(13, 3); oder "
        "int y = doppelt(21); Die Arduino IDE erlaubt auch Funktionen, "
        "die erst unter loop() stehen.",
        nullptr
    },
    {
        "Arrays", nullptr,
        "int leds[] = {3, 5, 6, 9};\n"
        "\n"
        "void setup() {\n"
        "  for (int i = 0; i < 4; i++) {\n"
        "    pinMode(leds[i], OUTPUT);\n"
        "  }\n"
        "}",
        "Ein Array speichert mehrere Werte gleichen Typs unter einem "
        "Namen. Der Index beginnt bei 0: leds[0] ist 3, leds[3] ist 9. "
        "leds[4] gibt es nicht – C++ prüft das aber nicht, das Programm "
        "liest dann Unsinn. Anzahl der Elemente: "
        "sizeof(leds) / sizeof(leds[0]).",
        nullptr
    },
    {
        "#define und const", nullptr,
        "#define LED_PIN 13\n"
        "const int TASTER = 2;\n"
        "const long PAUSE = 500;",
        "Feste Werte bekommen einen Namen, statt überall Zahlen zu "
        "verteilen. Ändern musst du sie dann nur an einer Stelle. "
        "#define ersetzt den Text vor dem Kompilieren (ohne = und ohne ;). "
        "const ist eine Variable mit Typ, die man nicht ändern kann – "
        "meist die bessere Wahl.",
        nullptr
    },
    {
        "attachInterrupt()", nullptr,
        "volatile int zaehler = 0;\n"
        "void isr() {\n"
        "  zaehler++;\n"
        "}\n"
        "void setup() {\n"
        "  pinMode(2, INPUT_PULLUP);\n"
        "  attachInterrupt(\n"
        "    digitalPinToInterrupt(2),\n"
        "    isr, FALLING);\n"
        "}",
        "Beim Uno haben nur Pin 2 und 3 externe Interrupts. FALLING löst "
        "beim Wechsel von HIGH nach LOW aus (Taster gedrückt), außerdem "
        "gibt es RISING, CHANGE und LOW. Variablen, die die ISR ändert, "
        "brauchen volatile. Die ISR muss kurz sein: kein delay(), kein "
        "Serial. Ein prellender Taster zählt mehrfach!",
        nullptr
    },
    {
        "EEPROM", nullptr,
        "#include <EEPROM.h>\n"
        "\n"
        "EEPROM.update(0, 42); // Byte\n"
        "byte w = EEPROM.read(0);\n"
        "\n"
        "float f = 3.14;\n"
        "EEPROM.put(1, f);   // 4 Byte\n"
        "EEPROM.get(1, f);",
        "Der Uno hat 1024 Byte EEPROM (Adresse 0 bis 1023). Die Daten "
        "bleiben ohne Strom erhalten, z. B. ein Highscore. Jede Zelle hält "
        "ca. 100 000 Schreibvorgänge aus – also nicht in jedem loop() "
        "schreiben! update() schreibt nur, wenn sich der Wert ändert. "
        "put() und get() speichern auch int, float oder ganze structs.",
        nullptr
    },
    {
        "Strom sparen", nullptr,
        "#include <avr/sleep.h>\n"
        "\n"
        "void schlafen() {\n"
        "  set_sleep_mode(\n"
        "    SLEEP_MODE_PWR_DOWN);\n"
        "  sleep_enable();\n"
        "  sleep_cpu();     // schläft\n"
        "  sleep_disable(); // wach\n"
        "}",
        "Im Modus Power-down braucht der ATmega328P nur noch wenige µA. "
        "Aufwecken z. B. durch einen LOW-Pegel an Pin 2 (attachInterrupt "
        "mit LOW, Flanken wecken hier nicht) oder den Watchdog. "
        "Auf dem Uno-Board bringt das wenig: USB-Chip, Spannungsregler und "
        "Power-LED brauchen weiter ca. 30–50 mA. Für Batteriebetrieb nimmt "
        "man z. B. einen Pro Mini ohne LED und Regler. Unbenutzte Pins "
        "nicht offen lassen.",
        nullptr
    },
    {
        "Fehler beim Upload", nullptr,
        "avrdude: stk500_recv():\n"
        "programmer is not responding",
        "Der Arduino antwortet nicht. Prüfe:\n"
        "• Richtiges Board und richtigen Port gewählt?\n"
        "• USB-Kabel mit Datenleitungen?\n"
        "• Belegt ein anderes Programm den Port?\n"
        "• Etwas an D0/D1 (RX/TX) angeschlossen? Abstecken!\n"
        "• Nano-Nachbau: Prozessor „ATmega328P (Old Bootloader)“ wählen.\n"
        "Linux: Zugriff verweigert? Benutzer in die Gruppe dialout.",
        nullptr
    },
    {
        "Compiler-Fehler", nullptr,
        "'x' was not declared\n"
        "    in this scope\n"
        "expected ';' before '}'\n"
        "No such file or directory",
        "Die Meldung nennt die Zeile – schau auch eine Zeile davor!\n"
        "not declared: Name falsch geschrieben (Groß/klein!) oder "
        "Variable fehlt.\n"
        "expected ';': Semikolon vergessen.\n"
        "No such file: Bibliothek nicht installiert.\n"
        "Low memory: zu wenig RAM. Feste Texte mit F(\"...\") in den Flash "
        "legen, z. B. Serial.println(F(\"Hallo\"));",
        nullptr
    },
// INHALT-ARDUINO-ENDE
};

static const Thema ESP32[] =
{
// INHALT-ESP32-ANFANG
    {
        "Was ist der ESP32?", nullptr, nullptr,
        "Ein Mikrocontroller mit WLAN und Bluetooth.",
        nullptr
    },
// INHALT-ESP32-ENDE
};

static const Thema RASPI[] =
{
// INHALT-RASPI-ANFANG
    {
        "Was ist ein Raspi?", nullptr, nullptr,
        "Ein kleiner Computer mit Linux.",
        nullptr
    },
// INHALT-RASPI-ENDE
};


// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

static const char *const AUFDECKEN = "Tippen für die Lösung";

static Lernstapel stapel[] =
{
    { "GRUNDLAGEN",   ANZAHL_VON(GRUNDLAGEN), nullptr, nullptr, 0, AUFDECKEN, 0, GRUNDLAGEN },
    { "ARDUINO",      ANZAHL_VON(ARDUINO),    nullptr, nullptr, 0, AUFDECKEN, 0, ARDUINO },
    { "ESP32",        ANZAHL_VON(ESP32),      nullptr, nullptr, 0, AUFDECKEN, 0, ESP32 },
    { "RASPBERRY PI", ANZAHL_VON(RASPI),      nullptr, nullptr, 0, AUFDECKEN, 0, RASPI },
};

// Kurzer Name des Bereichs rechts in der Suchliste
static const char *const KURZ[] = { "Grundlagen", "Arduino", "ESP32", "Raspberry Pi" };

constexpr int BEREICHE = ANZAHL_VON(stapel);

static void back_to_mikro(lv_event_t *event) { show_mikrocontroller(); }

// Alle Buttons teilen sich diese Funktion, die Nummer sagt welcher
static void bereich_clicked(lv_event_t *event)
{
    show_lernkarten(stapel[menu_nummer(event)], back_to_mikro);
}


// ------------------------------------------------------------
// Suchliste über alle Bereiche
// ------------------------------------------------------------
//
// Eine ListenQuelle bekommt nur die Nummer des Eintrags, nicht den
// Bereich. Das "template" erzeugt deshalb für jeden Bereich N eigene
// Funktionen (der Compiler schreibt sie viermal hin).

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
    QUELLE(0), QUELLE(1), QUELLE(2), QUELLE(3),
};
static_assert(ANZAHL_VON(QUELLEN) == BEREICHE, "Für jeden Bereich eine Quelle");

static Liste mikro_liste = { "µC", QUELLEN, ANZAHL_VON(QUELLEN),
                                  back_to_mikro, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(mikro_liste); }


void show_mikrocontroller()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("µCONTROLLER");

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

void mikro_fortschritt_zuruecksetzen()
{
    for (int i = 0; i < BEREICHE; i++)
    {
        stapel[i].current = 0;
    }
}

int anzahl_mikrocontroller()
{
    int summe = 0;
    for (int i = 0; i < BEREICHE; i++)
    {
        summe += stapel[i].anzahl;
    }
    return summe;
}
