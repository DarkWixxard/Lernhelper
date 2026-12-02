// ============================================================
// BILDSCHIRME
//
// Gemeinsame Konstanten und Funktionen für alle Seiten.
// Jede Seite (Menü, Bereiche, Karteikarten, Lernkarten,
// Einstellungen) steckt in einer eigenen .cpp-Datei. Die Inhalte
// (Mechatronik) stehen in inhalt.cpp.
//
// Diese Datei und alle .cpp-Dateien sind beim CYD und beim
// Waveshare GLEICH. Was sich unterscheidet, steht in board.h.
// ============================================================

#pragma once

#include <lvgl.h>
#include "board.h"


// ------------------------------------------------------------
// Koordinaten
// ------------------------------------------------------------
//
// Die Seiten rechnen nicht in echten Pixeln, sondern in
// "Punkten". Die Seite ist immer 240 Punkte hoch. Beim CYD ist
// ein Punkt 1 Pixel, beim Waveshare 2 x 2 Pixel (SKALIERUNG in
// board.h). So passt dieselbe Seite auf beide Displays.

constexpr int BREITE = SCREEN_W / SKALIERUNG;  // CYD: 320, Waveshare: 400
constexpr int HOEHE  = SCREEN_H / SKALIERUNG;  // beide: 240

// Punkte in Pixel umrechnen
constexpr int px(int punkte) { return punkte * SKALIERUNG; }

// Wie lv_obj_set_pos & Co., nur in Punkten
void setze_pos(lv_obj_t *obj, int x, int y);
void setze_groesse(lv_obj_t *obj, int w, int h);
void setze_breite(lv_obj_t *obj, int w);
void setze_ausrichtung(lv_obj_t *obj, lv_align_t align, int x, int y);


// ------------------------------------------------------------
// Farben
// ------------------------------------------------------------

constexpr uint32_t COLOR_BACKGROUND = 0x101820;
constexpr uint32_t COLOR_CARD       = 0x1E3A5F;
constexpr uint32_t COLOR_CODE       = 0x0B1118;  // Kasten für Programmcode
constexpr uint32_t COLOR_HIGHLIGHT  = 0xFFD166;
constexpr uint32_t COLOR_HINT       = 0x8899AA;
constexpr uint32_t COLOR_RICHTIG    = 0x43A047;  // gewusst, richtige Antwort
constexpr uint32_t COLOR_FALSCH     = 0xE53935;  // nochmal, falsche Antwort
// Die Button-Farbe ist einstellbar, siehe button_farbe() unten.

#define ANZAHL_VON(arr) ((int)(sizeof(arr) / sizeof(arr[0])))

// Lupe (Font Awesome U+F002), steckt in der eigenen Schrift
#define SYMBOL_SUCHEN "\xEF\x80\x82"


// ------------------------------------------------------------
// Seiten (jeweils in eigener Datei)
// ------------------------------------------------------------

void show_menu();              // menu.cpp
void show_bereich(int nummer); // bereich.cpp (Untermenü eines Bereichs)
void show_einstellungen();     // einstellungen.cpp


// ------------------------------------------------------------
// Bausteine für Seiten (menu.cpp)
// ------------------------------------------------------------

// Erstellt eine leere Seite mit Titel und Zurück-Button.
// Ohne "on_back" führt der Zurück-Button ins Hauptmenü.
lv_obj_t *create_page(const char *title, lv_event_cb_t on_back = nullptr);

// Das Titel-Label einer Seite aus create_page, z. B. um den
// Titel zu ändern
lv_obj_t *page_title(lv_obj_t *screen);

// Zeigt eine fertig aufgebaute Seite an und löscht die vorherige.
void show_screen(lv_obj_t *screen);

// Erstellt einen Button mit Text, der beim Antippen
// die Funktion "on_click" aufruft. Angaben in Punkten.
lv_obj_t *create_button(
    lv_obj_t *parent,
    const char *text,
    int x, int y,
    int w, int h,
    lv_event_cb_t on_click
);

