// ============================================================
// BILDER: MIKRO
//
// Automatisch erzeugt von SD_Version/Werkzeuge/aus_altem_projekt.py
// aus mikrocontroller.cpp des alten Projekts. Die Textdateien auf der SD-Karte
// rufen die Bilder über ihren Namen auf, z. B.
//   bild: mikro.mg_aufbau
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
// Namen der Bilder
// ------------------------------------------------------------

extern const BildEintrag BILDER_MIKRO[] =
{
    { "mikro.mg_aufbau", mg_aufbau },
    { "mikro.mg_led", mg_led },
    { "mikro.mg_pullup", mg_pullup },
    { "mikro.mg_pulldown", mg_pulldown },
    { "mikro.mg_prellen", mg_prellen },
    { "mikro.mg_adc", mg_adc },
    { "mikro.mg_pwm", mg_pwm },
    { "mikro.mg_relais", mg_relais },
    { "mikro.ma_uno", ma_uno },
    { "mikro.ma_taster", ma_taster },
    { "mikro.ma_poti", ma_poti },
    { "mikro.ma_ldr", ma_ldr },
    { "mikro.esp_devkit", esp_devkit },
    { "mikro.esp_pins", esp_pins },
    { "mikro.esp_flash", esp_flash },
    { "mikro.esp_led", esp_led },
    { "mikro.esp_poti", esp_poti },
    { "mikro.esp_pwm", esp_pwm },
    { "mikro.esp_wlan", esp_wlan },
    { "mikro.esp_mqtt", esp_mqtt },
    { "mikro.esp_sleep", esp_sleep },
    { "mikro.pi_vergleich", pi_vergleich },
    { "mikro.pi_ssh", pi_ssh },
    { "mikro.pi_leiste", pi_leiste },
    { "mikro.pi_led", pi_led },
    { "mikro.pi_taster", pi_taster },
    { "mikro.pi_teiler", pi_teiler },
    { "mikro.pi_adc", pi_adc },
    { "mikro.pi_i2c", pi_i2c },
};

extern const int ANZAHL_BILDER_MIKRO = ANZAHL_VON(BILDER_MIKRO);
