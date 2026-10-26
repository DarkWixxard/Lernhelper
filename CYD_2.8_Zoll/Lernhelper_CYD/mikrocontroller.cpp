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
// --- Hilfen (ESP32 und Raspberry Pi) ---------------------------

// Text mittig auf (x, y) setzen
static void m2_mitte(lv_obj_t *f, const char *text, int x, int y, uint32_t farbe = 0xFFFFFF)
{
    lv_obj_t *label = beschriftung(f, text, x, y, farbe);
    lv_obj_set_style_translate_x(label, lv_pct(-50), 0);
    lv_obj_set_style_translate_y(label, lv_pct(-50), 0);
}

// Kasten mit Text in der Mitte, (x, y) ist die linke obere Ecke
static void m2_kasten(lv_obj_t *f, int x, int y, int w, int h, const char *text)
{
    rechteck(f, x, y, w, h);
    if (text != nullptr) m2_mitte(f, text, x + w / 2, y + h / 2);
}

// Chip/Rechner links, Pin -> Vorwiderstand -> LED -> Masse
static void m2_led(lv_obj_t *f, const char *chip, const char *pin, const char *r)
{
    m2_kasten(f, 4, 30, 60, 50, chip);
    linie(f, { P(64, 40), P(140, 40) });
    beschriftung(f, pin, 68, 18);
    bt_widerstand(f, 160, 40, false, r);
    linie(f, { P(180, 40), P(220, 40), P(220, 50) });
    bt_led(f, 220, 70, NACH_UNTEN, nullptr);
    bt_masse(f, 220, 90);
}

// Spalte mit drei Zeilen Text im Rahmen (Pin-Übersicht)
static void m2_spalte(lv_obj_t *f, int x, const char *a, const char *b, const char *c)
{
    rechteck(f, x, 4, 88, 102);
    m2_mitte(f, a, x + 44, 24);
    m2_mitte(f, b, x + 44, 55, 0xFFD166);
    m2_mitte(f, c, x + 44, 86);
}


// --- ESP32 -------------------------------------------------------

// ESP32-DevKit von oben: USB, Tasten, Modul, zwei Stiftleisten
static void esp_devkit(lv_obj_t *f)
{
    rechteck(f, 40, 20, 200, 70);
    rechteck(f, 22, 44, 18, 22);
    beschriftung(f, "USB", 10, 92);
    for (int x = 50; x <= 230; x += 12)
    {
        punkt(f, x, 27);
        punkt(f, x, 83);
    }
    beschriftung(f, "Pins", 244, 18);
    m2_kasten(f, 150, 36, 76, 38, "ESP32");
    rechteck(f, 56, 37, 12, 12);
    beschriftung(f, "EN", 72, 35);
    rechteck(f, 56, 57, 12, 12);
    beschriftung(f, "BOOT", 72, 55);
}

// Pins, bei denen man aufpassen muss (klassischer ESP32)
static void esp_pins(lv_obj_t *f)
{
    m2_spalte(f, 0, "Boot-Pins", "0 2 12 15", "Vorsicht");
    m2_spalte(f, 96, "Eingang", "34 bis 39", "nur lesen");
    m2_spalte(f, 192, "Flash", "6 bis 11", "verboten");
}

// Aufteilung des Flash-Speichers (Standard bei 4 MB)
static void esp_flash(lv_obj_t *f)
{
    m2_mitte(f, "4 MB Flash (Standard)", 140, 20);
    m2_kasten(f, 0, 40, 38, 34, "nvs");
    m2_kasten(f, 38, 40, 90, 34, "app0");
    m2_kasten(f, 128, 40, 90, 34, "app1");
    m2_kasten(f, 218, 40, 60, 34, "spiffs");
    m2_mitte(f, "app1 = Platz für OTA", 140, 92, 0xFFD166);
}

// LED mit Vorwiderstand am ESP32
static void esp_led(lv_obj_t *f)
{
    m2_led(f, "ESP32", "GPIO 2", "220 Ω");
}

// Poti als Spannungsteiler am ADC-Eingang
static void esp_poti(lv_obj_t *f)
{
    m2_kasten(f, 4, 30, 70, 50, "ESP32");
    linie(f, { P(74, 55), P(230, 55) });
    beschriftung(f, "GPIO 34", 90, 35);
    bt_poti(f, 250, 55, true, nullptr);
    beschriftung(f, "10 kΩ", 184, 62);
    linie(f, { P(250, 35), P(250, 22) });
    beschriftung(f, "3,3 V", 232, 4);
    linie(f, { P(250, 75), P(250, 86) });
    bt_masse(f, 250, 86);
}

// PWM-Signal mit 25 % Tastgrad
static void esp_pwm(lv_obj_t *f)
{
    linie(f, { P(50, 80), P(50, 30), P(68, 30), P(68, 80),
               P(122, 80), P(122, 30), P(140, 30), P(140, 80),
               P(194, 80), P(194, 30), P(212, 30), P(212, 80),
               P(270, 80) });
    beschriftung(f, "3,3 V", 0, 22);
    beschriftung(f, "0 V", 16, 72);
    beschriftung(f, "Duty 25 %", 150, 6, 0xFFD166);
    pfeil(f, P(86, 96), P(50, 96));
    pfeil(f, P(86, 96), P(122, 96));
    beschriftung(f, "Periode", 130, 88);
}

// Webserver im WLAN: ESP32 - Router - Browser
static void esp_wlan(lv_obj_t *f)
{
    m2_mitte(f, "192.168.1.50", 48, 15, 0xFFD166);
    m2_kasten(f, 0, 35, 64, 40, "ESP32");
    gestrichelt(f, P(64, 55), P(124, 55));
    m2_mitte(f, "WLAN", 94, 42);
    m2_kasten(f, 124, 35, 68, 40, "Router");
    linie(f, { P(192, 55), P(206, 55) });
    m2_kasten(f, 206, 35, 74, 40, "Browser");
    m2_mitte(f, "Server", 32, 90);
    m2_mitte(f, "Client", 243, 90);
}

// MQTT: Sender -> Broker -> Empfänger
static void esp_mqtt(lv_obj_t *f)
{
    m2_mitte(f, "haus/temp", 141, 20, 0xFFD166);
    m2_kasten(f, 0, 40, 64, 32, "ESP32");
    pfeil(f, P(64, 56), P(108, 56));
    m2_kasten(f, 108, 40, 66, 32, "Broker");
    pfeil(f, P(174, 56), P(216, 56));
    m2_kasten(f, 216, 40, 64, 32, "Handy");
    m2_mitte(f, "publish", 86, 90);
    m2_mitte(f, "subscribe", 195, 90);
}

// Stromverbrauch über der Zeit: kurz aktiv, lange Deep Sleep
static void esp_sleep(lv_obj_t *f)
{
    pfeil(f, P(30, 100), P(30, 5));
    pfeil(f, P(30, 100), P(275, 100));
    beschriftung(f, "I", 16, 4);
    beschriftung(f, "t", 262, 80);
    linie(f, { P(30, 92), P(60, 92), P(60, 30), P(80, 30), P(80, 92),
               P(180, 92), P(180, 30), P(200, 30), P(200, 92), P(250, 92) });
    beschriftung(f, "aktiv", 88, 22, 0xFFD166);
    beschriftung(f, "Deep Sleep", 92, 70);
}


// --- Raspberry Pi ------------------------------------------------

// Raspberry Pi und Pico im Vergleich
static void pi_vergleich(lv_obj_t *f)
{
    rechteck(f, 0, 4, 134, 102);
    m2_mitte(f, "Raspberry Pi", 67, 22, 0xFFD166);
    m2_mitte(f, "Computer", 67, 46);
    m2_mitte(f, "mit Linux", 67, 68);
    m2_mitte(f, "HDMI, USB, SD", 67, 90);

    rechteck(f, 146, 4, 134, 102);
    m2_mitte(f, "Pico", 213, 22, 0xFFD166);
    m2_mitte(f, "Mikrocontroller", 213, 46);
    m2_mitte(f, "kein Linux", 213, 68);
    m2_mitte(f, "MicroPython", 213, 90);
}

// Vom Laptop per SSH auf den Pi
static void pi_ssh(lv_obj_t *f)
{
    m2_kasten(f, 0, 30, 80, 44, "Laptop");
    pfeil(f, P(80, 52), P(194, 52));
    beschriftung(f, "ssh", 124, 30);
    m2_kasten(f, 194, 30, 84, 44, "Pi");
    m2_mitte(f, "ssh pi@raspberrypi.local", 140, 94, 0xFFD166);
}