// Untermenü: Buttons untereinander, gleichmäßig verteilt.
// Passen nicht alle auf die Seite, kann man die Liste mit dem
// Finger nach oben schieben. Jeder Button merkt sich seine
// Nummer (menu_nummer), so können sich mehrere Einträge eine
// Klick-Funktion teilen.
struct MenuEintrag
{
    const char   *text;
    lv_event_cb_t on_click;
};
void create_menu_buttons(lv_obj_t *screen, const MenuEintrag *eintraege, int anzahl);
int  menu_nummer(lv_event_t *event);   // Nummer des angeklickten Eintrags

// Die Leiste unten: [< Zurück]  3 / 40  [Weiter >]
// Gibt das Label für den Zähler in der Mitte zurück.
lv_obj_t *create_nav_bar(lv_obj_t *screen, lv_event_cb_t on_prev, lv_event_cb_t on_next);


// ------------------------------------------------------------
// Karteikarten (karten.cpp)
// ------------------------------------------------------------
//
// Vorne steht etwas, Antippen deckt die Rückseite auf, nochmal
// Antippen deckt sie wieder zu. Ist die Karte aufgedeckt, werden
// die Buttons unten zu "Nochmal" und "Gewusst". Was man gewusst
// hat, wird im Flash gespeichert (Lernfortschritt).
// Für Vokabeln, Sätze und Python-Befehle.

struct Karte
{
    const char *vorne;    // z. B. Spanisch
    const char *hinten;   // z. B. Deutsch
};

// Ein Stapel merkt sich, bei welcher Karte man zuletzt war.
struct Stapel
{
    const char  *titel;
    const Karte *karten;
    int          anzahl;
    uint16_t    *reihenfolge;   // Platz für "anzahl" Nummern
    uint8_t     *gewusst;       // 1 Bit pro Karte, Platz für (anzahl + 7) / 8 Byte
    const char  *speicher_name; // Name im Flash, höchstens 15 Zeichen
    bool         umkehrbar;     // "Zuerst Deutsch" gilt für diesen Stapel
    bool         vorne_code;    // Vorderseite in der Code-Schrift
    int          current;
    bool         bereit;        // Reihenfolge schon erstellt?
    bool         gemischt;      // Reihenfolge ist zufällig
    bool         geladen;       // "gewusst" schon aus dem Flash geladen?
};

void show_karten(Stapel &stapel, lv_event_cb_t on_back);
void show_karten_bei(Stapel &stapel, int karte, lv_event_cb_t on_back);  // bestimmte Karte
void stapel_zuruecksetzen(Stapel &stapel);       // wieder ab Karte 1
void stapel_gewusst_loeschen(Stapel &stapel);    // alle "gewusst" löschen
int  stapel_anzahl_gewusst(Stapel &stapel);


// ------------------------------------------------------------
// Suchliste (liste.cpp)
// ------------------------------------------------------------
//
// Eine Liste aller Einträge eines Bereichs mit Suchfeld und
// Bildschirmtastatur. Antippen öffnet den Eintrag, "<" auf der
// Karte führt zurück zur Liste.
//
//   +--------------------------------+
//   | <          SUCHEN              |
//   |  [haus                     ]   |
//   |  la casa          das Haus     |
//   |  la casa de ...   ...          |
//   +--------------------------------+
//
// Eine Liste besteht aus mehreren Quellen, z. B. Vokabeln, Sätze
// und Grammatik.

struct ListenQuelle
{
    int  (*anzahl)();
    void (*text)(int i, const char **links, const char **rechts);  // was in der Zeile steht
    void (*oeffnen)(int i, lv_event_cb_t zurueck);                  // Eintrag i anzeigen
};

struct Liste
{
    const char         *titel;
    const ListenQuelle *quellen;
    int                 anzahl_quellen;
    lv_event_cb_t       zurueck;      // "<" in der Liste
    char                suche[32];    // bleibt erhalten, wenn man zurückkommt
    int                 seite;
};

void show_liste(Liste &liste);

