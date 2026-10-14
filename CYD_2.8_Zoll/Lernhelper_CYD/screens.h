// ============================================================
// BILDSCHIRME
//
// Gemeinsame Konstanten und Funktionen für alle Seiten.
// Jede Seite (Menü, Spanisch, Elektrotechnik) steckt in einer
// eigenen .cpp-Datei.
// ============================================================

#pragma once

#include <lvgl.h>


// Bildschirm im Querformat
constexpr int SCREEN_W = 320;
constexpr int SCREEN_H = 240;

// Farben
constexpr uint32_t COLOR_BACKGROUND = 0x101820;
constexpr uint32_t COLOR_CARD       = 0x1E3A5F;
constexpr uint32_t COLOR_HIGHLIGHT  = 0xFFD166;
constexpr uint32_t COLOR_HINT       = 0x8899AA;
constexpr uint32_t COLOR_BUTTON     = 0xE53935;  // rot, für alle Buttons

// Eigene Schriften mit ä ö ü ß und á é í ó ú ñ ¿ ¡ (lernfont_14.c,
// lernfont_20.c). Die eingebauten LVGL-Schriften können das nicht.
LV_FONT_DECLARE(lernfont_14);
LV_FONT_DECLARE(lernfont_20);

static const lv_font_t *const FONT_NORMAL = &lernfont_14;
static const lv_font_t *const FONT_GROSS  = &lernfont_20;


// --- Seiten (jeweils in eigener Datei) ----------------------

void show_menu();            // menu.cpp
void show_spanisch();        // spanisch.cpp
void show_elektrotechnik();  // elektrotechnik.cpp


// --- Hilfsfunktionen (menu.cpp) -----------------------------

// Erstellt eine leere Seite mit Titel und Zurück-Button.
// Ohne "on_back" führt der Zurück-Button ins Hauptmenü.
lv_obj_t *create_page(const char *title, lv_event_cb_t on_back = nullptr);

// Zeigt eine fertig aufgebaute Seite an und löscht die vorherige.
void show_screen(lv_obj_t *screen);

// Erstellt einen Button mit Text, der beim Antippen
// die Funktion "on_click" aufruft.
lv_obj_t *create_button(
    lv_obj_t *parent,
    const char *text,
    int x, int y,
    int w, int h,
    lv_event_cb_t on_click
);