// 40-polige GPIO-Leiste, Pin 1 eckig
static void pi_leiste(lv_obj_t *f)
{
    for (int i = 0; i < 20; i++)
    {
        int x = 24 + 12 * i;
        kreis(f, x, 40, 4);                          // gerade Pins
        if (i == 0) rechteck(f, x - 4, 52, 8, 8);    // Pin 1
        else        kreis(f, x, 56, 4);              // ungerade Pins
    }
    beschriftung(f, "2 = 5 V", 0, 4);
    linie(f, { P(24, 22), P(24, 34) });
    beschriftung(f, "40", 244, 18);
    linie(f, { P(24, 62), P(24, 76) });
    beschriftung(f, "1 = 3,3 V", 0, 80);
    beschriftung(f, "39", 244, 64);
    beschriftung(f, "GPIO: 3,3 V", 110, 86, 0xFFD166);
}

// LED mit Vorwiderstand am Pi
static void pi_led(lv_obj_t *f)
{
    m2_led(f, "Pi", "GPIO 17", "330 Ω");
}

// Taster zwischen GPIO und Masse, Pull-up im Pi
static void pi_taster(lv_obj_t *f)
{
    m2_kasten(f, 4, 30, 60, 50, "Pi");
    linie(f, { P(64, 40), P(120, 40) });
    beschriftung(f, "GPIO 27", 68, 18);
    bt_taster(f, 140, 40, false, nullptr);
    linie(f, { P(160, 40), P(200, 40), P(200, 60) });
    bt_masse(f, 200, 60);
    beschriftung(f, "Pull-up im Pi", 68, 86);
}

// Spannungsteiler: 5-V-Signal auf 3,3 V herunter
static void pi_teiler(lv_obj_t *f)
{
    beschriftung(f, "5 V", 0, 32);
    linie(f, { P(28, 40), P(50, 40) });
    bt_widerstand(f, 70, 40, false, "1 kΩ");
    linie(f, { P(90, 40), P(200, 40) });
    punkt(f, 130, 40);
    linie(f, { P(130, 40), P(130, 50) });
    bt_widerstand(f, 130, 70, true, "2 kΩ");
    bt_masse(f, 130, 90);
    beschriftung(f, "3,3 V", 150, 18, 0xFFD166);
    m2_kasten(f, 200, 20, 70, 40, "GPIO");
}

// Externer ADC am SPI-Bus, Poti an Kanal 0
static void pi_adc(lv_obj_t *f)
{
    m2_kasten(f, 0, 30, 60, 50, "Pi");
    linie(f, { P(60, 55), P(102, 55) });
    beschriftung(f, "SPI", 68, 35);
    m2_kasten(f, 102, 35, 92, 40, "MCP3008");
    linie(f, { P(194, 55), P(230, 55) });
    beschriftung(f, "CH0", 197, 33);
    bt_poti(f, 250, 55, true, nullptr);
    linie(f, { P(250, 35), P(250, 22) });
    beschriftung(f, "3,3 V", 232, 4);
    linie(f, { P(250, 75), P(250, 86) });
    bt_masse(f, 250, 86);
}

// I2C-Bus: zwei Leitungen, zwei Geräte mit eigener Adresse
static void pi_i2c(lv_obj_t *f)
{
    m2_kasten(f, 0, 8, 50, 44, "Pi");
    linie(f, { P(50, 20), P(275, 20) });
    linie(f, { P(50, 40), P(275, 40) });
    beschriftung(f, "SDA", 240, 2);
    beschriftung(f, "SCL", 240, 22);

    linie(f, { P(95, 20), P(95, 70) });
    linie(f, { P(125, 40), P(125, 70) });
    punkt(f, 95, 20);
    punkt(f, 125, 40);
    m2_kasten(f, 66, 70, 88, 28, "BME 0x76");

    linie(f, { P(195, 20), P(195, 70) });
    linie(f, { P(225, 40), P(225, 70) });
    punkt(f, 195, 20);
    punkt(f, 225, 40);
    m2_kasten(f, 164, 70, 98, 28, "OLED 0x3C");
}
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

// Achtung: Nicht "ARDUINO" oder "ESP32" nennen. Das sind in der
// Arduino IDE vordefinierte Makros (z. B. ARDUINO = 10819).
static const Thema ARDUINO_KARTEN[] =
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

