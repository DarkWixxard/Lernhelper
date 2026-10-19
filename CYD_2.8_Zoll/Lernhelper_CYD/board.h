// ============================================================
// BOARD: CYD 2,8" (ESP32-2432S028R)
//
// Das ist die einzige Datei (neben der .ino und den Schriften),
// die sich zwischen CYD und Waveshare unterscheidet. Alle Seiten
// (menu.cpp, spanisch.cpp, ...) sind bei beiden Boards gleich.
// ============================================================

#pragma once

#include <lvgl.h>


// Bildschirm im Querformat, in echten Pixeln
constexpr int SCREEN_W = 320;
constexpr int SCREEN_H = 240;

// Die Seiten sind für eine Höhe von 240 Punkten geplant.
// Beim CYD ist ein Punkt genau ein Pixel.
constexpr int SKALIERUNG = 1;

// Schriften mit ä ö ü ß, á é í ó ú ñ ¿ ¡ und Ω (lernfont_*.c)
// sowie eine Schrift mit gleich breiten Zeichen für Programmcode
// (lerncode_*.c). Die eingebauten LVGL-Schriften können das nicht.
LV_FONT_DECLARE(lernfont_14);
LV_FONT_DECLARE(lernfont_20);
LV_FONT_DECLARE(lerncode_14);

static const lv_font_t *const FONT_NORMAL = &lernfont_14;
static const lv_font_t *const FONT_GROSS  = &lernfont_20;
static const lv_font_t *const FONT_CODE   = &lerncode_14;

// Was die Hardware kann
constexpr bool HAT_HELLIGKEIT_REGLER = true;   // PWM am Hintergrundlicht
constexpr bool HAT_TOUCH_KALIBRIERUNG = true;  // resistiver Touch

constexpr const char *BOARD_NAME = "CYD 2,8\"";

// Akkuanzeige
//
// Die Akkuspannung wird über einen Spannungsteiler aus zwei gleichen
// Widerständen (z. B. 2 x 100 kOhm) gemessen. Am Pin kommt also die
// halbe Spannung an. GPIO 35 liegt an der Buchse P3 und kann nur
// messen, nicht schalten - genau richtig dafür.
// Ohne Akku: AKKU_PIN auf -1 setzen, dann ist die Anzeige aus.
constexpr int   AKKU_PIN    = 35;
constexpr float AKKU_TEILER = 2.0f;   // (R1 + R2) / R2
