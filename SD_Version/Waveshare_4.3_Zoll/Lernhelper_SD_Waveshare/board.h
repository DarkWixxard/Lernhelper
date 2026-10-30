// ============================================================
// BOARD: Waveshare ESP32-S3-Touch-LCD-4.3
//
// Das ist die einzige Datei (neben der .ino und den Schriften),
// die sich zwischen CYD und Waveshare unterscheidet. Alle Seiten
// (menu.cpp, spanisch.cpp, ...) sind bei beiden Boards gleich.
// ============================================================

#pragma once

#include <lvgl.h>


// Bildschirm im Querformat, in echten Pixeln
constexpr int SCREEN_W = 800;
constexpr int SCREEN_H = 480;

// Die Seiten sind für eine Höhe von 240 Punkten geplant.
// Hier ist ein Punkt 2 x 2 Pixel groß, alles wird also doppelt
// so groß gezeichnet. Die Seiten sind dadurch 400 Punkte breit,
// etwas breiter als beim CYD (320).
constexpr int SKALIERUNG = 2;

// Schriften mit ä ö ü ß, á é í ó ú ñ ¿ ¡ und Ω (lernfont_*.c)
// sowie eine Schrift mit gleich breiten Zeichen für Programmcode
// (lerncode_*.c). Doppelt so groß wie beim CYD.
LV_FONT_DECLARE(lernfont_28);
LV_FONT_DECLARE(lernfont_40);
LV_FONT_DECLARE(lerncode_28);

static const lv_font_t *const FONT_NORMAL = &lernfont_28;
static const lv_font_t *const FONT_GROSS  = &lernfont_40;
static const lv_font_t *const FONT_CODE   = &lerncode_28;

// Was die Hardware kann
//
// Das Hintergrundlicht hängt an einem IO-Expander (CH422G) und
// kann nur an und aus, nicht heller und dunkler.
// Der Touch ist kapazitiv und muss nicht kalibriert werden.
constexpr bool HAT_HELLIGKEIT_REGLER = false;
constexpr bool HAT_TOUCH_KALIBRIERUNG = false;

constexpr const char *BOARD_NAME = "Waveshare 4,3\"";

// Akkuanzeige
//
// Das Board lädt den Akku selbst (Buchse "BAT"), kann seine Spannung
// aber nicht messen. Deshalb kommt ein Spannungsteiler aus zwei
// gleichen Widerständen (2 x 100 kOhm) an den Anschluss "Sensor".
// Dort liegt GPIO 6, der analog messen kann und vom Display nicht
// benutzt wird. Am Pin kommt die halbe Akkuspannung an.
// Ohne Spannungsteiler: AKKU_PIN auf -1 setzen, dann ist die Anzeige aus.
// Anschluss: siehe Gehaeuse/ANLEITUNG.md
constexpr int   AKKU_PIN    = 6;
constexpr float AKKU_TEILER = 2.0f;   // (R1 + R2) / R2
