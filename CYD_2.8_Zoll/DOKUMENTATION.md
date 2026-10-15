# Lernhelper – Dokumentation: CYD 2,8"

Ein selbstgebautes Lerngerät mit Touch-Display für **Spanisch** und **Elektrotechnik**.

> Diese Dokumentation gilt für das **ESP32-2432S028R („Cheap Yellow Display“, 2,8")**.
> Für das Waveshare 4,3" gibt es eine eigene: [../Waveshare_4.3_Zoll/DOKUMENTATION.md](../Waveshare_4.3_Zoll/DOKUMENTATION.md)

**Stand:** Oktober 2026

---

## Inhalt

1. [Überblick](#1-überblick)
2. [Hardware](#2-hardware)
3. [Software und Bibliotheken](#3-software-und-bibliotheken)
4. [Einrichtung Schritt für Schritt](#4-einrichtung-schritt-für-schritt)
5. [Aufbau des Codes](#5-aufbau-des-codes)
6. [Wie das Programm funktioniert](#6-wie-das-programm-funktioniert)
7. [Die Seiten](#7-die-seiten)
8. [Neue Inhalte hinzufügen](#8-neue-inhalte-hinzufügen)
9. [Wichtige Entscheidungen und Stolperfallen](#9-wichtige-entscheidungen-und-stolperfallen)
10. [Fehlersuche](#10-fehlersuche)
11. [Späterer Umstieg auf das Waveshare-Display](#11-späterer-umstieg-auf-das-waveshare-display)
12. [Ideen für später](#12-ideen-für-später)
13. [Verlauf](#13-verlauf)

---

## 1. Überblick

Das Gerät startet mit einem Hauptmenü und drei Bereichen:

| Bereich | Inhalt | Stand |
|---|---|---|
| **Spanisch** | Untermenü: Vokabeln, Sätze, Grammatik | 310 Vokabeln, 44 Sätze, 17 Grammatik-Themen |
| **Elektrotechnik** | Bauteilkarten mit Schaltzeichen, Einheit, Formel und Erklärung | 28 Bauteile |
| **Einstellungen** | Untermenü: Lernen und Gerät | Abfragerichtung, Mischen, Zurücksetzen, Helligkeit, Timeout, Button-Farbe, Touch kalibrieren, Info |

Die Oberfläche wird mit **LVGL 9** gebaut, einer Grafikbibliothek für Mikrocontroller. Programmiert wird in **C++** mit der **Arduino IDE**.

---

## 2. Hardware

### Aktuelles Board: ESP32-2432S028R („Cheap Yellow Display“, CYD)

| Eigenschaft | Wert |
|---|---|
| Chip | ESP32 (WROOM-32), 4 MB Flash, **kein PSRAM** |
| Display | 2,8 Zoll, ILI9341, über SPI angeschlossen |
| Auflösung | 320 × 240 Pixel (im Querformat) |
| Touch | **resistiv** (reagiert auf Druck), Controller XPT2046 |
| Größe ganzes Board | ca. 8,6 × 5,0 cm |
| Sichtbare Bildfläche | ca. **5,7 × 4,3 cm** (etwa eine Streichholzschachtel) |
| Extras auf der Platine | RGB-LED, Lichtsensor, Lautsprecheranschluss, SD-Kartenslot |

#### Pinbelegung

Die Pins sind fest auf der Platine verdrahtet und müssen nicht angeschlossen werden. Sie stehen nur im Code.

**Display (SPI-Bus „HSPI“)**

| Signal | Pin |
|---|---|
| MOSI | 13 |
| MISO | 12 |
| SCLK | 14 |
| CS | 15 |
| DC | 2 |
| Hintergrundbeleuchtung | 21 |

**Touch (eigener SPI-Bus „VSPI“)**

| Signal | Pin |
|---|---|
| CLK | 25 |
| MOSI | 32 |
| MISO | 39 |
| CS | 33 |
| IRQ | 36 |

> **Achtung:** Es gibt eine Variante des Boards mit **zwei USB-Buchsen**. Sie hat oft einen **ST7789** statt eines ILI9341 als Display-Chip. Siehe [Fehlersuche](#10-fehlersuche).

### Zum Vergleich: Waveshare ESP32-S3-Touch-LCD-4.3

| Eigenschaft | Wert |
|---|---|
| Chip | ESP32-S3 mit 8 MB PSRAM |
| Display | 4,3 Zoll, RGB-Parallel-Schnittstelle |
| Auflösung | 800 × 480 Pixel |
| Touch | **kapazitiv** (wie beim Handy), Controller GT911 |
| Größe ganzes Board | **10,6 × 6,8 cm** |
| Sichtbare Bildfläche | ca. **9,4 × 5,6 cm** (etwas größer als eine Bankkarte) |

### Größenvergleich

| | CYD 2,8" | Waveshare 4,3" | Waveshare 7" |
|---|---|---|---|
| Sichtbares Bild | 5,7 × 4,3 cm | 9,4 × 5,6 cm | ca. 15 × 9 cm |
| Bildfläche | ca. 24 cm² | ca. 53 cm² | ca. 135 cm² |
| Pixel | 320 × 240 | 800 × 480 | 800 × 480 bzw. 1024 × 600 |
| Zum Vorstellen | Streichholzschachtel | Bankkarte | Smartphone quer |

Das 4,3"-Bild ist also gut doppelt so groß wie das CYD und durch die vielen Pixel deutlich schärfer.

> **Zoll in cm umrechnen:** Die Zollangabe ist die **Bilddiagonale**. 1 Zoll = 2,54 cm, also 2,8" = 7,1 cm und 4,3" = 10,9 cm Diagonale. Breite und Höhe ergeben sich aus dem Seitenverhältnis.

---

## 3. Software und Bibliotheken

| Was | Wofür | Woher |
|---|---|---|
| Arduino IDE | Programm schreiben und hochladen | arduino.cc |
| Boardpaket **esp32** (Espressif) | Unterstützung für ESP32-Chips | Boardverwalter |
| **lvgl** (Version 9.x) | Grafikoberfläche: Buttons, Texte, Seiten | Bibliotheksverwalter |
| **TFT_eSPI** (Bodmer) | Ansteuerung des Displays | Bibliotheksverwalter |
| **XPT2046_Touchscreen** (Paul Stoffregen) | Auslesen des Touchscreens | Bibliotheksverwalter. **Nicht** `XPT2046_Touchscreen_TT` nehmen, das ist eine andere Bibliothek. |

---

## 4. Einrichtung Schritt für Schritt

### Schritt 1: Board einrichten

1. Arduino IDE öffnen.
2. **Werkzeuge → Board → Boardverwalter**, nach `esp32` suchen und **esp32 von Espressif** installieren.
3. Als Board **ESP32 Dev Module** auswählen.

### Schritt 2: Bibliotheken installieren

**Werkzeuge → Bibliotheken verwalten**, dann nacheinander installieren:

- `lvgl` (eine Version 9.x wählen)
- `TFT_eSPI`
- `XPT2046_Touchscreen`

### Schritt 3: TFT_eSPI konfigurieren

TFT_eSPI muss wissen, an welchen Pins das Display hängt. Diese Einstellungen stehen in einer Datei **im Ordner der Bibliothek**, nicht im Projekt.

1. Die Datei `Lernhelper_CYD/User_Setup.h` aus diesem Projekt kopieren.
2. Damit die Datei `Arduino/libraries/TFT_eSPI/User_Setup.h` **ersetzen**.

> Nach jedem Update von TFT_eSPI muss die Datei erneut kopiert werden, weil das Update sie überschreibt.

### Schritt 4: LVGL konfigurieren

1. Die fertige Datei [`Gemeinsam/lv_conf.h`](../Gemeinsam/lv_conf.h) aus diesem Projekt kopieren.
2. In den Ordner `libraries` deines Sketchbooks einfügen, **neben** den Ordner `lvgl`, nicht darin:

```
Arduino/libraries/
├── lvgl/
└── lv_conf.h      ← hierhin
```

Mehr ist nicht nötig. Die Datei enthält nur die Einstellungen, die vom Standard abweichen: Speichergröße und die Schriften 14, 20, 28 und 40. Alles andere setzt LVGL automatisch. Sie funktioniert für **beide** Projekte und für alle LVGL-Versionen 9.x (getestet mit 9.2 und 9.6).

> **Lieber die große Vorlage?** Dann `Arduino/libraries/lvgl/lv_conf_template.h` als `lv_conf.h` neben den `lvgl`-Ordner kopieren, ganz oben `#if 0` in `#if 1` ändern und `LV_FONT_MONTSERRAT_20`, `_28` und `_40` auf `1` setzen.

### Schritt 5: Hochladen

1. `Lernhelper_CYD/Lernhelper_CYD.ino` öffnen. Die anderen Dateien erscheinen automatisch als Tabs.
2. Board per USB anschließen und den richtigen Port wählen.
3. Hochladen.
4. **Seriellen Monitor** mit **115200 Baud** öffnen und die Startmeldungen prüfen.

---

## 5. Aufbau des Codes

```
CYD_2.8_Zoll/
├── DOKUMENTATION.md          ← diese Datei
├── bilder/                   ← Screenshots der Seiten
└── Lernhelper_CYD/           ← der Arduino-Sketch
    ├── Lernhelper_CYD.ino    ← Hardware: Display, Touch, LVGL-Start, loop()
    ├── screens.h           ← gemeinsame Konstanten und Funktionsliste
    ├── menu.cpp            ← Hauptmenü und Hilfsfunktionen
    ├── spanisch.cpp        ← Spanisch: Untermenü, Vokabeln, Sätze, Grammatik
    ├── elektrotechnik.cpp  ← Seite "Elektrotechnik"
    ├── einstellungen.cpp   ← Einstellungen: Lernen, Gerät, Kalibrieren, Info
    ├── lernfont_14.c       ← eigene Schrift 14 px mit ä ö ü ß á é ñ ¿ ¡ Ω
    ├── lernfont_20.c       ← dieselbe Schrift in 20 px
    └── User_Setup.h        ← Vorlage für TFT_eSPI (wird kopiert, siehe Schritt 3)
```

### Aufgaben der Dateien

| Datei | Aufgabe |
|---|---|
| `Lernhelper_CYD.ino` | Kennt die **Hardware**: Pins, Display-Ausgabe (`display_flush`), Touch-Abfrage (`touch_read`), Kalibrierung, `setup()` und `loop()`. |
| `screens.h` | **Gemeinsame Werte** für alle Seiten: Bildschirmgröße (`SCREEN_W`, `SCREEN_H`), Farben und die Liste aller Seitenfunktionen. |
| `menu.cpp` | **Hauptmenü** und Bausteine, die jede Seite nutzt: `create_page()`, `create_button()`, `show_screen()`. |
| `spanisch.cpp` | Untermenü, Listen für Vokabeln, Sätze und Grammatik, Karteikarten- und Grammatik-Seite. |
| `lernfont_14.c`, `lernfont_20.c` | Eigene Schriften. Sie werden automatisch mitkompiliert, man muss nichts installieren. |
| `elektrotechnik.cpp` | Bauteilliste, Zeichnen der Schaltzeichen und Bauteil-Seite. |
| `einstellungen.cpp` | Einstellungs-Seiten und die Standardwerte aller Einstellungen. Gespeichert wird über `hw_einstellungen_speichern()` in der `.ino`. |

**Grundidee:** Nur die `.ino`-Datei weiß, welches Display verbaut ist. Alle Seiten benutzen ausschließlich LVGL. Deshalb sehen die Seiten im Waveshare-Projekt fast genauso aus, nur Größen und Schriften sind angepasst.

---

## 6. Wie das Programm funktioniert

### Ablauf beim Start (`setup()`)

```
Serial starten
     ↓
Display starten (TFT_eSPI), Querformat, Hintergrundlicht an
     ↓
Touch starten (eigener SPI-Bus)
     ↓
LVGL starten
     ↓
Zeitquelle für LVGL setzen (millis)
     ↓
Display bei LVGL anmelden (Buffer + display_flush)
     ↓
Touch bei LVGL anmelden (touch_read)
     ↓
Hauptmenü anzeigen (show_menu)
```

### Dauerschleife (`loop()`)

`loop()` ruft immer wieder `lv_timer_handler()` auf. Darin erledigt LVGL alles:

- Touch abfragen
- Klicks auf Buttons erkennen und die passende Funktion aufrufen
- geänderte Bereiche neu zeichnen

### Wie ein Bild auf den Bildschirm kommt

```
LVGL zeichnet einen Streifen    →   display_flush()   →   TFT_eSPI schickt die
in den Buffer (320 × 24 Pixel)      wird aufgerufen       Pixel per SPI ans Display
```

- Der **Buffer** ist ein Zwischenspeicher. Er ist kleiner als der Bildschirm (1/10 davon), deshalb zeichnet LVGL den Bildschirm in mehreren Streifen.
- `lv_display_flush_ready()` am Ende von `display_flush()` sagt LVGL: „Fertig, der Buffer ist wieder frei.“

### Wie ein Antippen erkannt wird

```
Finger drückt   →   XPT2046 liefert Rohwerte   →   touch_read() rechnet   →   LVGL findet den
aufs Display        (ca. 0 bis 4095)               in Pixel um               Button an der Stelle
```

Ein resistiver Touch liefert keine Pixel, sondern Messwerte. Diese werden mit `map()` und den Kalibrierwerten (`einstellungen.touch_x_min` usw., eingemessen unter **Einstellungen → Gerät → Touch kalibrieren**) in Bildschirmkoordinaten umgerechnet.

### Wie ein Seitenwechsel funktioniert

1. Ein Button wird angetippt, z. B. „SPANISCH“.
2. LVGL ruft die zugehörige Funktion auf, z. B. `spanisch_clicked()`.
3. Diese ruft `show_spanisch()` auf, das eine **neue Seite** baut.
4. `show_screen()` zeigt die neue Seite an und **löscht die alte**, damit der Speicher nicht vollläuft.

---

## 7. Die Seiten

Die Bilder wurden auf dem PC mit genau diesem Code und LVGL 9.2 gerendert. Auf dem echten Display sehen sie gleich aus, nur kleiner.

### Hauptmenü

![Hauptmenü](bilder/1_menu.png)

```
+--------------------------------+
|        MEIN LERNGERÄT          |
|  +-----------+ +-----------+   |
|  | SPANISCH  | | ELEKTRO-  |   |
|  |           | | TECHNIK   |   |
|  +-----------+ +-----------+   |
|      +------------------+      |
|      |  EINSTELLUNGEN   |      |
|      +------------------+      |
+--------------------------------+
```

„Einstellungen“ öffnet das Einstellungs-Menü, siehe unten.

### Spanisch: Untermenü

![Spanisch-Menü](bilder/2_spanisch.png)

```
+--------------------------------+
| <          SPANISCH            |
|   +------------------------+   |
|   |    VOKABELN (310)      |   |
|   |    SÄTZE (44)          |   |
|   |    GRAMMATIK (17)      |   |
|   +------------------------+   |
+--------------------------------+
```

Die Zahlen in Klammern zählt der Code selbst. `<` führt ins Hauptmenü, auf den Unterseiten führt `<` zurück in dieses Menü.

### Vokabeln und Sätze: Karteikarten

![Satz aufgedeckt](bilder/3_spanisch_aufgedeckt.png)

```
+--------------------------------+
| <           SÄTZE              |
|  +--------------------------+  |
|  |      ¿Cómo estás?        |  |
|  |    Wie geht es dir?      |  |
|  +--------------------------+  |
| [< Zurück]  1 / 44  [Weiter >] |
+--------------------------------+
```

- **Karte antippen:** zeigt die deutsche Übersetzung (gelb).
- **Weiter / Zurück:** nächste bzw. vorherige Karte. Nach der letzten geht es von vorne los.
- Sätze dürfen auf der Karte **höchstens 2 Zeilen** lang sein.
- Vokabeln und Sätze merken sich **getrennt**, bei welcher Karte man war.

### Grammatik

![Grammatik](bilder/7_grammatik.png)

```
+--------------------------------+
| <          GRAMMATIK           |
|  ser = sein (dauerhaft)        |
|  yo soy = ich bin              |
|  tú eres = du bist             |
|  ...                           |
| [< Zurück]  2 / 17  [Weiter >] |
+--------------------------------+
```

Themen: Artikel, ser, estar, ser oder estar, tener, ir, Verben auf -ar/-er/-ir, Plural, Adjektive, Verneinung, Fragen, gustar, Possessivbegleiter, hay, Uhrzeit. Jedes Thema darf **höchstens 6 Zeilen** haben.

### Elektrotechnik: Bauteilkarten

![Widerstand](bilder/5_elektro_widerstand.png) ![Kondensator](bilder/6_elektro_kondensator.png)

```
+--------------------------------+
| <       ELEKTROTECHNIK         |
|  Widerstand         ──[▭]──    |
|  Formelzeichen: R              |
|  Einheit: Ohm (Ω)              |
|  U = R * I                     |
|  Begrenzt den Strom ...        |
| [< Zurück]  1 / 14  [Weiter >] |
+--------------------------------+
```

- Das Schaltzeichen (nach DIN EN 60617) wird mit Linien gezeichnet, nicht als Bild geladen.
- Vorhandene Bauteile (28):

  | Gruppe | Bauteile |
  |---|---|
  | Widerstände | Widerstand, Potentiometer, NTC (Heißleiter), PTC (Kaltleiter), LDR (Fotowiderstand) |
  | Kondensatoren und Spulen | Kondensator, Elko, Spule |
  | Dioden | Diode, Z-Diode, Freilaufdiode, LED |
  | Transistoren | NPN-Transistor, PNP-Transistor |
  | Quellen und Verbraucher | Lampe, Batterie, AC-Quelle, Motor, Generator, Transformator, Lautsprecher |
  | Schalten und Schützen | Schalter, Taster, Relais, Sicherung |
  | Messen und Bezug | Voltmeter, Amperemeter, Masse / Erde |
- Jede Erklärung darf höchstens **3 Zeilen** lang sein, sonst überlappt sie die Buttons.
- Der **Name** darf höchstens etwa **13 Zeichen** lang sein, sonst ragt er ins Schaltzeichen. Deshalb heißt die Wechselspannungsquelle „AC-Quelle“.

### Einstellungen

![Einstellungen](bilder/8_einstellungen.png) ![Lernen](bilder/9_einstellungen_lernen.png)

![Gerät](bilder/10_einstellungen_geraet.png) ![Kalibrieren](bilder/11_kalibrieren.png)

| Bereich | Einstellung | Was sie macht |
|---|---|---|
| **Lernen** | Zuerst Deutsch zeigen | Karte zeigt das Deutsche, aufgedeckt wird das Spanische. Gilt für Vokabeln und Sätze. |
| | Zufällige Reihenfolge | Karten werden gemischt. Nach jedem Neustart anders. |
| | Fortschritt zurücksetzen | Alle Bereiche beginnen wieder bei Karte 1 (und werden neu gemischt). |
| **Gerät** | Helligkeit | Hintergrundlicht 10 bis 100 % (PWM an Pin 21). |
| | Bildschirm aus | Nach 1, 2, 5 oder 10 Minuten ohne Berührung wird das Licht abgeschaltet. Antippen weckt es wieder, ohne dabei einen Button auszulösen. |
| | Button-Farbe | Rot, Blau, Grün, Orange, Lila oder Grau. |
| | Touch kalibrieren | Zwei Kreuze antippen, das Gerät rechnet die Kalibrierung selbst aus. Funktioniert auch, wenn der Touch gerade völlig daneben liegt. |
| | Info | Anzahl der Inhalte, freier Speicher, LVGL-Version. |

**Gespeichert** wird jede Änderung sofort im Flash des ESP32 (Bibliothek `Preferences`, ist eingebaut). Die Einstellungen bleiben also nach dem Ausschalten erhalten. Wird die Struktur `Einstellungen` in `screens.h` geändert, muss `EINSTELLUNGEN_VERSION` erhöht werden. Dann werden alte gespeicherte Werte verworfen und die Standardwerte aus `einstellungen.cpp` genommen.

---

## 8. Neue Inhalte hinzufügen

### Neue Vokabel oder neuer Satz

In `spanisch.cpp` eine Zeile in `VOKABELN[]` oder `SAETZE[]` ergänzen:

```cpp
    { "el agua",  "das Wasser" },
    { "¿Dónde vives?",  "Wo wohnst du?" },
```

Akzente, ñ, ¿ ¡ und Umlaute sind erlaubt. Die Anzahl wird automatisch berechnet.

### Neues Grammatik-Thema

In `GRAMMATIK[]` einen Eintrag ergänzen. `\n` beginnt eine neue Zeile, höchstens 6 Zeilen:

```cpp
    {
        "querer = wollen",
        "yo quiero = ich will\n"
        "tú quieres = du willst\n"
        "él / ella quiere = er / sie will\n"
        "nosotros queremos = wir wollen\n"
        "vosotros queréis = ihr wollt\n"
        "ellos / ellas quieren = sie wollen"
    },
```

### Neues Bauteil mit vorhandenem Schaltzeichen

In `elektrotechnik.cpp` einen Eintrag in `BAUTEILE[]` ergänzen:

```cpp
{
    "Lastwiderstand",       // Name
    Symbol::Widerstand,     // Schaltzeichen
    "R",                    // Formelzeichen
    "Ohm",                  // Einheit
    "Wandelt Energie in Waerme um.",   // Erklärung
    "P = U * I"             // Formel
},
```

### Neues Bauteil mit neuem Schaltzeichen

Beispiel Diode:

1. In `enum class Symbol` einen neuen Wert eintragen: `Diode`.
2. Die Punkte der Linien als `static const lv_point_precise_t` anlegen. Die Zeichenfläche ist 120 × 60 Pixel groß, die Leitung liegt bei y = 30.
3. In `draw_symbol()` einen neuen `case Symbol::Diode:` mit den `add_line()`-Aufrufen ergänzen.
4. Das Bauteil in `BAUTEILE[]` eintragen.

### Neue Seite

1. Neue Datei anlegen, z. B. `mathe.cpp`, mit einer Funktion `void show_mathe()`. Als Vorlage eignet sich `spanisch.cpp`.
2. Die Funktion in `screens.h` eintragen.
3. In `menu.cpp` einen Button mit Callback ergänzen, der `show_mathe()` aufruft.

---

## 9. Wichtige Entscheidungen und Stolperfallen

### Eigene Schrift für Umlaute und Akzente

Die in LVGL eingebauten Schriften enthalten nur A–Z. Für **ä ö ü ß**, **á é í ó ú ñ ¿ ¡** und **Ω µ °** gibt es deshalb eigene Schriften: `lernfont_14.c` und `lernfont_20.c`.

- Sie sind aus derselben Schrift (Montserrat) erzeugt wie die LVGL-Schriften, sehen also gleich aus.
- Sie enthalten alle Zeichen von Latin-1 (westeuropäische Sprachen), Ω und die Pfeile für die Buttons.
- In `screens.h` heißen sie `FONT_NORMAL` (14 px) und `FONT_GROSS` (20 px).
- Erzeugt mit [lv_font_conv](https://github.com/lvgl/lv_font_conv). Die genauen Einstellungen stehen oben in den Dateien.

Die Zeilen der eigenen Schrift sind 2 Pixel höher als bei der eingebauten (18 statt 16 px), weil Großbuchstaben mit Akzent wie „Á“ Platz brauchen. Deshalb gelten die Grenzen „3 Zeilen“ (Elektrotechnik) und „6 Zeilen“ (Grammatik).

**Nicht enthalten** sind z. B. „–“ (langer Strich), „→“ und „·“. Dafür im Text `-`, `->` und `*` verwenden.

### LVGL braucht eine Zeitquelle

```cpp
lv_tick_set_cb([]() -> uint32_t { return millis(); });
```

Ohne diese Zeile weiß LVGL nicht, wie viel Zeit vergeht. Dann funktionieren Touch, Timer und Neuzeichnen nicht, und der Bildschirm bleibt oft leer. Diese Zeile fehlte in der allerersten Version des Codes.

### Der Buffer ist ein Byte-Array

In LVGL 9 ist `lv_color_t` immer 3 Byte groß, auch wenn das Display nur 2 Byte pro Pixel nutzt. Deshalb wird der Buffer als `uint8_t`-Array mit **2 Byte pro Pixel** angelegt und nicht als `lv_color_t`-Array.

### Bytes tauschen beim Senden

LVGL speichert Farben im Little-Endian-Format, der ILI9341 erwartet Big-Endian. Deshalb steht in `display_flush()`:

```cpp
tft.pushColors((uint16_t *)px_map, w * h, true);   // true = Bytes tauschen
```

Falls die Farben „verrauscht“ oder falsch aussehen, ist das die erste Stelle zum Prüfen.

### Alte Seiten werden verzögert gelöscht

`show_screen()` löscht die alte Seite mit `lv_obj_delete_async()` statt sofort. Der Grund: Der Seitenwechsel passiert innerhalb des Klick-Callbacks eines Buttons, der **auf der alten Seite** liegt. Sofortiges Löschen würde den Button entfernen, während LVGL ihn noch verarbeitet.

### Schaltzeichen-Punkte müssen `static` sein

`lv_line_set_points()` speichert nur einen Zeiger auf die Punkte, keine Kopie. Deshalb müssen die Punkt-Arrays dauerhaft im Speicher bleiben, also `static`.

### Button-Farbe an einer Stelle

Alle Buttons bekommen ihre Farbe in `create_button()` aus der Konstante `COLOR_BUTTON` in `screens.h`, zurzeit Rot (`0xE53935`). Wer die Farbe ändern will, ändert nur diese eine Zeile. Die Vokabelkarte hat ihre eigene Farbe `COLOR_CARD`.

### Jeder Button hat seine eigene Funktion

Jeder Button bekommt beim Erstellen seine eigene Callback-Funktion mitgegeben, z. B. `spanisch_clicked` oder `next_clicked`. So bleibt jede Funktion kurz und eindeutig.

---

## 10. Fehlersuche

| Problem | Mögliche Ursache und Lösung |
|---|---|
| Bildschirm bleibt **weiß oder schwarz** | `User_Setup.h` nicht in den TFT_eSPI-Ordner kopiert. Beim Board mit **zwei USB-Buchsen** in `User_Setup.h` `ST7789_DRIVER` statt `ILI9341_2_DRIVER` aktivieren. |
| **Farben invertiert** (Hintergrund weiß statt dunkel, Schrift schwarz, rote Buttons türkis) | In `Lernhelper_CYD.ino` `DISPLAY_INVERTIEREN` umstellen (`true` ↔ `false`). Ab Werk steht es auf `true`, weil das CYD, mit dem getestet wurde, invertiert. |
| **Rot und Blau vertauscht** | In `User_Setup.h` `#define TFT_RGB_ORDER TFT_BGR` aktivieren. |
| **Touch trifft daneben** | **Einstellungen → Gerät → Touch kalibrieren** und die zwei Kreuze antippen. Kommt man wegen des Touchs nicht bis dorthin: Die Standardwerte stehen oben in `einstellungen.cpp` (`touch_x_min` usw.). |
| **Touch gespiegelt** (links ↔ rechts oder oben ↔ unten) | Ebenfalls **Touch kalibrieren**, das erkennt gespiegelte Achsen automatisch. |
| **Touch reagiert gar nicht** | Fester drücken, der Touch ist resistiv. Mit `TOUCH_DEBUG = true` prüfen, ob überhaupt Werte kommen. |
| **Absturz direkt beim Start** (Neustart-Schleife) | TFT_eSPI hat mit manchen Versionen des esp32-Boardpakets 3.x Probleme. Version **2.0.17** installieren. |
| `lv_font_montserrat_20` **nicht gefunden** | Die `lv_conf.h` aus `Gemeinsam/` verwenden, oder in deiner `lv_conf.h` `LV_FONT_MONTSERRAT_20` auf `1` setzen. |
| `XPT2046_Touchscreen.h`, `TFT_eSPI.h` oder `lvgl.h` **nicht gefunden** | Bibliothek nicht installiert, oder sie liegt nicht im `libraries`-Ordner des aktuellen Sketchbook-Speicherorts (**Datei → Einstellungen**). Bei der Touch-Bibliothek genau **XPT2046_Touchscreen von Paul Stoffregen** nehmen. `XPT2046_Touchscreen_TT` passt nicht, weil ihre Datei anders heißt. Findet der Bibliotheksverwalter das Original nicht: auf [github.com/PaulStoffregen/XPT2046_Touchscreen](https://github.com/PaulStoffregen/XPT2046_Touchscreen) unter **Code → Download ZIP** herunterladen und mit **Sketch → Bibliothek einbinden → .ZIP-Bibliothek hinzufügen** installieren. |
| `lv_conf.h` **nicht gefunden** | Die Datei muss in `Arduino/libraries/` liegen, **neben** dem Ordner `lvgl`. Am einfachsten `Gemeinsam/lv_conf.h` dorthin kopieren. Bei neueren LVGL-Versionen steht in der Fehlermeldung `../../../../lv_conf.h`, gemeint ist derselbe Ort. |
| Warnung **„deprecated“** bei `lv_obj_add_flag` oder `lv_obj_remove_flag` | Harmlos. Ab LVGL 9.6 gibt es dafür neue Funktionen. Die alten funktionieren weiter und werden absichtlich verwendet, damit der Code auch mit älteren 9.x-Versionen läuft. |
| **Kästchen statt Buchstaben** | Zeichen, das nicht in der eigenen Schrift ist, z. B. „–“ oder „→“. Siehe [Kapitel 9](#eigene-schrift-für-umlaute-und-akzente). |

---

## 11. Späterer Umstieg auf das Waveshare-Display

Für das Waveshare ESP32-S3-Touch-LCD-4.3 gibt es ein **fertiges eigenes Projekt** im Ordner [`../Waveshare_4.3_Zoll/`](../Waveshare_4.3_Zoll/), mit eigener Dokumentation.

Was sich gegenüber dem CYD unterscheidet:

| | CYD (dieser Ordner) | Waveshare |
|---|---|---|
| Display-Bibliothek | TFT_eSPI + XPT2046_Touchscreen | ESP32_Display_Panel |
| Pins einstellen | `User_Setup.h` in den Bibliotheksordner kopieren | Board-Auswahl in `esp_panel_board_supported_conf.h`, liegt im Sketch-Ordner |
| Touch-Kalibrierung | nötig | entfällt |
| Bytes tauschen in `display_flush()` | ja | nein |
| Seiten (`menu.cpp` usw.) | 320 × 240 | gleicher Aufbau, für 800 × 480 vergrößert |
| LVGL und `lv_conf.h` | dieselben | dieselben |

### Hinweis aus der ersten Code-Version

Die allererste Version des Codes war für das Waveshare-Board geschrieben. Darin waren einige Funktionen der Display-Bibliothek geraten, z. B. `getTouchPoint()`. Diese gibt es in der echten Bibliothek nicht. Das neue Waveshare-Projekt verwendet die echten Funktionen der Bibliothek.

---

## 12. Ideen für später

- [x] Eigene Schrift mit Umlauten und spanischen Zeichen (ä ö ü ß ñ á ¿ Ω)
- [ ] Vokabeln mit Akzenten ergänzen, die bisher fehlen (adiós, el niño, el café …)
- [ ] Mehr Vokabeln, sortiert nach Themen (Tiere, Essen, Farben …)
- [x] Mehr Bauteile: Diode, LED, Spule, Transistor, Batterie u. a.
- [x] Weitere Bauteile: Relais, Lautsprecher, Masse/Erde, Z-Diode, PNP-Transistor, Freilaufdiode u. a.
- [ ] Noch mehr Bauteile: Thyristor, MOSFET, Optokoppler, Quarz, Spannungsregler
- [ ] Quiz-Modus: Bauteil oder Vokabel erkennen, mit mehreren Antworten zur Auswahl
- [ ] Lernfortschritt merken („gewusst“ / „nicht gewusst“), im Flash-Speicher wie die Einstellungen
- [ ] Vokabeln von der **SD-Karte** laden statt im Code
- [x] Einstellungsseite: Helligkeit, Touch-Kalibrierung per Antippen
- [ ] RGB-LED als Feedback: grün für richtig, rot für falsch

---

## 13. Verlauf

| Schritt | Was passiert ist |
|---|---|
| 1 | Erste Code-Version für das Waveshare 4,3" geprüft. Gefunden: fehlende LVGL-Zeitquelle, falscher Buffer-Typ, geratene Touch-Funktion, alle Buttons mit gleicher Reaktion. |
| 2 | Board gewechselt auf das **ESP32-2432S028R** (CYD). Code auf TFT_eSPI und XPT2046 umgestellt, Layout auf 320 × 240 angepasst, `User_Setup.h` und Einrichtungsanleitung erstellt. |
| 3 | Code in mehrere Dateien aufgeteilt. Beispielseiten für **Spanisch** (Vokabelkarten) und **Elektrotechnik** (Bauteilkarten mit Schaltzeichen) hinzugefügt. Gegen die LVGL-9.2-Header ohne Fehler und Warnungen kompiliert. |
| 4 | Größenvergleich der Displays in cm ergänzt, diese Dokumentation erstellt. |
| 5 | Projekt in den Ordner `CYD_2.8_Zoll/` verschoben, Sketch in `Lernhelper_CYD` umbenannt. Eigenes Projekt für das **Waveshare 4,3"** im Ordner `Waveshare_4.3_Zoll/` angelegt. Alle Seiten auf dem PC mit LVGL gerendert und die Screenshots geprüft (siehe [7. Die Seiten](#7-die-seiten)). |
| 6 | Zurueck-Button bei Spanisch und Elektrotechnik, alle Buttons rot (`COLOR_BUTTON`), Hinweis zur Touch-Bibliothek `XPT2046_Touchscreen` vs. `_TT`. |
| 7 | 310 Vokabeln in 17 Themen eingetragen (ohne Akzente, ñ und Umlaute). Blättern in beide Richtungen in der Simulation geprüft. |
| 8 | Auf dem echten CYD getestet: Farben waren invertiert. Schalter `DISPLAY_INVERTIEREN` in `Lernhelper_CYD.ino` ergänzt. |
| 9 | 12 neue Bauteile mit Schaltzeichen und Erklärung, Seite umgeordnet (Formel über der Erklärung, bis zu 3 Zeilen Text). |
| 10 | Spanisch-Untermenü mit Vokabeln, 44 Sätzen und 17 Grammatik-Themen. Eigene Schrift mit Umlauten, spanischen Zeichen und Ω. Elektrotechnik-Texte mit echten Umlauten. |
| 11 | Einstellungen mit Untermenü Lernen (Abfragerichtung, Mischen, Zurücksetzen) und Gerät (Helligkeit, Timeout, Button-Farbe, Touch kalibrieren, Info). Speichern im Flash. Schrift um Pfeil-Symbole für Auswahllisten ergänzt. |
| 12 | 14 weitere Bauteile (u. a. Freilaufdiode, Z-Diode, Relais, PNP, NTC/PTC/LDR, Trafo), jetzt 28. Neue Zeichenhilfen für gestrichelte Linien, Beschriftungen und Sinuskurve. Namen, Formeln und Erklärungen ausgemessen. |

**Noch offen:** Der Code ist noch nicht auf dem echten Board getestet. Die Oberfläche läuft in der PC-Simulation. Display- und Touch-Ansteuerung konnten aber nur mit Platzhaltern geprüft werden.