static const Thema ESP32_KARTEN[] =
{
// INHALT-ESP32-ANFANG
    {
        "Was ist der ESP32?", nullptr, nullptr,
        "Der ESP32 von der Firma Espressif ist ein Mikrocontroller mit "
        "eingebautem WLAN und Bluetooth.\n"
        "• 2 Kerne mit bis zu 240 MHz\n"
        "• 520 KB RAM, Programm im Flash (meist 4 MB)\n"
        "• viele Pins: ADC, PWM, I2C, SPI, UART, Touch\n"
        "• läuft mit 3,3 V, nicht mit 5 V!\n"
        "Er ist billig und schnell und eignet sich gut für "
        "Projekte im Internet der Dinge (IoT).",
        nullptr
    },
    {
        "ESP32-Varianten", nullptr, nullptr,
        "• ESP32: das Original, 2 Kerne (Xtensa LX6), 240 MHz, "
        "WLAN, Bluetooth Classic und BLE.\n"
        "• ESP32-S3: 2 Kerne (LX7), 240 MHz, BLE 5, USB direkt am "
        "Chip, viel PSRAM möglich. Gut für Displays.\n"
        "• ESP32-C3: 1 Kern (RISC-V), 160 MHz, BLE 5, sehr günstig.\n"
        "• ESP32-C6: RISC-V, 160 MHz, WLAN 6, BLE 5, Zigbee und "
        "Thread.\n"
        "S3, C3 und C6 haben kein Bluetooth Classic, nur BLE.",
        nullptr
    },
    {
        "ESP8266", nullptr, nullptr,
        "Der ESP8266 ist der Vorgänger des ESP32.\n"
        "• 1 Kern, 80 oder 160 MHz\n"
        "• nur WLAN, kein Bluetooth\n"
        "• nur ein ADC-Eingang, weniger Pins\n"
        "Bekannte Boards: NodeMCU, Wemos D1 mini. Er ist noch "
        "verbreitet, für neue Projekte nimmt man aber meist "
        "einen ESP32 (z. B. ESP32-C3), der kostet kaum mehr.",
        nullptr
    },
    {
        "Das DevKit", esp_devkit, nullptr,
        "Ein DevKit (Entwicklungsboard) macht den ESP32 bequem "
        "nutzbar:\n"
        "• USB-Buchse mit USB-Seriell-Chip (z. B. CP2102 oder CH340) "
        "zum Hochladen\n"
        "• Spannungsregler: macht aus 5 V vom USB 3,3 V\n"
        "• Taste EN (Reset) und Taste BOOT\n"
        "• Stiftleisten für das Steckbrett\n"
        "In der Arduino IDE wählst du dafür „ESP32 Dev Module“.",
        nullptr
    },
    {
        "CYD und Waveshare", nullptr, nullptr,
        "Der Lernhelper läuft auf zwei ESP32-Boards:\n"
        "• CYD 2,8\" („Cheap Yellow Display“): klassischer ESP32, "
        "4 MB Flash, kein PSRAM, 320 × 240 Pixel, Touch resistiv "
        "(Druck), SD-Kartenplatz.\n"
        "• Waveshare 4,3\": ESP32-S3, 8 MB PSRAM, 800 × 480 Pixel, "
        "Touch kapazitiv (wie beim Handy).\n"
        "Die Seiten-Dateien sind bei beiden gleich. Nur Display und "
        "Touch werden anders angesteuert.",
        nullptr
    },
    {
        "Nur 3,3 V!", nullptr, nullptr,
        "Die Pins des ESP32 arbeiten mit 3,3 V. HIGH ist 3,3 V, "
        "nicht 5 V wie beim Arduino Uno.\n"
        "• Nie 5 V an einen Pin legen! Der Chip ist dafür nicht "
        "gebaut und kann kaputt gehen.\n"
        "• 5-V-Sensoren über Spannungsteiler oder Pegelwandler "
        "anschließen.\n"
        "• Ein Pin liefert nur wenige mA (gut: unter 20 mA). "
        "Für Motoren und Relais einen Transistor nehmen.",
        nullptr
    },
    {
        "Pins: Vorsicht", esp_pins, nullptr,
        "Beim klassischen ESP32 sind nicht alle Pins frei:\n"
        "• Boot-Pins (Strapping) 0, 2, 5, 12, 15: Ihr Pegel beim "
        "Start entscheidet, wie der Chip bootet. GPIO 0 LOW = "
        "Hochlade-Modus. GPIO 12 HIGH = Start klappt oft nicht.\n"
        "• 34 bis 39: nur Eingang, ohne interne Pull-ups.\n"
        "• 6 bis 11: am Flash-Speicher, nicht benutzen.\n"
        "Gut frei: z. B. 4, 13, 16 bis 33.",
        nullptr
    },
    {
        "Welcher Pin?", nullptr, nullptr,
        "Du schließt einen Taster an GPIO 35 und GND an und "
        "schreibst pinMode(35, INPUT_PULLUP). Der Wert springt "
        "wild hin und her. Warum?",
        "GPIO 34 bis 39 haben keine internen Pull-up-Widerstände. "
        "Der Eingang hängt in der Luft.\n"
        "Lösung: einen externen Widerstand (z. B. 10 kΩ) von "
        "GPIO 35 nach 3,3 V setzen oder einen anderen Pin "
        "nehmen, z. B. GPIO 27."
    },
    {
        "ADC2 und WLAN", nullptr, nullptr,
        "Der ESP32 hat zwei Analog-Digital-Wandler:\n"
        "• ADC1: GPIO 32 bis 39\n"
        "• ADC2: GPIO 0, 2, 4, 12 bis 15, 25 bis 27\n"
        "Das WLAN benutzt ADC2 selbst. Solange WLAN an ist, "
        "liefert analogRead() an ADC2-Pins keine brauchbaren "
        "Werte.\n"
        "Merke: Analoge Sensoren immer an ADC1 anschließen.",
        nullptr
    },
    {
        "Core installieren", nullptr, nullptr,
        "Damit die Arduino IDE den ESP32 kennt, brauchst du den "
        "„Arduino-Core“ von Espressif:\n"
        "1. Werkzeuge → Board → Boardverwalter\n"
        "2. nach „esp32“ suchen\n"
        "3. „esp32 von Espressif Systems“ installieren (nicht "
        "„Arduino ESP32 Boards“, das ist für den Arduino Nano "
        "ESP32).\n"
        "Fehlt der Eintrag, unter Datei → Einstellungen bei "
        "„Zusätzliche Boardverwalter-URLs“ eintragen:\n"
        "https://espressif.github.io/arduino-esp32/"
        "package_esp32_index.json",
        nullptr
    },
    {
        "Core 2.x und 3.x", nullptr, nullptr,
        "Seit Version 3.0 (2024) hat der ESP32-Core einige "
        "Befehle geändert. Viele alte Beispiele im Internet "
        "laufen deshalb nicht mehr.\n"
        "Wichtigstes Beispiel PWM:\n"
        "• alt: ledcSetup() und ledcAttachPin()\n"
        "• neu: ledcAttach(pin, freq, bits) und ledcWrite(pin, wert)\n"
        "Die Version siehst du im Boardverwalter. Der Lernhelper "
        "für Waveshare braucht 3.1.0 oder neuer.",
        nullptr
    },
    {
        "Board und Port", nullptr, nullptr,
        "Vor dem Hochladen unter Werkzeuge einstellen:\n"
        "• Board: z. B. „ESP32 Dev Module“ (CYD) oder "
        "„ESP32S3 Dev Module“\n"
        "• Port: Windows COM3, COM4 ...; Linux /dev/ttyUSB0 oder "
        "/dev/ttyACM0\n"
        "• Upload Speed: 921600, bei Problemen 115200\n"
        "Kein Port zu sehen? Anderes USB-Kabel probieren (manche "
        "können nur laden) oder den Treiber für CP2102/CH340 "
        "installieren.",
        nullptr
    },
    {
        "BOOT und RESET", nullptr, nullptr,
        "• EN bzw. RESET: startet den ESP32 neu.\n"
        "• BOOT: hängt an GPIO 0. Ist er beim Start gedrückt, geht "
        "der ESP32 in den Hochlade-Modus (Download-Modus).\n"
        "Meist schaltet die IDE den Modus selbst. Klappt das nicht:\n"
        "1. BOOT gedrückt halten\n"
        "2. RESET kurz drücken\n"
        "3. BOOT loslassen, hochladen\n"
        "4. danach einmal RESET drücken",
        nullptr
    },
    {
        "Partition Scheme", esp_flash, nullptr,
        "Das Partition Scheme (Werkzeuge) teilt den Flash auf: "
        "nvs für gespeicherte Daten, app für das Programm, "
        "spiffs für Dateien.\n"
        "Standard bei 4 MB: zwei App-Bereiche mit je 1,25 MB. Den "
        "zweiten braucht man für Updates über WLAN (OTA).\n"
        "Großes Programm? „Huge APP (3MB No OTA/1MB SPIFFS)“ "
        "wählen. So macht es auch der Lernhelper.\n"
        "Flash Size muss zum Board passen (CYD 4 MB, Waveshare "
        "8 oder 16 MB).",
        nullptr
    },
    {
        "Blink", esp_led,
        "const int LED = 2;\n"
        "\n"
        "void setup() {\n"
        "  pinMode(LED, OUTPUT);\n"
        "}\n"
        "\n"
        "void loop() {\n"
        "  digitalWrite(LED, HIGH);\n"
        "  delay(500);\n"
        "  digitalWrite(LED, LOW);\n"
        "  delay(500);\n"
        "}",
        "Wie beim Arduino. Viele DevKits haben an GPIO 2 eine "
        "eingebaute LED. Eine externe LED braucht einen "
        "Vorwiderstand: Bei 3,3 V und 220 Ω fließen etwa 6 mA.",
        nullptr
    },
    {
        "Serieller Monitor", nullptr,
        "void setup() {\n"
        "  Serial.begin(115200);\n"
        "  Serial.println(\"Start\");\n"
        "}\n"
        "\n"
        "void loop() {\n"
        "  Serial.printf(\"%lu ms\\n\",\n"
        "                millis());\n"
        "  delay(1000);\n"
        "}",
        "Beim ESP32 nimmt man meist 115200 Baud. Im seriellen "
        "Monitor muss dieselbe Zahl eingestellt sein, sonst "
        "siehst du nur Zeichensalat.\n"
        "Serial.printf() gibt es beim ESP32 eingebaut, damit "
        "kannst du Zahlen bequem formatieren.\n"
        "Beim Start schreibt der ESP32 selbst ein paar Zeilen "
        "(Boot-Meldungen) mit 115200 Baud.",
        nullptr
    },
    {
        "analogRead", esp_poti,
        "const int POT = 34;\n"
        "\n"
        "void loop() {\n"
        "  int roh = analogRead(POT);\n"
        "  int mv =\n"
        "    analogReadMilliVolts(POT);\n"
        "  Serial.printf(\"%d  %d mV\\n\",\n"
        "                roh, mv);\n"
        "  delay(500);\n"
        "}",
        "Der ADC des ESP32 hat 12 Bit. Wie viele Stufen sind das, "
        "und welchen Rohwert liefert analogRead() ungefähr, wenn "
        "der Poti in der Mitte steht?",
        "2^12 = 4096 Stufen, also Werte von 0 bis 4095.\n"
        "In der Mitte liegen etwa 1,65 V an. Ideal wäre die Hälfte, "
        "also etwa 2048. In echt weicht es etwas ab, weil der "
        "ADC des ESP32 nicht ganz linear ist. "
        "analogReadMilliVolts() rechnet mit den Daten aus dem Chip "
        "genauer in mV um."
    },
    {
        "Dämpfung", nullptr,
        "// Bereich ca. 0 bis 1 V:\n"
        "analogSetAttenuation(ADC_0db);\n"
        "\n"
        "// Standard, ca. 0 bis 3,1 V:\n"
        "analogSetAttenuation(ADC_11db);",
        "Der ADC selbst misst nur etwa 1 V. Eine eingebaute "
        "Dämpfung (Attenuation) macht größere Spannungen "
        "messbar.\n"
        "Standard ist 11 dB: Messbereich etwa 0,15 bis 3,1 V. "
        "Ganz nah an 0 V und über 3,1 V misst er nicht richtig.\n"
        "Für kleine Spannungen ist 0 dB genauer.",
        nullptr
    },
    {
        "PWM mit ledc", nullptr,
        "const int LED = 2;\n"
        "\n"
        "void setup() {\n"
        "  // Pin, 5000 Hz, 8 Bit\n"
        "  ledcAttach(LED, 5000, 8);\n"
        "}\n"
        "\n"
        "void loop() {\n"
        "  for (int d=0; d<256; d++) {\n"
        "    ledcWrite(LED, d);\n"
        "    delay(5);\n"
        "  }\n"
        "}",
        "PWM macht der ESP32 mit dem LEDC-Baustein. Im Core 3.x:\n"
        "• ledcAttach(pin, frequenz, bits) richtet den Pin ein\n"
        "• ledcWrite(pin, wert) setzt den Tastgrad\n"
        "Bei 8 Bit geht der Wert von 0 bis 255. Die LED wird hier "
        "langsam heller. analogWrite() geht auch, nutzt intern "
        "ebenfalls LEDC.",
        nullptr
    },
    {
        "PWM: Tastgrad", esp_pwm, nullptr,
        "Bei PWM ist der Pin abwechselnd an und aus. Der Tastgrad "
        "(Duty Cycle) sagt, wie lange er pro Periode an ist.\n"
        "Aufgabe: Du nutzt ledcAttach(LED, 5000, 8) und "
        "ledcWrite(LED, 64). Wie groß ist der Tastgrad?",
        "8 Bit = 256 Stufen.\n"
        "64 / 256 = 0,25 = 25 %\n"
        "Die LED ist in jeder Periode ein Viertel der Zeit an. "
        "Die Periode dauert 1 / 5000 Hz = 0,2 ms, die LED ist "
        "also 0,05 ms an und 0,15 ms aus."
    },
    {
        "Touch-Pins", nullptr,
        "void loop() {\n"
        "  // T0 = GPIO 4\n"
        "  int t = touchRead(T0);\n"
        "  Serial.println(t);\n"
        "  if (t < 30) {\n"
        "    Serial.println(\"Touch!\");\n"
        "  }\n"
        "  delay(200);\n"
        "}",
        "Der ESP32 hat kapazitive Touch-Eingänge (T0 bis T9). "
        "Ein Stück Draht oder Alufolie reicht als Taste.\n"
        "Beim klassischen ESP32 wird der Wert KLEINER, wenn du "
        "berührst. Beim ESP32-S3 wird er größer.\n"
        "Die Schwelle (hier 30) erst ausprobieren: Werte ohne und "
        "mit Finger im seriellen Monitor ansehen.",
        nullptr
    },
    {
        "WLAN verbinden", nullptr,
        "#include <WiFi.h>\n"
        "const char *SSID = \"MeinWLAN\";\n"
        "const char *PASS = \"geheim\";\n"
        "\n"
        "void setup() {\n"
        "  Serial.begin(115200);\n"
        "  WiFi.begin(SSID, PASS);\n"
        "  while (WiFi.status()\n"
        "         != WL_CONNECTED) {\n"
        "    delay(500);\n"
        "  }\n"
        "  IPAddress ip = WiFi.localIP();\n"
        "  Serial.println(ip);\n"
        "}",
        "WiFi.begin() startet die Verbindung. Die Schleife wartet, "
        "bis der ESP32 verbunden ist. Danach zeigt er seine "
        "IP-Adresse, die er vom Router bekommen hat.\n"
        "Wichtig: Der ESP32 kann nur 2,4-GHz-WLAN, kein 5 GHz.",
        nullptr
    },
    {
        "WLAN-Status", nullptr, nullptr,
        "WiFi.status() sagt, wie es um das WLAN steht:\n"
        "• WL_CONNECTED: verbunden\n"
        "• WL_NO_SSID_AVAIL: Netz nicht gefunden\n"
        "• WL_CONNECT_FAILED: z. B. Passwort falsch\n"
        "• WL_DISCONNECTED: nicht verbunden\n"
        "WiFi.RSSI() liefert die Signalstärke in dBm: -50 ist "
        "sehr gut, -80 schon schwach.\n"
        "Tipp: In loop() ab und zu prüfen und bei Bedarf neu "
        "verbinden.",
        nullptr
    },
    {
        "Webserver", esp_wlan,
        "#include <WebServer.h>\n"
        "WebServer server(80);\n"
        "\n"
        "void start() {\n"
        "  server.send(200, \"text/html\",\n"
        "    \"<h1>Hallo!</h1>\");\n"
        "}\n"
        "void setup() {\n"
        "  // ... WLAN verbinden\n"
        "  server.on(\"/\", start);\n"
        "  server.begin();\n"
        "}\n"
        "void loop() {\n"
        "  server.handleClient();\n"
        "}",
        "Der ESP32 wird selbst zum Webserver. Gibst du seine "
        "IP-Adresse im Browser ein, ruft er start() auf und "
        "schickt die Seite.\n"
        "200 heißt „OK“. Mit weiteren server.on() kannst du z. B. "
        "„/an“ und „/aus“ anlegen und so eine LED schalten.",
        nullptr
    },
    {
        "HTTP-Anfrage", nullptr,
        "#include <HTTPClient.h>\n"
        "\n"
        "HTTPClient http;\n"
        "http.begin(URL);\n"
        "int code = http.GET();\n"
        "if (code == 200) {\n"
        "  String s = http.getString();\n"
        "  Serial.println(s);\n"
        "}\n"
        "http.end();",
        "Hier ist der ESP32 der Client: Er holt eine Seite oder "
        "Daten (z. B. Wetter als JSON) von einem Server. URL ist "
        "z. B. „http://example.com/“.\n"
        "http.GET() liefert den Statuscode (200 = OK, 404 = nicht "
        "gefunden, negativ = Verbindungsfehler).\n"
        "Für https brauchst du WiFiClientSecure mit Zertifikat.",
        nullptr
    },
    {
        "NTP-Uhrzeit", nullptr,
        "const char *ZONE =\n"
        "  \"CET-1CEST,M3.5.0,M10.5.0/3\";\n"
        "\n"
        "// in setup(), nach dem WLAN:\n"
        "configTzTime(ZONE,\n"
        "             \"pool.ntp.org\");\n"
        "\n"
        "// in loop():\n"
        "struct tm t;\n"
        "if (getLocalTime(&t)) {\n"
        "  Serial.println(&t,\n"
        "    \"%H:%M:%S\");\n"
        "}",
        "Der ESP32 hat keine Uhr mit Batterie. Er holt die Zeit "
        "über NTP (Network Time Protocol) aus dem Internet.\n"
        "ZONE beschreibt die Zeitzone Mitteleuropa mit Sommerzeit. "
        "Danach liefert getLocalTime() die aktuelle Uhrzeit, "
        "%H:%M:%S gibt z. B. 14:05:30 aus.",
        nullptr
    },
    {
        "MQTT", esp_mqtt,
        "#include <PubSubClient.h>\n"
        "WiFiClient net;\n"
        "PubSubClient mqtt(net);\n"
        "\n"
        "// in setup():\n"
        "mqtt.setServer(\"192.168.1.10\",\n"
        "               1883);\n"
        "mqtt.connect(\"esp32-flur\");\n"
        "mqtt.publish(\"haus/temp\",\n"
        "             \"21.5\");\n"
        "// in loop(): mqtt.loop();",
        "MQTT ist ein einfaches Protokoll für IoT. Geräte schicken "
        "Nachrichten an einen Broker (Vermittler, z. B. Mosquitto) "
        "unter einem Thema (Topic) wie „haus/temp“ (publish).\n"
        "Wer das Thema abonniert (subscribe), bekommt die "
        "Nachricht. Die Bibliothek PubSubClient installierst du "
        "über den Bibliotheksverwalter.",
        nullptr
    },
    {
        "Bluetooth und BLE", nullptr, nullptr,
        "• Bluetooth Classic: z. B. BluetoothSerial, wie ein "
        "serieller Port per Funk. Nur beim klassischen ESP32.\n"
        "• BLE (Bluetooth Low Energy): spart Strom, gibt es bei "
        "allen ESP32. Daten liegen in „Characteristics“, die "
        "zu einem „Service“ gehören. Das Handy liest oder "
        "schreibt sie, z. B. mit der App nRF Connect.\n"
        "Tipp: Starte mit den Beispielen unter Datei → Beispiele "
        "→ BLE.",
        nullptr
    },
    {
        "Preferences", nullptr,
        "#include <Preferences.h>\n"
        "Preferences prefs;\n"
        "\n"
        "void setup() {\n"
        "  prefs.begin(\"lern\", false);\n"
        "  int n = prefs.getInt(\"n\", 0);\n"
        "  n++;\n"
        "  prefs.putInt(\"n\", n);\n"
        "  prefs.end();\n"
        "}",
        "Preferences speichert Werte im Flash (Bereich nvs). Sie "
        "bleiben auch ohne Strom erhalten. Das Beispiel zählt die "
        "Starts.\n"
        "\"lern\" ist der Namensraum, \"n\" der Schlüssel (je "
        "höchstens 15 Zeichen). Bei getInt() ist 0 der Wert, "
        "wenn noch nichts gespeichert ist.\n"
        "Der Lernhelper speichert so Einstellungen und Fortschritt "
        "(Namensraum \"lernhelper\", mit putBytes).",
        nullptr
    },
    {
        "Deep Sleep", esp_sleep,
        "RTC_DATA_ATTR int starts = 0;\n"
        "\n"
        "void setup() {\n"
        "  starts++;\n"
        "  // ... messen, senden\n"
        "  // in 60 s aufwachen:\n"
        "  esp_sleep_enable_timer_wakeup(\n"
        "    60ULL * 1000000);\n"
        "  esp_deep_sleep_start();\n"
        "}\n"
        "void loop() {}",
        "Im Deep Sleep braucht der Chip nur etwa 10 µA statt "
        "50 mA und mehr. Ideal für Batterie-Projekte.\n"
        "Die Zeit gibst du in µs an. Beim Aufwachen startet der "
        "ESP32 neu bei setup(). Der normale RAM ist dann leer, "
        "nur Variablen mit RTC_DATA_ATTR bleiben erhalten.\n"
        "Auf einem DevKit braucht die restliche Platine (Regler, "
        "USB-Chip) oft viel mehr Strom.",
        nullptr
    },
    {
        "Aufwecken", nullptr,
        "// Taster an GPIO 33 nach GND,\n"
        "// Pull-up extern\n"
        "esp_sleep_enable_ext0_wakeup(\n"
        "  GPIO_NUM_33, 0);\n"
        "esp_deep_sleep_start();\n"
        "\n"
        "// nach dem Neustart:\n"
        "auto g =\n"
        "  esp_sleep_get_wakeup_cause();",
        "Den ESP32 kann außer dem Timer auch ein Pin wecken. Mit "
        "ext0 reicht ein Pin, die 0 heißt: Aufwachen bei LOW.\n"
        "Das geht nur mit RTC-Pins (beim klassischen ESP32 z. B. "
        "0, 2, 4, 12 bis 15, 25 bis 27, 32 bis 39).\n"
        "esp_sleep_get_wakeup_cause() sagt nach dem Start, was ihn "
        "geweckt hat, z. B. ESP_SLEEP_WAKEUP_EXT0 oder "
        "ESP_SLEEP_WAKEUP_TIMER.",
        nullptr
    },
    {
        "FreeRTOS-Tasks", nullptr,
        "void blinken(void *p) {\n"
        "  pinMode(2, OUTPUT);\n"
        "  bool an = false;\n"
        "  for (;;) {\n"
        "    an = !an;\n"
        "    digitalWrite(2, an);\n"
        "    delay(500);\n"
        "  }\n"
        "}\n"
        "void setup() {\n"
        "  xTaskCreate(blinken, \"blink\",\n"
        "    4096, NULL, 1, NULL);\n"
        "}",
        "Auf dem ESP32 läuft FreeRTOS, ein kleines Betriebssystem. "
        "Damit laufen mehrere Aufgaben (Tasks) scheinbar "
        "gleichzeitig. Auch setup() und loop() sind ein Task.\n"
        "4096 ist die Stack-Größe in Byte, 1 die Priorität. Ein "
        "Task darf nie enden, daher die Endlosschleife. delay() "
        "gibt die Rechenzeit an andere Tasks ab.",
        nullptr
    },
    {
        "PSRAM", nullptr,
        "if (psramFound()) {\n"
        "  Serial.println(\n"
        "    ESP.getPsramSize());\n"
        "  uint8_t *puffer = (uint8_t *)\n"
        "    ps_malloc(750000);\n"
        "}",
        "PSRAM ist zusätzlicher RAM-Speicher neben dem Chip, oft "
        "2 bis 8 MB. Er ist langsamer als der interne RAM, aber "
        "viel größer.\n"
        "Beim ESP32-S3 musst du ihn unter Werkzeuge → PSRAM "
        "einschalten (z. B. „OPI PSRAM“).\n"
        "Der Waveshare-Lernhelper hält dort das ganze Bild "
        "(800 × 480 × 2 Byte = 750 KB). Der CYD hat kein PSRAM.",
        nullptr
    },
    {
        "OTA-Update", nullptr,
        "#include <ArduinoOTA.h>\n"
        "\n"
        "void setup() {\n"
        "  // ... WLAN verbinden\n"
        "  ArduinoOTA.setHostname(\"esp\");\n"
        "  ArduinoOTA.begin();\n"
        "}\n"
        "void loop() {\n"
        "  ArduinoOTA.handle();\n"
        "}",
        "OTA (Over The Air) heißt: neues Programm über WLAN statt "
        "über USB hochladen. Praktisch, wenn der ESP32 fest "
        "eingebaut ist.\n"
        "In der IDE erscheint er dann als Netzwerk-Port.\n"
        "Wichtig: Das Partition Scheme braucht zwei App-Bereiche. "
        "Mit „No OTA“ geht es nicht.",
        nullptr
    },
    {
        "MicroPython", nullptr,
        "from machine import Pin\n"
        "import time\n"
        "\n"
        "led = Pin(2, Pin.OUT)\n"
        "while True:\n"
        "    led.value(not led.value())\n"
        "    time.sleep(0.5)",
        "Statt C++ kannst du den ESP32 auch mit Python "
        "programmieren. Dazu kommt einmal die MicroPython-Firmware "
        "auf den Chip, am einfachsten mit dem Editor Thonny "
        "(Interpreter „MicroPython (ESP32)“ wählen, dort kann man "
        "sie auch installieren).\n"
        "Vorteil: Befehle sofort ausprobieren, ohne Kompilieren. "
        "Nachteil: langsamer als C++.",
        nullptr
    },
    {
        "ESP-IDF vs Arduino", nullptr, nullptr,
        "• ESP-IDF: das offizielle Werkzeug von Espressif. "
        "Programmiert wird in C, gebaut mit idf.py im Terminal. "
        "Du hast volle Kontrolle und bekommst neue Funktionen "
        "zuerst.\n"
        "• Arduino-Core: baut auf ESP-IDF auf und macht es einfach "
        "(setup, loop, digitalWrite, viele Bibliotheken).\n"
        "Für den Anfang ist Arduino ideal. PlatformIO in VS Code "
        "kann beides.",
        nullptr
    },
    {
        "Fehler: Brownout", nullptr, nullptr,
        "Meldung: „Brownout detector was triggered“, danach "
        "startet der ESP32 immer wieder neu.\n"
        "Bedeutung: Die Spannung ist kurz zu stark eingebrochen. "
        "Beim Einschalten von WLAN braucht der ESP32 kurz mehrere "
        "100 mA, ein Display noch mehr.\n"
        "Abhilfe: kurzes, gutes USB-Kabel, direkt am PC statt am "
        "Hub, stärkeres Netzteil, eventuell ein Elko (z. B. "
        "100 µF) an der Versorgung.",
        nullptr
    },
    {
        "Fehler: No serial", nullptr, nullptr,
        "Meldung beim Hochladen: „Failed to connect to ESP32: No "
        "serial data received“.\n"
        "Der ESP32 ist nicht im Hochlade-Modus. Das passierte "
        "auch beim Lernhelper, weil das Board in einer "
        "Neustart-Schleife hing.\n"
        "Abhilfe: seriellen Monitor schließen, BOOT halten, RESET "
        "kurz drücken, BOOT loslassen, neu hochladen. Unter "
        "Werkzeuge → Port prüfen, ob sich die COM-Nummer "
        "geändert hat.",
        nullptr
    },
    {
        "Fehler: Partition", nullptr, nullptr,
        "Beim Waveshare-Board startete der Lernhelper ständig neu. "
        "Im seriellen Monitor stand „partition ... exceeds flash "
        "chip size 0x800000“.\n"
        "Was ist passiert, und wie viel Flash hat das Board?",
        "0x800000 = 8 388 608 Byte = 8 MB. Das Board hat also 8 MB "
        "Flash, eingestellt war aber eine Aufteilung für 16 MB.\n"
        "Abhilfe: Flash Size 8 MB und ein passendes Partition "
        "Scheme (z. B. „Huge APP“) wählen, einmal „Erase All "
        "Flash Before Sketch Upload“ einschalten, neu hochladen."
    },
    {
        "Fehler: Absturz", nullptr, nullptr,
        "Meldung: „Guru Meditation Error: Core 1 panic'ed“ mit "
        "Backtrace, danach Neustart.\n"
        "Das Programm ist abgestürzt. Häufige Gründe:\n"
        "• Zugriff über einen Nullzeiger (nullptr)\n"
        "• Array-Grenze überschritten\n"
        "• Stack eines Tasks zu klein\n"
        "• Watchdog: eine Schleife ohne delay() blockiert zu lange\n"
        "Der Backtrace zeigt mit einem Decoder die Zeile im Code.",
        nullptr
    },
// INHALT-ESP32-ENDE
};

