// ============================================================
// BILDSCHIRME (Waveshare 4,3", 800 x 480)
//
// Gemeinsame Konstanten und Funktionen für alle Seiten.
// Jede Seite (Menü, Spanisch, Elektrotechnik) steckt in einer
// eigenen .cpp-Datei.
// ============================================================

#pragma once

#include <lvgl.h>


// Bildschirm im Querformat
constexpr int SCREEN_W = 800;
constexpr int SCREEN_H = 480;

// Farben
constexpr uint32_t COLOR_BACKGROUND = 0x101820;
constexpr uint32_t COLOR_CARD       = 0x1E3A5F;
constexpr uint32_t COLOR_HIGHLIGHT  = 0xFFD166;
constexpr uint32_t COLOR_HINT       = 0x8899AA;

// Schriften. Auf dem großen Display sind die Standardgrößen
// zu klein, deshalb gibt es hier drei Stufen.
// Alle drei müssen in lv_conf.h aktiviert sein.
static const lv_font_t *const FONT_NORMAL = &lv_font_montserrat_20;
static const lv_font_t *const FONT_GROSS  = &lv_font_montserrat_28;
static const lv_font_t *const FONT_RIESIG = &lv_font_montserrat_40;


// --- Seiten (jeweils in eigener Datei) ----------------------

void show_menu();            // menu.cpp
void show_spanisch();        // spanisch.cpp
void show_elektrotechnik();  // elektrotechnik.cpp


// --- Hilfsfunktionen (menu.cpp) -----------------------------

// Erstellt eine leere Seite mit Titel und Zurück-Button,
// der ins Hauptmenü führt.
lv_obj_t *create_page(const char *title);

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
