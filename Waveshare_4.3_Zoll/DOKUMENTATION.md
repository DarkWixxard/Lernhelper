# Lernhelper – Dokumentation: Waveshare 4,3"

Ein selbstgebautes Lerngerät mit Touch-Display für **Spanisch** und **Elektrotechnik**.

> Diese Dokumentation gilt für das **Waveshare ESP32-S3-Touch-LCD-4.3**.
> Für das CYD 2,8" gibt es eine eigene: [../CYD_2.8_Zoll/DOKUMENTATION.md](../CYD_2.8_Zoll/DOKUMENTATION.md)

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
11. [Unterschiede zum CYD-Projekt](#11-unterschiede-zum-cyd-projekt)
12. [Ideen für später](#12-ideen-für-später)
13. [Verlauf](#13-verlauf)

---

## 1. Überblick

Das Gerät startet mit einem Hauptmenü und drei Bereichen:

| Bereich | Inhalt | Stand |
|---|---|---|
| **Spanisch** | Vokabel-Karteikarten zum Aufdecken | Beispiel mit 6 Vokabeln |
| **Elektrotechnik** | Bauteilkarten mit Schaltzeichen, Einheit und Formel | Beispiel mit 2 Bauteilen |
| **Einstellungen** | – | noch leer |

Die Oberfläche wird mit **LVGL 9** gebaut, einer Grafikbibliothek für Mikrocontroller. Programmiert wird in **C++** mit der **Arduino IDE**.

Inhalt und Aufbau sind dieselben wie im CYD-Projekt. Nur Größen und Schriften sind an das größere Display angepasst.

---

## 2. Hardware

### Board: Waveshare ESP32-S3-Touch-LCD-4.3

| Eigenschaft | Wert |
|---|---|
| Chip | ESP32-S3, **8 MB oder 16 MB Flash** (je nach Lieferung, siehe [Schritt 5](#schritt-5-einstellungen-in-der-arduino-ide)), **8 MB PSRAM** |
| Display | 4,3 Zoll, Controller ST7262, **RGB-Schnittstelle** (16 Datenleitungen) |
| Auflösung | 800 × 480 Pixel (Querformat) |
| Touch | **kapazitiv** (wie beim Handy), Controller GT911, bis zu 5 Finger |
| IO-Erweiterung | CH422G: steuert Hintergrundlicht, Touch-Reset und SD-Karte |
| Extras | microSD-Slot, CAN, RS485, I2C, WLAN, Bluetooth |
| Größe ganzes Board | **10,6 × 6,8 cm** |
| Sichtbare Bildfläche | ca. **9,4 × 5,6 cm** (etwas größer als eine Bankkarte) |

#### Pinbelegung

Die Pins müssen **nicht** von Hand eingetragen werden. Die Bibliothek ESP32_Display_Panel kennt das Board und bringt die komplette Konfiguration mit: Pins, Display-Timing, Touch und Hintergrundlicht. Im Projekt wird nur ausgewählt, **welches** Board verwendet wird (siehe [Schritt 4](#schritt-4-board-auswahl-prüfen)).

#### Variante „4.3B“

Waveshare verkauft auch ein **ESP32-S3-Touch-LCD-4.3B**. Es hat dieselbe Bildgröße, aber andere Pins. Der Name steht auf der Platine und auf der Rechnung. Für das B-Modell ist eine Zeile in der Board-Auswahl anders, siehe [Schritt 4](#schritt-4-board-auswahl-prüfen).

### Größenvergleich

| | CYD 2,8" | **Waveshare 4,3"** | Waveshare 7" |
|---|---|---|---|
| Sichtbares Bild | 5,7 × 4,3 cm | **9,4 × 5,6 cm** | ca. 15 × 9 cm |
| Bildfläche | ca. 24 cm² | **ca. 53 cm²** | ca. 135 cm² |
| Pixel | 320 × 240 | **800 × 480** | 800 × 480 bzw. 1024 × 600 |
| Zum Vorstellen | Streichholzschachtel | **Bankkarte** | Smartphone quer |

> **Zoll in cm umrechnen:** Die Zollangabe ist die **Bilddiagonale**. 1 Zoll = 2,54 cm, also 4,3" = 10,9 cm Diagonale. Breite und Höhe ergeben sich aus dem Seitenverhältnis 5 : 3.

---

## 3. Software und Bibliotheken

| Was | Wofür | Version |
|---|---|---|
| Arduino IDE | Programm schreiben und hochladen | 2.x |
| Boardpaket **esp32** (Espressif) | Unterstützung für ESP32-S3 | **mindestens 3.1.0** |
| **lvgl** | Grafikoberfläche: Buttons, Texte, Seiten | **9.x** |
| **ESP32_Display_Panel** (Espressif) | Display, Touch und Hintergrundlicht des Boards | 1.x |
| ESP32_IO_Expander | Ansteuerung des CH422G | wird automatisch mitinstalliert |
| esp-lib-utils | Hilfsfunktionen der Display-Bibliothek | wird automatisch mitinstalliert |

---

## 4. Einrichtung Schritt für Schritt

### Schritt 1: Board einrichten

1. Arduino IDE öffnen.
2. **Werkzeuge → Board → Boardverwalter**, nach `esp32` suchen und **esp32 von Espressif** installieren, **Version 3.1.0 oder neuer**.

### Schritt 2: Bibliotheken installieren

**Werkzeuge → Bibliotheken verwalten**, dann installieren:

- `lvgl`: eine Version **9.x** wählen
- `ESP32_Display_Panel`: Wenn die IDE fragt, ob die Abhängigkeiten mitinstalliert werden sollen, **„Alle installieren“** wählen.

### Schritt 3: LVGL konfigurieren

1. Die fertige Datei [`Gemeinsam/lv_conf.h`](../Gemeinsam/lv_conf.h) aus diesem Projekt kopieren.
2. In den Ordner `libraries` deines Sketchbooks einfügen, **neben** den Ordner `lvgl`, nicht darin:

```
Arduino/libraries/
├── lvgl/
└── lv_conf.h      ← hierhin
```

Mehr ist nicht nötig. Die Datei enthält nur die Einstellungen, die vom Standard abweichen: Speichergröße und die Schriften 14, 20, 28 und 40. Alles andere setzt LVGL automatisch. Sie funktioniert für **beide** Projekte und für alle LVGL-Versionen 9.x (getestet mit 9.2 und 9.6).

> **Lieber die große Vorlage?** Dann `Arduino/libraries/lvgl/lv_conf_template.h` als `lv_conf.h` neben den `lvgl`-Ordner kopieren, ganz oben `#if 0` in `#if 1` ändern und `LV_FONT_MONTSERRAT_20`, `_28` und `_40` auf `1` setzen.

### Schritt 4: Board-Auswahl prüfen

Im Sketch-Ordner liegt `esp_panel_board_supported_conf.h`. Die Bibliothek findet die Datei dort automatisch, sie muss **nicht** kopiert werden.

Darin ist das Board schon ausgewählt:

```c
#define ESP_PANEL_BOARD_DEFAULT_USE_SUPPORTED       (1)
...
#define BOARD_WAVESHARE_ESP32_S3_TOUCH_LCD_4_3
// #define BOARD_WAVESHARE_ESP32_S3_TOUCH_LCD_4_3_B
```

**Nur beim B-Modell:** die erste `BOARD_...`-Zeile mit `//` auskommentieren und bei der zweiten das `//` entfernen.

### Schritt 5: Einstellungen in der Arduino IDE

**Board:** Das Boardpaket esp32 hat einen eigenen Eintrag für dieses Display:
**Werkzeuge → Board → esp32 → Waveshare ESP32-S3-Touch-LCD-4.3** (beim B-Modell „…-4.3B“). Im Board-Fenster nach „waveshare“ suchen.

Dann unter **Werkzeuge**:

| Einstellung | Wert |
|---|---|
| Flash Size | **8MB (64Mb)** (bei einem 16-MB-Board: 16MB) |
| Partition Scheme | **Huge APP (3MB No OTA/1MB SPIFFS)**, passt auf 8 und 16 MB |
| PSRAM | **Enabled** (bei diesem Eintrag automatisch OPI) |
| USB CDC On Boot | **Enabled**, wenn das Kabel an der Buchse „USB“ steckt. **Disabled** bei der Buchse „UART“. |

**Kein Waveshare-Eintrag in der Liste?** Dann ist das Boardpaket zu alt. Aktualisieren oder **ESP32S3 Dev Module** nehmen mit Flash Size **8MB**, Partition Scheme **8M with spiffs (3MB APP/1.5MB SPIFFS)** und PSRAM **OPI PSRAM**.

**Nie** ein Partition Scheme mit „16M“ wählen, wenn das Board 8 MB hat. Dann startet es ständig neu (siehe unten).

> **Wie viel Flash hat mein Board?** Waveshare liefert das Board mit 8 MB oder 16 MB Flash aus. Beim Hochladen steht im Ausgabefenster eine Zeile wie `Detected flash size: 8MB`.
> Stimmt die Einstellung nicht, startet das Board ständig neu und der serielle Monitor zeigt:
> `partition ... exceeds flash chip size 0x800000` und `load partition table error!`
> Dann **Flash Size** und **Partition Scheme** wie oben anpassen, einmalig **Erase All Flash Before Sketch Upload** auf **Enabled** stellen und neu hochladen.

### Schritt 6: Hochladen

1. `Lernhelper_Waveshare/Lernhelper_Waveshare.ino` öffnen. Die anderen Dateien erscheinen automatisch als Tabs.
2. Board per USB anschließen und den richtigen Port wählen.
3. Hochladen. Das erste Kompilieren dauert einige Minuten.
4. **Seriellen Monitor** mit **115200 Baud** öffnen und die Startmeldungen prüfen.

---

## 5. Aufbau des Codes

```
Waveshare_4.3_Zoll/
├── DOKUMENTATION.md                       ← diese Datei
├── bilder/                                ← Screenshots der Seiten
└── Lernhelper_Waveshare/                  ← der Arduino-Sketch
    ├── Lernhelper_Waveshare.ino           ← Hardware: Board, Display, Touch, LVGL-Start, loop()
    ├── esp_panel_board_supported_conf.h   ← Board-Auswahl für die Display-Bibliothek
    ├── screens.h                          ← gemeinsame Konstanten, Schriften, Funktionsliste
    ├── menu.cpp                           ← Hauptmenü und Hilfsfunktionen
    ├── spanisch.cpp                       ← Seite "Spanisch"
    └── elektrotechnik.cpp                 ← Seite "Elektrotechnik"
```

### Aufgaben der Dateien

| Datei | Aufgabe |
|---|---|
| `Lernhelper_Waveshare.ino` | Kennt die **Hardware**: startet das Board, gibt Bilder aus (`display_flush`), fragt den Touch ab (`touch_read`), `setup()` und `loop()`. |
| `esp_panel_board_supported_conf.h` | Sagt der Bibliothek, **welches Board** verbaut ist. Original aus ESP32_Display_Panel v1.0.5, nur zwei Zeilen geändert. |
| `screens.h` | **Gemeinsame Werte** für alle Seiten: Bildschirmgröße (800 × 480), Farben, drei Schriftgrößen (`FONT_NORMAL`, `FONT_GROSS`, `FONT_RIESIG`) und die Liste aller Seitenfunktionen. |
| `menu.cpp` | **Hauptmenü** und Bausteine, die jede Seite nutzt: `create_page()`, `create_button()`, `show_screen()`. |
| `spanisch.cpp` | Vokabelliste und Karteikarten-Seite. |
| `elektrotechnik.cpp` | Bauteilliste, Zeichnen der Schaltzeichen und Bauteil-Seite. |

**Grundidee:** Nur die `.ino`-Datei weiß, welches Display verbaut ist. Alle Seiten benutzen ausschließlich LVGL.

---

## 6. Wie das Programm funktioniert

### Ablauf beim Start (`setup()`)

```
Serial starten
     ↓
Board-Objekt erstellen
     ↓
board->init()    liest die Board-Konfiguration
     ↓
board->begin()   startet Display, Touch, IO-Erweiterung, Hintergrundlicht
     ↓
LCD- und Touch-Objekt vom Board holen
     ↓
LVGL starten, Zeitquelle setzen (millis)
     ↓
Display bei LVGL anmelden (Buffer + display_flush)
     ↓
Touch bei LVGL anmelden (touch_read)
     ↓
Hauptmenü anzeigen (show_menu)
```

Wenn `init()` oder `begin()` fehlschlägt, bleibt das Programm stehen und schreibt eine Fehlermeldung in den seriellen Monitor.

### Dauerschleife (`loop()`)

`loop()` ruft immer wieder `lv_timer_handler()` auf. Darin erledigt LVGL alles:

- Touch abfragen
- Klicks auf Buttons erkennen und die passende Funktion aufrufen
- geänderte Bereiche neu zeichnen

### Wie ein Bild auf den Bildschirm kommt

```
LVGL zeichnet einen Streifen    →   display_flush()   →   drawBitmap() kopiert   →   Display liest den
in den Buffer (800 × 40 Pixel)      wird aufgerufen       in den Bildspeicher       Bildspeicher laufend aus
                                                          (PSRAM)
```

Das RGB-Display funktioniert anders als das SPI-Display des CYD:

- Das Display hat **keinen eigenen Speicher**. Der ESP32-S3 hält das komplette Bild (800 × 480 × 2 Byte = 750 KB) im **PSRAM** und schickt es ständig, etwa 40-mal pro Sekunde, über 16 Datenleitungen ans Display.
- `drawBitmap()` kopiert die neuen Pixel nur in diesen Bildspeicher. Deshalb ist der Buffer danach sofort wieder frei.
- Ein kleiner Zwischenspeicher im schnellen internen RAM, der **Bounce Buffer**, verhindert, dass das Bild verrutscht, wenn das PSRAM gerade ausgelastet ist. Er ist in der Board-Konfiguration der Bibliothek schon eingestellt.

### Wie ein Antippen erkannt wird

```
Finger berührt   →   GT911 erkennt Position   →   touch_read() holt sie   →   LVGL findet den
das Display          (direkt in Pixeln)           mit readPoints()            Button an der Stelle
```

Der kapazitive Touch liefert direkt Pixel-Koordinaten. Eine Kalibrierung ist nicht nötig.

### Wie ein Seitenwechsel funktioniert

1. Ein Button wird angetippt, z. B. „SPANISCH“.
2. LVGL ruft die zugehörige Funktion auf, z. B. `spanisch_clicked()`.
3. Diese ruft `show_spanisch()` auf, das eine **neue Seite** baut.
4. `show_screen()` zeigt die neue Seite an und **löscht die alte**, damit der Speicher nicht vollläuft.

---

## 7. Die Seiten

Die Bilder wurden auf dem PC mit genau diesem Code und LVGL 9.2 gerendert. Auf dem echten Display sehen sie gleich aus.

### Hauptmenü

![Hauptmenü](bilder/1_menu.png)

„Einstellungen“ schreibt zurzeit nur eine Meldung in den seriellen Monitor.

### Spanisch: Vokabelkarten

![Spanisch](bilder/2_spanisch.png)

![Spanisch aufgedeckt](bilder/3_spanisch_aufgedeckt.png)

- **Karte antippen:** zeigt die deutsche Übersetzung (gelb).
- **Weiter:** nächste Karte, die Übersetzung ist wieder verdeckt.
- Nach der letzten Karte geht es von vorne los.
- Die aktuelle Karte bleibt erhalten, auch wenn man zwischendurch ins Menü geht.

### Elektrotechnik: Bauteilkarten

![Widerstand](bilder/5_elektro_widerstand.png)

![Kondensator](bilder/6_elektro_kondensator.png)

- Das Schaltzeichen (nach DIN EN 60617) wird mit Linien gezeichnet, nicht als Bild geladen.
- Vorhandene Bauteile: **Widerstand**, **Kondensator**.

---

## 8. Neue Inhalte hinzufügen

### Neue Vokabel

In `spanisch.cpp` eine Zeile in `VOKABELN[]` ergänzen:

```cpp
static const Vokabel VOKABELN[] =
{
    { "hola",     "hallo"      },
    // ...
    { "el agua",  "das Wasser" },   // ← neu
};
```

Die Anzahl wird automatisch berechnet.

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
2. Die Punkte der Linien als `static const lv_point_precise_t` anlegen. Die Zeichenfläche ist **240 × 120** Pixel groß, die Leitung liegt bei **y = 60**.
3. In `draw_symbol()` einen neuen `case Symbol::Diode:` mit den `add_line()`-Aufrufen ergänzen.
4. Das Bauteil in `BAUTEILE[]` eintragen.

### Neue Seite

1. Neue Datei anlegen, z. B. `mathe.cpp`, mit einer Funktion `void show_mathe()`. Als Vorlage eignet sich `spanisch.cpp`.
2. Die Funktion in `screens.h` eintragen.
3. In `menu.cpp` einen Button mit Callback ergänzen, der `show_mathe()` aufruft.

> **Tipp:** Wenn eine Vokabel oder ein Bauteil in **beiden** Projekten auftauchen soll, muss sie in beiden Ordnern eingetragen werden. Die Listen sind in beiden Projekten gleich aufgebaut, man kann die Zeilen einfach kopieren.

---

## 9. Wichtige Entscheidungen und Stolperfallen

### LVGL 9 statt LVGL 8

Die Bibliothek ESP32_Display_Panel bringt nur ein fertiges Beispiel für **LVGL 8** mit. Dieses Projekt verwendet trotzdem **LVGL 9**:

- In der Arduino IDE kann nur **eine** LVGL-Version gleichzeitig installiert sein. Mit LVGL 9 laufen CYD- und Waveshare-Projekt mit derselben Installation.
- Die Seiten (`menu.cpp` usw.) können zwischen beiden Projekten fast unverändert kopiert werden.

Die Verbindung zwischen LVGL und dem Board ist deshalb selbst geschrieben (`display_flush` und `touch_read` in der `.ino`). Sie nutzt dieselben Bibliotheksfunktionen wie das offizielle LVGL-8-Beispiel: `drawBitmap()` und `readPoints()`.

### Keine Umlaute, Akzente und Sonderzeichen

Die in LVGL eingebauten Schriften (Montserrat) enthalten nur die Grundbuchstaben A–Z. Folgende Zeichen fehlen und erscheinen als Kästchen:

- deutsch: **ä ö ü ß**
- spanisch: **ñ á é í ó ú ¿ ¡**
- Elektrotechnik: **Ω µ ·**

Deshalb steht im Code vorerst „GERAET“, „Ohm“ und `*` statt `·`.
**Lösung für später:** Mit dem [LVGL Font Converter](https://lvgl.io/tools/fontconverter) eine eigene Schrift erzeugen, die diese Zeichen enthält.

### Drei Schriftgrößen

Auf 800 × 480 Pixeln wäre die LVGL-Standardschrift (14 Pixel) winzig. Deshalb gibt es in `screens.h` drei Stufen:

| Name | Größe | Wofür |
|---|---|---|
| `FONT_NORMAL` | 20 px | Hinweise, Grundschrift |
| `FONT_GROSS` | 28 px | Buttons, Überschriften, Erklärungen |
| `FONT_RIESIG` | 40 px | Titel, Vokabel, Bauteilname, Formel |

Jede verwendete Größe muss in `lv_conf.h` aktiviert sein.

### LVGL braucht eine Zeitquelle

```cpp
lv_tick_set_cb([]() -> uint32_t { return millis(); });
```

Ohne diese Zeile weiß LVGL nicht, wie viel Zeit vergeht. Dann funktionieren Touch, Timer und Neuzeichnen nicht.

### Der Buffer ist ein Byte-Array

In LVGL 9 ist `lv_color_t` immer 3 Byte groß, auch wenn das Display nur 2 Byte pro Pixel nutzt. Deshalb wird der Buffer als `uint8_t`-Array mit **2 Byte pro Pixel** angelegt: 800 × 40 × 2 = 64 KB.

### Keine Bytes tauschen

Beim CYD (SPI) müssen die zwei Bytes jedes Pixels vertauscht werden. Beim RGB-Display **nicht**: LVGL und Display verwenden dieselbe Reihenfolge. Deshalb gibt `display_flush()` die Pixel unverändert an `drawBitmap()` weiter.

### Alte Seiten werden verzögert gelöscht

`show_screen()` löscht die alte Seite mit `lv_obj_delete_async()` statt sofort. Der Grund: Der Seitenwechsel passiert innerhalb des Klick-Callbacks eines Buttons, der **auf der alten Seite** liegt. Sofortiges Löschen würde den Button entfernen, während LVGL ihn noch verarbeitet.

### Schaltzeichen-Punkte müssen `static` sein

`lv_line_set_points()` speichert nur einen Zeiger auf die Punkte, keine Kopie. Deshalb müssen die Punkt-Arrays dauerhaft im Speicher bleiben, also `static`.

---

## 10. Fehlersuche

| Problem | Mögliche Ursache und Lösung |
|---|---|
| **Bildschirm bleibt schwarz** | **PSRAM** nicht auf **OPI PSRAM** gestellt, siehe [Schritt 5](#schritt-5-einstellungen-in-der-arduino-ide). Im seriellen Monitor auf „FEHLER: Board konnte nicht gestartet werden“ achten. |
| **Display bleibt dunkel**, serieller Monitor zeigt immer wieder `load partition table error!` und `exceeds flash chip size` | Flash Size bzw. Partition Scheme passen nicht zum Board, siehe [Schritt 5](#schritt-5-einstellungen-in-der-arduino-ide). Bei `0x800000` hat das Board 8 MB. |
| **Bild verrutscht oder flackert** | Bounce Buffer prüfen: In der Board-Konfiguration der Bibliothek muss `ESP_PANEL_BOARD_LCD_RGB_BOUNCE_BUF_SIZE` gesetzt sein, das ist ab Werk so. Hilft auch bei WLAN-Nutzung. |
| **Touch reagiert nicht** oder **Bild falsch** | Falsche Board-Variante ausgewählt. 4.3 und 4.3B sind verschieden, siehe [Schritt 4](#schritt-4-board-auswahl-prüfen). |
| **Kein Text im seriellen Monitor** | **USB CDC On Boot** passt nicht zur verwendeten Buchse, siehe [Schritt 5](#schritt-5-einstellungen-in-der-arduino-ide). |
| Kompilierfehler mit **„FILE_VERSION“** oder „configuration file version“ | Die Bibliothek ist neuer als `esp_panel_board_supported_conf.h`. Die Datei neu aus dem Bibliotheksordner `Arduino/libraries/ESP32_Display_Panel/` in den Sketch-Ordner kopieren und die zwei Änderungen aus [Schritt 4](#schritt-4-board-auswahl-prüfen) wiederholen. |
| Kompilierfehler **„requires arduino-esp32 …“** oder fehlende `esp_lcd`-Dateien | Boardpaket esp32 ist älter als 3.1.0. Aktualisieren. |
| `lv_font_montserrat_28` oder `_40` **nicht gefunden** | Die `lv_conf.h` aus `Gemeinsam/` verwenden, oder in deiner `lv_conf.h` `LV_FONT_MONTSERRAT_28` und `_40` auf `1` setzen. |
| `lv_conf.h` **nicht gefunden** | Die Datei muss in `Arduino/libraries/` liegen, **neben** dem Ordner `lvgl`. Am einfachsten `Gemeinsam/lv_conf.h` dorthin kopieren. Bei neueren LVGL-Versionen steht in der Fehlermeldung `../../../../lv_conf.h`, gemeint ist derselbe Ort. |
| Warnung **„deprecated“** bei `lv_obj_add_flag` oder `lv_obj_remove_flag` | Harmlos. Ab LVGL 9.6 gibt es dafür neue Funktionen. Die alten funktionieren weiter und werden absichtlich verwendet, damit der Code auch mit älteren 9.x-Versionen läuft. |
| Kompilierfehler wie `lv_button_create` **nicht gefunden** | LVGL 8 statt 9 installiert. Im Bibliotheksverwalter eine Version 9.x wählen. |
| **Hochladen schlägt fehl** | Taste **BOOT** gedrückt halten, kurz **RESET** drücken, BOOT loslassen, dann erneut hochladen. |
| **Kästchen statt Buchstaben** | Umlaut oder Sonderzeichen verwendet, siehe [Kapitel 9](#keine-umlaute-akzente-und-sonderzeichen). |

---

## 11. Unterschiede zum CYD-Projekt

| | CYD 2,8" | **Waveshare 4,3"** (dieser Ordner) |
|---|---|---|
| Ordner | `CYD_2.8_Zoll/Lernhelper_CYD/` | `Waveshare_4.3_Zoll/Lernhelper_Waveshare/` |
| Chip | ESP32, kein PSRAM | ESP32-S3, 8 MB PSRAM |
| Display-Anschluss | SPI | RGB (16 Datenleitungen) |
| Display-Bibliothek | TFT_eSPI + XPT2046_Touchscreen | ESP32_Display_Panel |
| Pins einstellen | `User_Setup.h` in den **Bibliotheksordner** kopieren | `esp_panel_board_supported_conf.h` liegt im **Sketch-Ordner** |
| Touch | resistiv, muss kalibriert werden | kapazitiv, keine Kalibrierung |
| Bytes tauschen in `display_flush()` | ja | nein |
| Boardpaket | esp32 (bei Problemen 2.0.17) | esp32 **ab 3.1.0** |
| Board in der IDE | ESP32 Dev Module | Waveshare ESP32-S3-Touch-LCD-4.3 (oder ESP32S3 Dev Module + OPI PSRAM) |
| Bildschirm in `screens.h` | 320 × 240 | 800 × 480 |
| Schriften | 14 und 20 px | 20, 28 und 40 px |
| LVGL und `lv_conf.h` | dieselben | dieselben |

Die Seiten (`menu.cpp`, `spanisch.cpp`, `elektrotechnik.cpp`) sind gleich aufgebaut. Unterschiedlich sind nur Positionen, Größen und Schriften.

---

## 12. Ideen für später

- [ ] Eigene Schrift mit Umlauten und spanischen Zeichen (ä ö ü ß ñ á ¿ Ω)
- [ ] Mehr Vokabeln, sortiert nach Themen (Tiere, Essen, Farben …)
- [ ] Mehr Bauteile: Diode, LED, Spule, Transistor, Spannungsquelle
- [ ] Quiz-Modus: Bauteil oder Vokabel erkennen, mit mehreren Antworten zur Auswahl
- [ ] Lernfortschritt merken („gewusst“ / „nicht gewusst“), z. B. im Flash-Speicher (`Preferences`)
- [ ] Vokabeln von der **SD-Karte** laden statt im Code
- [ ] Einstellungsseite: Helligkeit
- [ ] Ganze Schaltpläne anzeigen. Dafür bietet sich das große Display an.
- [ ] Wischen statt „Weiter“-Button, mit dem kapazitiven Touch gut möglich

---

## 13. Verlauf

| Schritt | Was passiert ist |
|---|---|
| 1 | Erste Code-Version für das Waveshare 4,3" geprüft. Gefunden: fehlende LVGL-Zeitquelle, falscher Buffer-Typ, geratene Touch-Funktion (`getTouchPoint()` gibt es nicht), alle Buttons mit gleicher Reaktion. |
| 2 | Zunächst auf das CYD 2,8" gewechselt, dafür ein eigenes Projekt erstellt (siehe `CYD_2.8_Zoll/`). |
| 3 | Eigenes Projekt für das Waveshare 4,3" angelegt. Grundlage ist die echte Bibliothek ESP32_Display_Panel v1.0.5: Board-API, `drawBitmap()`, `readPoints()` und die Board-Konfiguration wurden im Quellcode der Bibliothek nachgelesen. Seiten aus dem CYD-Projekt übernommen und für 800 × 480 vergrößert. |
| 4 | Alle Seiten auf dem PC mit LVGL 9.2 gerendert und die Bedienung per simuliertem Antippen geprüft: Menü → Spanisch → Aufdecken → Weiter → Zurück → Elektrotechnik → Weiter → Zurück. Keine Fehler oder Warnungen beim Kompilieren. |
| 5 | Erster Test auf echter Hardware: Das Board hatte 8 MB statt 16 MB Flash. Einstellungen für Flash Size und Partition Scheme korrigiert. |

**Noch offen:** Der Code ist noch nicht auf dem echten Board getestet. Die Oberfläche läuft in der PC-Simulation. Die Hardware-Funktionen (`drawBitmap`, `readPoints`, `Board`) wurden gegen die Signaturen der Bibliothek geprüft, aber nicht auf echter Hardware ausgeführt.
