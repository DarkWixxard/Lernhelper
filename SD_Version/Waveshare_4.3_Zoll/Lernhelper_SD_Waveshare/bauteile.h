// ============================================================
// BAUTEILE (Datentypen)
//
// Die Bauteile selbst stehen auf der SD-Karte, z. B. in
// 03_elektrotechnik/1_bauteile.txt. Dort steht bei jedem Bauteil
// der Name seines Schaltzeichens ("symbol: widerstand"). Welche
// Namen es gibt, steht unten in SYMBOL_NAMEN (bauteile.cpp).
// ============================================================

#pragma once

#include "screens.h"

// Welches Schaltzeichen gezeichnet werden soll
enum class Symbol
{
    Widerstand,
    Potentiometer,
    NTC,
    PTC,
    LDR,
    Varistor,
    Kondensator,
    Elko,
    Spule,
    Quarz,
    Diode,
    ZDiode,
    Freilaufdiode,
    LED,
    Fotodiode,
    Transistor,
    PNP,
    MOSFET,
    Thyristor,
    Triac,
    Optokoppler,
    OPV,
    Spannungsregler,
    Lampe,
    Batterie,
    Solarzelle,
    Wechselspannung,
    Schalter,
    Taster,
    Relais,
    Sicherung,
    Motor,
    Generator,
    Transformator,
    Lautsprecher,
    Mikrofon,
    Summer,
    Antenne,
    Voltmeter,
    Amperemeter,
    Masse,
    UND,
    ODER,
    NICHT,
    // Neu: weitere Bauteile
    Schottky,
    Kapazitaetsdiode,
    Brueckengleichrichter,
    DIAC,
    IGBT,
    PMOSFET,
    JFET,
    Darlington,
    Oeffner,
    Wechsler,
    Reedkontakt,
    Drehkondensator,
    Trimmpoti,
    SpuleMitKern,
    Akku,
    Glimmlampe,
    Wattmeter,
    Ohmmeter,
    Shunt,
    Ferritperle,
    Thermoelement,
    NAND,
    NOR,
    XOR,
    XNOR,
    SchmittTrigger,
    NE555
};

struct Bauteil
{
    const char *name;         // höchstens ca. 16 Zeichen
    Symbol      symbol;
    const char *formelzeichen;
    const char *einheit;
    const char *formel;
    const char *erklaerung;   // höchstens 3 Zeilen auf dem CYD
};

// Name von der SD-Karte (z. B. "widerstand") in ein Schaltzeichen
// umwandeln. false = unbekannter Name.
bool symbol_aus_name(const char *name, Symbol *symbol);

// Die Bauteile einer Datei übergeben (bleiben im Speicher, bis die
// nächste Datei geladen wird) und anzeigen
void bauteile_setzen(const Bauteil *liste, int anzahl);
void show_bauteile_bei(int index, lv_event_cb_t on_back);
void show_bauteil_quiz(const char *titel, lv_event_cb_t on_back);