// Lupen-Button oben rechts auf einer Seite
void create_such_button(lv_obj_t *screen, lv_event_cb_t on_click);


// ------------------------------------------------------------
// Auswahl-Quiz (auswahl.cpp)
// ------------------------------------------------------------
//
// Oben eine Frage, darunter vier Antworten zum Antippen. Eine ist
// richtig, die anderen drei sind andere Einträge aus derselben
// Liste. Richtig wird grün, falsch rot.

struct AuswahlQuiz
{
    const char *titel;
    int         anzahl;                                  // Einträge in der Liste
    void      (*frage_zeigen)(lv_obj_t *bereich, int i); // Frage zu Eintrag i aufbauen
    const char *(*antwort)(int i);                       // richtige Antwort zu Eintrag i
    int         richtige;                                // Punktestand dieser Runde
    int         gestellt;
};

void show_auswahl_quiz(AuswahlQuiz &quiz, lv_event_cb_t on_back);


// ------------------------------------------------------------
// Lernkarten (lernkarten.cpp)
// ------------------------------------------------------------
//
// Eine Seite mit Überschrift und Inhalt zum Durchblättern.
// Für Grammatik, Schnittstellen, Schaltungen und Python.
// Ist der Inhalt zu lang, kann man ihn mit dem Finger
// nach oben schieben (scrollen).
//
//   +--------------------------------+
//   | <    LED mit Vorwiderstand     |
//   |  (Zeichnung, optional)         |
//   |  (Code, optional)              |
//   |  Text ...                      |
//   |  Lösung (Antippen: auf / zu)   |
//   | [< Zurück]  3 / 15  [Weiter >] |
//   +--------------------------------+

struct Lernkarte
{
    const char *titel;
    const char *code;      // nullptr = kein Code-Kasten
    const char *text;      // nullptr = kein Text
    const char *loesung;   // nullptr = nichts aufzudecken
};

// Eine Lernkarte mit eigenem Bild. Für Bereiche, bei denen jede
// Karte ein anderes Bild (oder keins) hat: OPV, MOSFET, Oszi,
// Informatik, Python-Bibliotheken. "bild" zeichnet auf eine
// Fläche von 280 x 110 Punkten, nullptr = kein Bild.
struct Thema
{
    const char *titel;
    void      (*bild)(lv_obj_t *f);
    const char *code;
    const char *text;
    const char *loesung;
};

// Liefert die Karte Nummer "index"
typedef Lernkarte (*KartenGeber)(int index);

// Zeichnet das Bild zur Karte Nummer "index"
typedef void (*Zeichner)(lv_obj_t *flaeche, int index);

struct Lernstapel
{
    const char  *titel;           // wird nicht angezeigt, nur zur Übersicht
    int          anzahl;
    KartenGeber  karte;
    Zeichner     zeichner;        // nullptr = keine Bilder
    int          bild_hoehe;      // in Punkten
    const char  *aufdecken_text;  // Hinweis, z. B. "Tippen für die Lösung"
    int          current;
    const Thema *themen;          // statt karte/zeichner: Karten mit eigenem Bild
};

// Die Fläche für Bilder in Lernkarten (in Punkten)
constexpr int BILD_W = 280;
constexpr int BILD_H = 110;

void show_lernkarten(Lernstapel &stapel, lv_event_cb_t on_back);


// ------------------------------------------------------------
// Akku (akku.cpp)
// ------------------------------------------------------------

// Ladezustand in Prozent, -1 = kein Akku angeschlossen
int akku_prozent();

// Symbol und Prozent, z. B. LV_SYMBOL_BATTERY_3 " 78 %"
void akku_text(char *text, int laenge);

// Kleine Anzeige oben rechts, aktualisiert sich alle 10 Sekunden
void create_akku_anzeige(lv_obj_t *screen);


