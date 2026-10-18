// ============================================================
// ZEICHNEN
//
// Linien, Rechtecke, Kreise und Schaltzeichen auf einer
// Zeichenfläche. Alle Angaben in Punkten (siehe screens.h),
// beim Waveshare wird automatisch doppelt so groß gezeichnet.
//
// Genutzt von: bauteile.cpp, schnittstellen.cpp, schaltungen.cpp
// ============================================================

#pragma once

#include <initializer_list>
#include <lvgl.h>


struct Punkt
{
    int16_t x, y;
};


// --- Zeichenfläche ------------------------------------------

// Leere Fläche ohne Rahmen, auf die gezeichnet wird
lv_obj_t *zeichenflaeche_erstellen(lv_obj_t *parent, int w, int h);

// Alles auf der Fläche löschen (vor dem nächsten Bild)
void zeichnung_leeren(lv_obj_t *flaeche);

// Alle folgenden Angaben um dx, dy verschieben (z. B. um eine
// Schaltung mittig auf die Fläche zu setzen)
void zeichnung_verschieben(int dx, int dy);


// --- Grundformen ---------------------------------------------

// Linienzug durch alle Punkte
void linie(lv_obj_t *f, std::initializer_list<Punkt> punkte, int breite = 2);
void linie(lv_obj_t *f, const lv_point_precise_t *punkte, int anzahl, int breite = 3);

void gestrichelt(lv_obj_t *f, Punkt a, Punkt b, int breite = 2);
void pfeil(lv_obj_t *f, Punkt von, Punkt nach, int breite = 2);
void rechteck(lv_obj_t *f, int x, int y, int w, int h, int rand = 2, bool gefuellt = false);
void kreis(lv_obj_t *f, int cx, int cy, int radius, const char *text = nullptr, int rand = 2);
void punkt(lv_obj_t *f, int x, int y);   // Verbindungspunkt
lv_obj_t *beschriftung(lv_obj_t *f, const char *text, int x, int y,
                       uint32_t farbe = 0xFFFFFF);

// Halbkreise nebeneinander (Spule), Wölbung nach oben.
// Mit "senkrecht" untereinander, Wölbung nach rechts.
// "umgedreht" wölbt zur anderen Seite (unten bzw. links).
void boegen(lv_obj_t *f, int x, int y, int radius, int anzahl,
            bool senkrecht = false, bool umgedreht = false);


// --- Schaltzeichen für Schaltungen ---------------------------
//
// Jedes Bauteil sitzt mittig auf (x, y). Die Anschlüsse liegen
// 20 Punkte links und rechts davon (waagrecht) bzw. 20 Punkte
// darüber und darunter (senkrecht). Die Leitungen dorthin
// zeichnet man selbst mit linie().
//
// "name" steht neben dem Bauteil, z. B. "R1" oder "220 Ω".

// Flussrichtung bei Dioden: in welche Richtung der Pfeil zeigt
enum Richtung { NACH_RECHTS, NACH_LINKS, NACH_OBEN, NACH_UNTEN };

void bt_widerstand(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_poti(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_ldr(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_ntc(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_kondensator(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_spule(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_diode(lv_obj_t *f, int x, int y, Richtung r, const char *name);
void bt_zdiode(lv_obj_t *f, int x, int y, Richtung r, const char *name);
void bt_led(lv_obj_t *f, int x, int y, Richtung r, const char *name);
void bt_batterie(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);  // Plus oben/links
void bt_lampe(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_rund(lv_obj_t *f, int x, int y, bool senkrecht, const char *buchstabe); // V, A, M, G
void bt_schalter(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_taster(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);
void bt_relais(lv_obj_t *f, int x, int y, bool senkrecht, const char *name);    // nur die Spule
void bt_masse(lv_obj_t *f, int x, int y);                                         // Anschluss oben

// NPN-Transistor: Basis bei (x - 20, y), Kollektor bei (x + 10, y - 20),
// Emitter bei (x + 10, y + 20)
void bt_npn(lv_obj_t *f, int x, int y, const char *name);