static const Thema RASPI[] =
{
// INHALT-RASPI-ANFANG
    {
        "Was ist ein Raspi?", nullptr, nullptr,
        "Der Raspberry Pi ist ein kleiner, vollständiger Computer "
        "auf einer Platine, etwa so groß wie eine Scheckkarte.\n"
        "Er hat einen Prozessor mit mehreren Kernen, viel RAM, "
        "USB, HDMI, Netzwerk und eine GPIO-Leiste für eigene "
        "Schaltungen.\n"
        "Auf ihm läuft Linux, meist Raspberry Pi OS. Er ist also "
        "KEIN Mikrocontroller wie Arduino oder ESP32.",
        nullptr
    },
    {
        "Pi oder Pico?", pi_vergleich, nullptr,
        "• Raspberry Pi (z. B. Pi 5): Computer mit Linux. Kann "
        "Desktop, Web, Datenbank, Kamera, KI. Braucht einige "
        "Sekunden zum Starten und muss sauber heruntergefahren "
        "werden.\n"
        "• Raspberry Pi Pico: Mikrocontroller mit dem Chip RP2040 "
        "(Pico 2: RP2350). Kein Betriebssystem, startet sofort, "
        "braucht wenig Strom, reagiert in µs. Hat einen ADC.\n"
        "Oft arbeiten beide zusammen.",
        nullptr
    },
    {
        "Pi-Modelle", nullptr, nullptr,
        "• Pi 5: 4 Kerne (Cortex-A76) mit 2,4 GHz, 1 bis 16 GB "
        "RAM, PCIe für SSD, Ein-Taste. Der schnellste.\n"
        "• Pi 4: 4 Kerne (Cortex-A72), 1 bis 8 GB RAM, sehr "
        "verbreitet.\n"
        "• Zero 2 W: winzig (65 × 30 mm), 4 Kerne mit 1 GHz, "
        "512 MB RAM, WLAN. Gut für kleine Projekte.\n"
        "• Pico / Pico 2: Mikrocontroller, kein Linux. Mit „W“ im "
        "Namen haben sie WLAN.",
        nullptr
    },
    {
        "Der Pico", nullptr, nullptr,
        "• Pico: RP2040, 2 Kerne (Cortex-M0+) mit 133 MHz, 264 KB "
        "RAM, 2 MB Flash.\n"
        "• Pico 2: RP2350, 2 Kerne (Cortex-M33 oder RISC-V) mit "
        "150 MHz, 520 KB RAM, 4 MB Flash.\n"
        "Beide: 26 GPIOs mit 3,3 V, 3 ADC-Eingänge (12 Bit), "
        "PWM, I2C, SPI, UART und PIO (frei programmierbare "
        "Schnittstellen).\n"
        "Programmieren mit MicroPython, C/C++ oder Arduino.",
        nullptr
    },
    {
        "Netzteil", nullptr, nullptr,
        "Der Pi braucht ein gutes Netzteil, ein Handy-Ladegerät "
        "reicht oft nicht:\n"
        "• Pi 5: 5 V, 5 A über USB-C (offizielles 27-W-Netzteil). "
        "Mit nur 3 A begrenzt er den Strom für die USB-Buchsen.\n"
        "• Pi 4: 5 V, 3 A über USB-C\n"
        "• Zero 2 W: 5 V, 2,5 A über Micro-USB\n"
        "Zu schwaches Netzteil = Abstürze und kaputte SD-Karten.",
        nullptr
    },
    {
        "Raspberry Pi OS", nullptr, nullptr,
        "Raspberry Pi OS ist das offizielle Betriebssystem. Es "
        "basiert auf Debian Linux.\n"
        "• mit Desktop: Fenster, Browser, Thonny (für Python)\n"
        "• Lite: nur Terminal, spart Speicher und Strom. Gut für "
        "Server und Projekte ohne Bildschirm.\n"
        "Nimm die 64-Bit-Version (ab Pi 3). Das System liegt auf "
        "einer microSD-Karte, beim Pi 5 auch auf einer SSD.",
        nullptr
    },
    {
        "Pi Imager", nullptr, nullptr,
        "Mit dem Programm Raspberry Pi Imager (für Windows, Mac, "
        "Linux) schreibst du das System auf die SD-Karte:\n"
        "1. Modell wählen\n"
        "2. Betriebssystem wählen\n"
        "3. SD-Karte wählen\n"
        "4. Einstellungen anpassen: Hostname, Benutzer und "
        "Passwort, WLAN, Land, Zeitzone und SSH einschalten\n"
        "So kannst du den Pi ohne Bildschirm und Tastatur sofort "
        "über das Netzwerk benutzen.",
        nullptr
    },
    {
        "Erster Start", nullptr, nullptr,
        "1. SD-Karte einstecken, dann erst das Netzteil.\n"
        "2. Der erste Start dauert etwas länger, weil sich das "
        "System erst einrichtet.\n"
        "3. Mit Bildschirm: Ein Assistent fragt nach Land, "
        "Benutzer, WLAN und Updates.\n"
        "4. Ohne Bildschirm: kurz warten, dann per SSH verbinden.\n"
        "Einen Standard-Benutzer „pi“ mit Passwort gibt es nicht "
        "mehr, du legst ihn selbst an.",
        nullptr
    },
    {
        "SSH-Zugriff", pi_ssh,
        "# auf dem Laptop:\n"
        "ssh pi@raspberrypi.local\n"
        "\n"
        "# oder mit der IP-Adresse:\n"
        "ssh pi@192.168.1.42\n"
        "\n"
        "# zurück zum Laptop:\n"
        "exit",
        "SSH (Secure Shell) öffnet ein Terminal auf dem Pi über "
        "das Netzwerk, verschlüsselt. Das geht von Windows, Mac "
        "und Linux aus mit dem Befehl ssh.\n"
        "„pi“ steht hier für deinen Benutzernamen, "
        "„raspberrypi“ für den Hostnamen aus dem Imager. Beim "
        "ersten Mal mit „yes“ bestätigen.",
        nullptr
    },
    {
        "Terminal", nullptr,
        "pwd          # wo bin ich?\n"
        "ls -l        # was liegt hier?\n"
        "cd projekte  # Ordner wechseln\n"
        "nano app.py  # Datei bearbeiten\n"
        "sudo reboot  # als Admin",
        "Den Pi bedienst du oft im Terminal mit der Shell Bash. "
        "Die wichtigsten Befehle lernst du im Bereich BASH.\n"
        "sudo führt einen Befehl mit Administrator-Rechten aus. "
        "Damit kannst du das System verändern, also vorsichtig "
        "benutzen.",
        nullptr
    },
    {
        "Updates", nullptr,
        "sudo apt update\n"
        "sudo apt full-upgrade\n"
        "\n"
        "# Programm installieren:\n"
        "sudo apt install i2c-tools",
        "apt ist die Paketverwaltung.\n"
        "• apt update holt die Liste, welche Versionen es gibt.\n"
        "• apt full-upgrade installiert alle Updates (auch neue "
        "Kernel und Firmware).\n"
        "• apt install installiert ein neues Programm.\n"
        "Mach regelmäßig Updates, besonders wenn der Pi im "
        "Netzwerk erreichbar ist.",
        nullptr
    },
    {
        "GPIO-Leiste", pi_leiste, nullptr,
        "Alle aktuellen Modelle haben 40 Pins in zwei Reihen. "
        "Pin 1 hat ein eckiges Lötauge.\n"
        "• 3,3 V an Pin 1 und 17, 5 V an Pin 2 und 4\n"
        "• GND an mehreren Pins, z. B. 6, 9, 14\n"
        "• 26 GPIOs, manche mit Zusatzaufgaben: I2C (GPIO 2/3), "
        "UART (14/15), SPI (9, 10, 11)\n"
        "Der Befehl pinout im Terminal zeigt die Belegung.",
        nullptr
    },
    {
        "BCM oder Board?", nullptr, nullptr,
        "Es gibt zwei Arten, Pins zu zählen:\n"
        "• Board: die Platznummer auf der Leiste (1 bis 40)\n"
        "• BCM: die GPIO-Nummer des Chips, z. B. GPIO 17\n"
        "gpiozero benutzt BCM: LED(17) heißt GPIO 17.\n"
        "Aufgabe: Auf welchem Platz der Leiste liegt GPIO 17? Tipp: "
        "pinout ausführen.",
        "GPIO 17 liegt auf Platz (Board-Pin) 11.\n"
        "In gpiozero kannst du auch LED(\"BOARD11\") schreiben, "
        "das ist derselbe Pin. Verwechselt man die Zählweisen, "
        "blinkt einfach nichts, oder ein falscher Pin schaltet."
    },
    {
        "Nur 3,3 V an GPIO", pi_teiler, nullptr,
        "Die GPIOs vertragen nur 3,3 V. 5 V an einem Eingang "
        "können den Pi zerstören, und es gibt keinen Schutz.\n"
        "Ein Pin liefert nur wenige mA (höchstens ca. 16 mA).\n"
        "Aufgabe: Ein Sensor gibt 5 V aus. Welche Spannung kommt "
        "über den Spannungsteiler (1 kΩ oben, 2 kΩ unten) am "
        "GPIO an?",
        "U = 5 V · 2 kΩ / (1 kΩ + 2 kΩ)\n"
        "U = 5 V · 2 / 3 ≈ 3,33 V\n"
        "Das passt für den Eingang. Für schnelle Signale oder "
        "beide Richtungen (z. B. I2C) nimmt man besser einen "
        "Pegelwandler."
    },
    {
        "LED mit gpiozero", pi_led,
        "from gpiozero import LED\n"
        "from time import sleep\n"
        "\n"
        "led = LED(17)\n"
        "while True:\n"
        "    led.on()\n"
        "    sleep(0.5)\n"
        "    led.off()\n"
        "    sleep(0.5)",
        "gpiozero ist die einfache Python-Bibliothek für die GPIOs. "
        "Sie ist im Raspberry Pi OS schon installiert und "
        "funktioniert auch auf dem Pi 5.\n"
        "Aufgabe: Wie groß ist der Strom bei 3,3 V, 330 Ω und "
        "2,0 V an der LED?",
        "I = (3,3 V - 2,0 V) / 330 Ω\n"
        "I = 1,3 V / 330 Ω ≈ 3,9 mA\n"
        "Das ist für den Pin gut verträglich."
    },
    {
        "LED blinken", nullptr,
        "from gpiozero import LED\n"
        "from signal import pause\n"
        "\n"
        "led = LED(17)\n"
        "led.blink(on_time=0.2,\n"
        "          off_time=0.8)\n"
        "pause()",
        "blink() lässt die LED im Hintergrund blinken. Dein "
        "Programm muss dafür keine Schleife haben.\n"
        "pause() hält das Programm am Leben, bis du es mit Strg+C "
        "beendest. Ohne pause() wäre das Skript sofort fertig und "
        "die LED aus.",
        nullptr
    },
    {
        "Taster", pi_taster,
        "from gpiozero import LED, Button\n"
        "from signal import pause\n"
        "\n"
        "led = LED(17)\n"
        "taster = Button(27)\n"
        "\n"
        "taster.when_pressed = led.on\n"
        "taster.when_released = led.off\n"
        "pause()",
        "Der Taster liegt zwischen GPIO 27 und GND. Button() "
        "schaltet den Pull-up-Widerstand im Pi ein. Gedrückt ist "
        "der Pin dann LOW.\n"
        "when_pressed bekommt eine Funktion ohne Klammern, also "
        "led.on und nicht led.on(). gpiozero ruft sie selbst auf, "
        "sobald der Taster gedrückt wird.",
        nullptr
    },
    {
        "PWM", nullptr,
        "from gpiozero import PWMLED\n"
        "from signal import pause\n"
        "\n"
        "led = PWMLED(17)\n"
        "led.value = 0.25   # 25 %\n"
        "\n"
        "led.pulse()   # auf und ab\n"
        "pause()",
        "PWMLED kann die Helligkeit steuern: value geht von 0 "
        "(aus) bis 1 (voll an). pulse() lässt sie sanft auf- und "
        "abschwellen.\n"
        "gpiozero macht PWM normalerweise in Software. Für LEDs "
        "reicht das. Für Servos gibt es die Klasse Servo, sie "
        "kann aber etwas zittern.",
        nullptr
    },
    {
        "Kein ADC", pi_adc,
        "from gpiozero import MCP3008\n"
        "from time import sleep\n"
        "\n"
        "poti = MCP3008(channel=0)\n"
        "while True:\n"
        "    print(poti.value * 3.3)\n"
        "    sleep(0.5)",
        "Der Pi hat keinen Analog-Digital-Wandler. Die GPIOs "
        "kennen nur HIGH und LOW.\n"
        "Für analoge Sensoren nimmt man einen externen ADC:\n"
        "• MCP3008: 10 Bit, 8 Kanäle, über SPI\n"
        "• ADS1115: 16 Bit, 4 Kanäle, über I2C\n"
        "poti.value liefert 0 bis 1. Mal 3,3 ergibt die Spannung "
        "(wenn der MCP3008 an 3,3 V hängt).",
        nullptr
    },
    {
        "I2C und SPI an", nullptr,
        "sudo raspi-config\n"
        "# 3 Interface Options\n"
        "#   I2C  -> Yes\n"
        "#   SPI  -> Yes\n"
        "\n"
        "# prüfen:\n"
        "ls /dev/i2c-* /dev/spidev*",
        "I2C und SPI sind am Anfang ausgeschaltet. Mit "
        "raspi-config (oder im Desktop im Konfigurations-Programm) "
        "schaltest du "
        "sie ein.\n"
        "Danach gibt es die Geräte /dev/i2c-1 und "
        "/dev/spidev0.0. Programme greifen darüber auf den Bus "
        "zu.",
        nullptr
    },
    {
        "I2C-Bus", pi_i2c,
        "sudo apt install i2c-tools\n"
        "i2cdetect -y 1",
        "I2C braucht nur zwei Leitungen: SDA (Daten, GPIO 2) und "
        "SCL (Takt, GPIO 3), dazu 3,3 V und GND. Jedes Gerät hat "
        "eine eigene Adresse, z. B. 0x76 für einen BME280 und "
        "0x3C für ein OLED-Display.\n"
        "i2cdetect -y 1 sucht auf Bus 1 und zeigt eine Tabelle "
        "mit den gefundenen Adressen. Erscheint nichts, die Kabel "
        "prüfen.",
        nullptr
    },
    {
        "Sensor über I2C", nullptr,
        "from smbus2 import SMBus\n"
        "\n"
        "with SMBus(1) as bus:\n"
        "    # Register 0xD0: Chip-ID\n"
        "    cid = bus.read_byte_data(\n"
        "        0x76, 0xD0)\n"
        "    print(hex(cid))",
        "Hier wird ein Register eines BME280 (Temperatur, "
        "Luftdruck, Feuchte) an Adresse 0x76 gelesen. Ein BME280 "
        "antwortet mit 0x60, ein BMP280 mit 0x58.\n"
        "smbus2 installierst du mit pip in einer venv. Für echte "
        "Messwerte nimmt man eine fertige Bibliothek, die auch die "
        "Umrechnung macht.",
        nullptr
    },
    {
        "Kamera", nullptr,
        "rpicam-hello\n"
        "rpicam-still -o foto.jpg\n"
        "rpicam-vid -t 10000 -o film.h264",
        "Die Kamera kommt mit einem Flachbandkabel an eine "
        "Kamera-Buchse. Der Pi 5 hat eine kleinere Buchse und "
        "braucht ein passendes Kabel.\n"
        "• rpicam-hello: Vorschau\n"
        "• rpicam-still: Foto\n"
        "• rpicam-vid: Video, -t 10000 = 10 s\n"
        "In älteren Anleitungen heißen sie libcamera-... In "
        "Python nutzt man die Bibliothek Picamera2.",
        nullptr
    },
    {
        "Python und venv", nullptr,
        "python3 -m venv \\\n"
        "  --system-site-packages env\n"
        "source env/bin/activate\n"
        "pip install flask\n"
        "python app.py",
        "Ein pip install direkt ins System bricht mit "
        "„externally-managed-environment“ ab. Das schützt die "
        "Python-Pakete des Systems.\n"
        "Lösung: eine virtuelle Umgebung (venv) im Projektordner. "
        "Mit --system-site-packages siehst du darin auch "
        "gpiozero und andere Pakete des Systems.\n"
        "Viele Pakete gibt es auch über apt, z. B. python3-flask.",
        nullptr
    },
    {
        "Autostart: systemd", nullptr,
        "# /etc/systemd/system/\n"
        "#   lern.service\n"
        "[Unit]\n"
        "Description=Mein Programm\n"
        "After=network.target\n"
        "\n"
        "[Service]\n"
        "User=pi\n"
        "WorkingDirectory=/home/pi\n"
        "ExecStart=python3 app.py\n"
        "Restart=always\n"
        "\n"
        "[Install]\n"
        "WantedBy=multi-user.target",
        "systemd startet beim Booten alle Dienste. Mit so einer "
        "Datei wird dein Programm ein eigener Dienst. "
        "Restart=always startet es nach einem Absturz neu.\n"
        "Einschalten: sudo systemctl enable --now lern\n"
        "Zustand und Ausgaben: systemctl status lern\n"
        "Mit venv bei ExecStart den Python aus env/bin nehmen.",
        nullptr
    },
    {
        "Autostart: cron", nullptr,
        "crontab -e\n"
        "\n"
        "# diese Zeile anfügen:\n"
        "@reboot python3 /home/pi/app.py",
        "cron führt Befehle zu bestimmten Zeiten aus. @reboot "
        "heißt: einmal nach jedem Start.\n"
        "Das ist einfacher als systemd, aber: Ausgaben siehst du "
        "nicht, und bei einem Absturz startet nichts neu. Braucht "
        "dein Programm das Netzwerk, ist es beim Start vielleicht "
        "noch nicht da.\n"
        "Für Dauer-Programme ist systemd die bessere Wahl.",
        nullptr
    },
    {
        "Temperatur", nullptr,
        "vcgencmd measure_temp\n"
        "# temp=52.1'C\n"
        "\n"
        "vcgencmd get_throttled\n"
        "# throttled=0x0",
        "Ab etwa 80 °C bremst sich der Pi selbst (drosselt den "
        "Takt). Beim Pi 5 hilft der aktive Kühler.\n"
        "get_throttled zeigt Probleme als Bits:\n"
        "• 0x1: Unterspannung jetzt\n"
        "• 0x10000: Unterspannung seit dem Start\n"
        "• 0x40000: seit dem Start gedrosselt\n"
        "Aufgabe: Was bedeutet throttled=0x50000?",
        "0x50000 = 0x40000 + 0x10000\n"
        "Seit dem Start gab es Unterspannung, und der Pi wurde "
        "gedrosselt. Gerade jetzt ist alles in Ordnung (Bit 0x1 "
        "fehlt). Das Netzteil ist zu schwach."
    },
    {
        "Webserver Flask", nullptr,
        "from flask import Flask\n"
        "app = Flask(__name__)\n"
        "\n"
        "@app.route(\"/\")\n"
        "def start():\n"
        "    return \"Hallo vom Pi!\"\n"
        "\n"
        "app.run(host=\"0.0.0.0\",\n"
        "        port=5000)",
        "Flask ist ein kleines Web-Framework für Python. "
        "@app.route(\"/\") sagt: Diese Funktion beantwortet die "
        "Startseite.\n"
        "host=\"0.0.0.0\" macht den Server im ganzen Netzwerk "
        "erreichbar. Im Browser: http://raspberrypi.local:5000\n"
        "Mit gpiozero im selben Programm kannst du so eine LED "
        "über das Handy schalten.",
        nullptr
    },
    {
        "Projektideen", nullptr, nullptr,
        "• Pi-hole: blockiert Werbung für alle Geräte im "
        "Heimnetz. Der Pi arbeitet dabei als DNS-Server.\n"
        "• Home Assistant: Zentrale für das smarte Zuhause, "
        "verbindet Lampen, Sensoren und ESP32 (z. B. über MQTT). "
        "Gibt es als eigenes System im Pi Imager.\n"
        "• Wetterstation mit BME280 und Flask\n"
        "• Überwachungskamera, Medien-Center, Retro-Spiele",
        nullptr
    },
    {
        "Pico: MicroPython", nullptr, nullptr,
        "So kommt MicroPython auf den Pico:\n"
        "1. Taste BOOTSEL gedrückt halten und USB einstecken\n"
        "2. Ein Laufwerk erscheint (RPI-RP2, beim Pico 2 RP2350)\n"
        "3. Die passende .uf2-Datei von micropython.org darauf "
        "ziehen. Der Pico startet neu.\n"
        "Dann in Thonny unten rechts „MicroPython (Raspberry Pi "
        "Pico)“ wählen. Thonny kann die Firmware auch selbst "
        "installieren.",
        nullptr
    },
    {
        "Pico: Blink", nullptr,
        "from machine import Pin\n"
        "import time\n"
        "\n"
        "led = Pin(\"LED\", Pin.OUT)\n"
        "while True:\n"
        "    led.toggle()\n"
        "    time.sleep(0.5)",
        "Pin(\"LED\") ist die LED auf der Platine. Das klappt beim "
        "Pico, Pico W und Pico 2. Für eine eigene LED schreibst du "
        "die GPIO-Nummer, z. B. Pin(15, Pin.OUT).\n"
        "Speicherst du das Programm in Thonny als main.py auf dem "
        "Pico, startet es nach jedem Einschalten von selbst.",
        nullptr
    },
    {
        "Sicherheit", nullptr,
        "passwd   # neues Passwort\n"
        "\n"
        "# auf dem Laptop: Schlüssel\n"
        "ssh-keygen\n"
        "ssh-copy-id pi@raspberrypi.local",
        "• Ein starkes Passwort, nie das aus einer Anleitung\n"
        "• Regelmäßig Updates machen\n"
        "• Nicht als root arbeiten, nur bei Bedarf sudo. Den "
        "Root-Login über SSH gesperrt lassen.\n"
        "• Besser: Anmelden per SSH-Schlüssel statt Passwort\n"
        "• Den Pi nicht direkt ins Internet stellen (keine "
        "Portfreigabe im Router), lieber VPN",
        nullptr
    },
    {
        "Herunterfahren", nullptr,
        "sudo shutdown -h now\n"
        "# oder kurz:\n"
        "sudo poweroff\n"
        "\n"
        "sudo reboot     # Neustart",
        "Zieh nie einfach den Stecker! Wenn Linux gerade auf die "
        "SD-Karte schreibt, kann das Dateisystem kaputt gehen.\n"
        "Erst herunterfahren, warten bis die grüne LED aus ist "
        "bzw. nicht mehr flackert, dann den Strom trennen.\n"
        "Der Pi 5 hat eine Ein-Taste: Drücken (im Desktop "
        "zweimal) fährt ihn sauber herunter.",
        nullptr
    },
    {
        "Fehler: Spannung", nullptr, nullptr,
        "Anzeichen für Unterspannung:\n"
        "• Blitz-Symbol oder Warnung „Low voltage“ auf dem "
        "Bildschirm\n"
        "• „Undervoltage detected!“ in der Ausgabe von dmesg\n"
        "• zufällige Abstürze, USB-Geräte fallen aus\n"
        "Ursache: schwaches Netzteil oder dünnes, langes Kabel. "
        "Abhilfe: das offizielle Netzteil benutzen und stromhungrige "
        "Geräte (Festplatte) mit eigener Versorgung betreiben.",
        nullptr
    },
    {
        "Fehler: SD-Karte", nullptr, nullptr,
        "Die SD-Karte ist die häufigste Fehlerquelle:\n"
        "• Pi startet nicht, nur die rote LED leuchtet, oder die "
        "grüne blinkt in einem Muster\n"
        "• Fehler „read-only file system“\n"
        "Gründe: Stecker gezogen ohne Herunterfahren, schwaches "
        "Netzteil, billige oder alte Karte.\n"
        "Abhilfe: Markenkarte (Klasse A1/A2), Karte mit dem Imager "
        "neu beschreiben, Backups machen. Pi 4 und 5 können auch "
        "von USB-SSD starten.",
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
    { "ARDUINO",      ANZAHL_VON(ARDUINO_KARTEN),    nullptr, nullptr, 0, AUFDECKEN, 0, ARDUINO_KARTEN },
    { "ESP32",        ANZAHL_VON(ESP32_KARTEN),      nullptr, nullptr, 0, AUFDECKEN, 0, ESP32_KARTEN },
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
