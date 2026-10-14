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
// Die Button-Farbe ist einstellbar, siehe button_farbe() unten.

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
void show_einstellungen();   // einstellungen.cpp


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


// --- Einstellungen (einstellungen.cpp) -----------------------
//
// Alle Einstellungen in einer Struktur. Sie wird als Ganzes im
// Flash-Speicher gesichert und beim Start wieder geladen.
// Wenn sich die Struktur ändert, EINSTELLUNGEN_VERSION erhöhen,
// dann werden alte gespeicherte Werte verworfen.

constexpr uint8_t EINSTELLUNGEN_VERSION = 1;

struct Einstellungen
{
    uint8_t version;

    // Lernen
    bool    deutsch_zuerst;   // Karte zeigt zuerst Deutsch
    bool    zufall;           // Karten gemischt

    // Gerät
    uint8_t helligkeit;       // 10 bis 100 Prozent
    uint8_t timeout_minuten;  // 0 = Bildschirm bleibt an
    uint8_t button_farbe;     // Nummer in der Farbliste

    // Touch-Kalibrierung: Rohwerte am linken/rechten und
    // oberen/unteren Bildschirmrand
    int16_t touch_x_min, touch_x_max;
    int16_t touch_y_min, touch_y_max;
};

extern Einstellungen einstellungen;

// Aktuelle Button-Farbe als Hex-Wert, z. B. 0xE53935
uint32_t button_farbe();


// --- Fortschritt (spanisch.cpp, elektrotechnik.cpp) ----------

void spanisch_fortschritt_zuruecksetzen();
void elektro_fortschritt_zuruecksetzen();

int anzahl_vokabeln();
int anzahl_saetze();
int anzahl_grammatik();
int anzahl_bauteile();


// --- Hardware (Lernhelper_CYD.ino) ---------------------------
//
// Nur die .ino-Datei kennt die Hardware. Die Seiten rufen
// diese Funktionen auf, wenn sie etwas am Gerät ändern.

void     hw_helligkeit(uint8_t prozent);       // Hintergrundlicht
bool     hw_touch_roh(int &x, int &y);         // Rohwerte, true = gedrückt
uint32_t hw_freier_speicher();                 // in Byte
void     hw_einstellungen_speichern();         // in den Flash