// ------------------------------------------------------------
// Einstellungen (einstellungen.cpp)
// ------------------------------------------------------------
//
// Alle Einstellungen in einer Struktur. Sie wird als Ganzes im
// Flash-Speicher gesichert und beim Start wieder geladen.
// Wenn sich die Struktur ändert, EINSTELLUNGEN_VERSION erhöhen,
// dann werden alte gespeicherte Werte verworfen.

constexpr uint8_t EINSTELLUNGEN_VERSION = 2;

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

    // Touch-Kalibrierung (nur CYD): Rohwerte am linken/rechten
    // und oberen/unteren Bildschirmrand
    int16_t touch_x_min, touch_x_max;
    int16_t touch_y_min, touch_y_max;

    // Lernen (seit Version 2)
    bool    gewusste_ueberspringen;   // Weiter/Zurück lässt gewusste Karten aus
};

extern Einstellungen einstellungen;

// Aktuelle Button-Farbe als Hex-Wert, z. B. 0xE53935
uint32_t button_farbe();


// ------------------------------------------------------------
// Bereiche (bereich.cpp, Inhalte in inhalt.cpp)
// ------------------------------------------------------------
//
// Ein Bereich ist ein Knopf im Hauptmenü, z. B. "Maschinenelemente".
// Er öffnet ein Untermenü mit Lernkarten, Karteikarten und Quiz.
// inhalt.cpp wird von Werkzeuge/flash_inhalt.py aus den Textdateien
// in SD_Version/SD-Karte erzeugt, nicht von Hand ändern.

enum EintragArt : uint8_t
{
    E_LERNKARTEN,     // Lernkarten mit Bild, Text und Lösung
    E_KARTEIKARTEN,   // Karteikarten mit Gewusst / Nochmal
    E_QUIZ,           // Quiz mit 4 Antworten zu den Karteikarten davor
};

struct BereichEintrag
{
    EintragArt   art;
    const char  *knopf;     // Text auf dem Knopf
    const char  *kurz;      // Name rechts in der Suchliste
    Lernstapel  *lern;      // bei E_LERNKARTEN
    Stapel      *stapel;    // bei E_KARTEIKARTEN und E_QUIZ
    AuswahlQuiz *quiz;      // bei E_QUIZ
};

struct Bereich
{
    const char           *titel;    // Überschrift des Untermenüs
    const char           *knopf;    // Text im Hauptmenü (mit \n)
    const BereichEintrag *eintraege;
    int                   anzahl;
};

extern const Bereich BEREICHE[];
extern const int     ANZAHL_BEREICHE;

// Für Einstellungen > Lernen und Info
void bereiche_fortschritt_zuruecksetzen();   // alle wieder ab Karte 1
void bereiche_gewusst_loeschen();            // alle "gewusst" löschen
int  bereiche_anzahl_gewusst();
int  bereich_anzahl_karten(int nummer);      // alle Karten eines Bereichs


// ------------------------------------------------------------
// Hardware (in der .ino-Datei)
// ------------------------------------------------------------
//
// Nur die .ino-Datei kennt die Hardware. Die Seiten rufen
// diese Funktionen auf, wenn sie etwas am Gerät ändern.

void     hw_helligkeit(uint8_t prozent);       // Hintergrundlicht
bool     hw_touch_roh(int &x, int &y);         // Rohwerte, true = gedrückt
uint32_t hw_freier_speicher();                 // in Byte
uint32_t hw_programm_groesse();                // Programm im Flash, in Byte
uint32_t hw_programm_platz();                  // Platz für das Programm, in Byte
void     hw_einstellungen_speichern();         // in den Flash
uint32_t hw_akku_millivolt();                  // 0 = keine Akkuanzeige

// Beliebige Daten unter einem Namen im Flash speichern bzw. laden
// (z. B. welche Karten gewusst sind). Laden gibt false zurück,
// wenn nichts Passendes gespeichert ist. Ist weniger gespeichert
// als verlangt (neue Karten hinten), wird mit 0 aufgefüllt.
void     hw_daten_speichern(const char *name, const void *daten, size_t laenge);
bool     hw_daten_laden(const char *name, void *daten, size_t laenge);
