// ============================================================
// SCHNITTSTELLEN (Bild einer Verbindung)
//
// Auf der SD-Karte steht bei einer Karte z. B.
//   verbindung: punkt
//   geraete: µC | Modul
//   leitung: TX > RX
//   leitung: RX < TX
//   leitung: GND - GND
// inhalt.cpp macht daraus eine Schnittstelle, und
// schnittstelle_zeichnen() zeichnet das Bild dazu.
// ============================================================

#pragma once

#include "screens.h"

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

// Zeichnet das Bild auf eine Fläche (Breite BREITE - 34 Punkte).
// Die Höhe der Fläche wird passend eingestellt.
void schnittstelle_zeichnen(lv_obj_t *flaeche, const Schnittstelle &s);
