# Lernhelper – Dokumentation: Waveshare 4,3"

Ein selbstgebautes Lerngerät mit Touch-Display für die Ausbildung zum **Mechatroniker**: Maschinenelemente, Toleranzen und Passungen, Gleichstrom, Wechselstrom, IT-Systeme, Steuerungstechnik, Pneumatik, Fertigungsorganisation, Fertigungsverfahren, Werkstoffe und Mathe, Kräfte und Winkel sowie Politik und Gesellschaft.

> Diese Dokumentation gilt für das **Waveshare ESP32-S3-Touch-LCD-4.3**.
> Für das CYD 2,8" gibt es eine eigene: [../CYD_2.8_Zoll/DOKUMENTATION.md](../CYD_2.8_Zoll/DOKUMENTATION.md)
>
> **Die Seiten, den Code und wie man Inhalte einträgt** beschreibt eine gemeinsame Datei für beide Boards: [../Gemeinsam/SEITEN_UND_CODE.md](../Gemeinsam/SEITEN_UND_CODE.md)

**Stand:** Dezember 2026 (Branch `Mechatronik`)

---

## Inhalt

1. [Überblick](#1-überblick)
2. [Hardware](#2-hardware)
3. [Software und Bibliotheken](#3-software-und-bibliotheken)
4. [Einrichtung Schritt für Schritt](#4-einrichtung-schritt-für-schritt)
5. [Aufbau des Codes](#5-aufbau-des-codes)
6. [Wie das Programm funktioniert](#6-wie-das-programm-funktioniert)
7. [Seiten und Inhalte](#7-seiten-und-inhalte)
8. [Besonderheiten des Waveshare](#8-besonderheiten-des-waveshare)
9. [Fehlersuche](#9-fehlersuche)
10. [Unterschiede zum CYD-Projekt](#10-unterschiede-zum-cyd-projekt)
11. [Ideen für später](#11-ideen-für-später)
12. [Verlauf](#12-verlauf)

---

## 1. Überblick

Das Gerät startet mit einem Hauptmenü mit dreizehn Feldern (für EINSTELLUNGEN das Menü nach oben schieben):

| Bereich | Inhalt |
|---|---|
| **Maschinenelemente** | Achsen und Wellen (29 Lernkarten), Führungen (10), Kupplungen (9), Fügen (7), Schrauben und Muttern (17), Löten/Kleben/Pressverband (17), 74 Fragen als Karteikarten, zwei Quiz |
| **Toleranzen / Passungen** | Grundbegriffe (12), Toleranzangaben (13), Passungsarten (10), Grenzpassungen mit Rechenbeispielen (10), 27 Abkürzungen als Karteikarten, Quiz |
| **Gleichstrom** | 90 Lernkarten (Grundlagen, Sicherheit, Schaltungen, Spannungsteiler, Brücke, Leitung, LS/FI/Sicherung, NTC/LDR/DMS, Leistung, Arbeit, Wirkungsgrad, Prüfungsaufgaben, Kondensator/AED), 41 Fragen, Quiz |
| **IT-Systeme** | 13 Lernkarten (Hardware, EVA, Zahlensysteme, Netzwerk), 16 Fragen, Quiz |
| **Steuerungstechnik** | 19 Lernkarten (Schütz, Selbsthaltung, Wendeschütz, Zeitrelais, Stern-Dreieck, Steuern und Regeln), 24 Fragen, Quiz |
| **Pneumatik und Druck** | 24 Lernkarten (Druck, Druckarten, Pneumatik-Einführung, Drucklufterzeugung, Zylinder einfach und doppelt wirkend, Luftverbrauch, Kolbenkraft), 25 Fragen, Quiz |
| **Wechselstrom** | AC-Modul: 63 Lernkarten (Grundlagen, Oszilloskop, Effektivwert, Zeiger, R, L und C, Leistung, 16 Übungen mit Lösung), 24 Formeln als Karteikarten, Quiz |
| **Fertigungsorganisation** | 19 Lernkarten (Fertigungsarten nach Stückzahl, Absatz, Werkstatt-, Fließ- und Gruppenfertigung, Einflussfaktoren, Layout), 30 Fragen, Quiz |
| **Fertigungsverfahren** | Bohren (16 Lernkarten), Drehen (25), Fräsen (20), Biegen mit gestreckter Länge (12), Kunststoff formen (7), Keil und Spanen (12), Feilen und Sägen (10), Umformen und Schweißen (7), 66 Fragen, Quiz |
| **Werkstoffe und Mathe** | Werkstoffe (8 Lernkarten), Flächenberechnung (5), Stahl/NE/Kunststoff (20), Festigkeit (12), Stahlherstellung (9), Kunst- und Verbundstoffe (15), 61 Fragen, Quiz |
| **Kräfte und Winkel** | Winkelfunktionen (11), Kräfte (10), Hebelgesetz (11), 18 Fragen, Quiz |
| **Politik und Gesellschaft** | Grundgesetz (16 Lernkarten), 17 Grundrechte, Berufsausbildung (14), Arbeitsrecht mit Kündigungsschutz (21), 27 Fragen, zwei Quiz |
| **Einstellungen** | Abfragerichtung, Mischen, Gewusste überspringen, Zurücksetzen, Helligkeit, Bildschirm aus, Button-Farbe, Touch kalibrieren, Info |

Weitere Themen kommen als Textdateien dazu, siehe [SEITEN_UND_CODE.md](../Gemeinsam/SEITEN_UND_CODE.md#5-neue-inhalte-eintragen).

![Hauptmenü](bilder/01_menu.png)

Die Oberfläche wird mit **LVGL 9** gebaut, einer Grafikbibliothek für Mikrocontroller. Programmiert wird in **C++** mit der **Arduino IDE**.

Die Seiten sind **dieselben Dateien** wie im CYD-Projekt. Nur `board.h`, die `.ino` und die Schriften sind an das größere Display angepasst.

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

Mehr ist nicht nötig. Die Datei enthält nur die Einstellungen, die vom Standard abweichen. Alles andere setzt LVGL automatisch. Sie funktioniert für **beide** Projekte und für alle LVGL-Versionen 9.x (getestet mit 9.2 und 9.6). Eine ältere Kopie der Datei funktioniert auch, sie muss nicht ersetzt werden.

> **Lieber die große Vorlage?** Dann `Arduino/libraries/lvgl/lv_conf_template.h` als `lv_conf.h` neben den `lvgl`-Ordner kopieren und ganz oben `#if 0` in `#if 1` ändern. Mehr braucht es nicht, die Schriften bringt das Projekt selbst mit.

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
├── bilder/                                ← Bilder der Seiten (aus der PC-Simulation)
└── Lernhelper_Waveshare/                  ← der Arduino-Sketch
    ├── Lernhelper_Waveshare.ino           ← Hardware: Board, Display, Touch, Licht, Speichern, setup(), loop()
    ├── esp_panel_board_supported_conf.h   ← Board-Auswahl für die Display-Bibliothek
    ├── board.h                            ← 800 × 480, SKALIERUNG 2, Schriften 28 / 40 px
    ├── lernfont_28.c                      ← Schrift 28 px mit ä ö ü ß á é ñ ¿ ¡ Ω
    ├── lernfont_40.c                      ← dieselbe Schrift in 40 px
    ├── lerncode_28.c                      ← Schrift für Programmcode, alle Zeichen gleich breit
    └── screens.h, *.cpp                   ← alle Seiten, beim CYD genau gleich
```

Was in den Seiten-Dateien steht, erklärt [SEITEN_UND_CODE.md](../Gemeinsam/SEITEN_UND_CODE.md#3-die-dateien).

**Grundidee:** Nur `Lernhelper_Waveshare.ino` und `board.h` wissen, welches Display verbaut ist. Alle Seiten benutzen ausschließlich LVGL und die Funktionen `hw_...()` aus der `.ino`.

Die Seiten sind für eine Höhe von 240 **Punkten** geplant. Beim Waveshare ist ein Punkt 2 × 2 Pixel groß (`SKALIERUNG = 2`), alles wird also doppelt so groß gezeichnet. Die Seite ist dadurch 400 Punkte breit, etwas breiter als beim CYD (320).

> **Wichtig:** Wer eine Seiten-Datei ändert (z. B. `bereich.cpp`), kopiert sie danach auch in den Ordner `CYD_2.8_Zoll/Lernhelper_CYD/`. Die Inhalte (`inhalt.cpp`) nicht von Hand ändern: Sie werden aus den Textdateien in `SD_Version/SD-Karte/` erzeugt.

---

## 6. Wie das Programm funktioniert

### Ablauf beim Start (`setup()`)

```
Serial starten
     ↓
Einstellungen aus dem Flash laden, Zufall starten
     ↓
Board-Objekt erstellen
     ↓
board->init()    liest die Board-Konfiguration
     ↓
board->begin()   startet Display, Touch, IO-Erweiterung, Hintergrundlicht
     ↓
LCD-, Touch- und Licht-Objekt vom Board holen
     ↓
LVGL starten, Zeitquelle setzen (millis)
     ↓
Display bei LVGL anmelden (Buffer + display_flush)
     ↓
Punktdichte verdoppeln, Theme neu erzeugen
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

Danach prüft `loop()`, ob „Bildschirm aus“ abgelaufen ist, und schaltet dann das Licht ab.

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
2. LVGL ruft die zugehörige Funktion auf, z. B. `bereich_clicked()` im Hauptmenü.
3. Diese ruft `show_bereich()` auf, das eine **neue Seite** baut.
4. `show_screen()` zeigt die neue Seite an und **löscht die alte**, damit der Speicher nicht vollläuft.

---

## 7. Seiten und Inhalte

Alle Seiten mit Bildern, die Liste aller Inhalte und die Anleitung zum Eintragen neuer Themen stehen in **[SEITEN_UND_CODE.md](../Gemeinsam/SEITEN_UND_CODE.md)**.

So sehen die Seiten auf dem Waveshare aus (800 × 480):

![Achse](bilder/03_lernkarte.png)

![Toleranzfeld](bilder/05_toleranzfeld.png)

![Grenzpassung](bilder/07_grenzpassung.png)

![Karteikarte](bilder/09_karteikarte.png)

![Gerät](bilder/13_geraet.png)

Speziell beim Waveshare:

- Unter **Einstellungen → Gerät** gibt es **keine Helligkeit** und **kein Touch kalibrieren**. Das Hintergrundlicht hängt am IO-Expander CH422G und kann nur an und aus. Der kapazitive Touch muss nicht kalibriert werden.
- **Bildschirm aus** funktioniert: Das Licht geht nach der eingestellten Zeit aus, Antippen schaltet es wieder an.

---

## 8. Besonderheiten des Waveshare

### LVGL 9 statt LVGL 8

Die Bibliothek ESP32_Display_Panel bringt nur ein fertiges Beispiel für **LVGL 8** mit. Dieses Projekt verwendet trotzdem **LVGL 9**:

- In der Arduino IDE kann nur **eine** LVGL-Version gleichzeitig installiert sein. Mit LVGL 9 laufen CYD- und Waveshare-Projekt mit derselben Installation.
- Die Seiten-Dateien sind in beiden Projekten gleich.

Die Verbindung zwischen LVGL und dem Board ist deshalb selbst geschrieben (`display_flush` und `touch_read` in der `.ino`). Sie nutzt dieselben Bibliotheksfunktionen wie das offizielle LVGL-8-Beispiel: `drawBitmap()` und `readPoints()`.

### Doppelte Punktdichte für das Theme

LVGL berechnet Abstände, Schalter und Schieberegler aus der Punktdichte (DPI) des Displays. In `setup()` wird sie verdoppelt und das Theme neu erzeugt:

```cpp
lv_display_set_dpi(display, LV_DPI_DEF * SKALIERUNG);
lv_display_set_theme(display, lv_theme_default_init(...));
```

Ohne das wären Schalter und Auswahllisten im Verhältnis zur doppelt großen Schrift zu klein.

### Hintergrundlicht nur an oder aus

`hw_helligkeit()` schaltet das Licht über `board->getBacklight()` mit `on()` bzw. `off()`. Jeder Wert über 0 % heißt „an“. Deshalb blendet `board.h` den Helligkeitsregler aus (`HAT_HELLIGKEIT_REGLER = false`).

### LVGL braucht eine Zeitquelle

```cpp
lv_tick_set_cb([]() -> uint32_t { return millis(); });
```

Ohne diese Zeile weiß LVGL nicht, wie viel Zeit vergeht. Dann funktionieren Touch, Timer und Neuzeichnen nicht.

### Der Buffer ist ein Byte-Array

In LVGL 9 ist `lv_color_t` immer 3 Byte groß, auch wenn das Display nur 2 Byte pro Pixel nutzt. Deshalb wird der Buffer als `uint8_t`-Array mit **2 Byte pro Pixel** angelegt: 800 × 40 × 2 = 64 KB.

### Keine Bytes tauschen

Beim CYD (SPI) müssen die zwei Bytes jedes Pixels vertauscht werden. Beim RGB-Display **nicht**: LVGL und Display verwenden dieselbe Reihenfolge. Deshalb gibt `display_flush()` die Pixel unverändert an `drawBitmap()` weiter.

---

### Akku und Gehäuse

Das Board hat eine Akku-Buchse **„BAT“** (JST-PH 2.0) mit eingebauter Ladeelektronik. Es lädt den Akku über USB-C mit 580 mA und erzeugt daraus selbst 5 V. Die Akkuspannung wird über einen Spannungsteiler an **GPIO 6** (Anschluss „Sensor“) gemessen (`AKKU_PIN` in `board.h`, ohne Spannungsteiler auf `-1` setzen).

Gehäuse, Einkaufsliste und Schaltplan: **[../Gehaeuse/ANLEITUNG.md](../Gehaeuse/ANLEITUNG.md)**.

---

## 9. Fehlersuche

| Problem | Mögliche Ursache und Lösung |
|---|---|
| **Bildschirm bleibt schwarz** | **PSRAM** nicht auf **OPI PSRAM** gestellt, siehe [Schritt 5](#schritt-5-einstellungen-in-der-arduino-ide). Im seriellen Monitor auf „FEHLER: Board konnte nicht gestartet werden“ achten. |
| **Display bleibt dunkel**, serieller Monitor zeigt immer wieder `load partition table error!` und `exceeds flash chip size` | Flash Size bzw. Partition Scheme passen nicht zum Board, siehe [Schritt 5](#schritt-5-einstellungen-in-der-arduino-ide). Bei `0x800000` hat das Board 8 MB. |
| **Bild verrutscht oder flackert** | Bounce Buffer prüfen: In der Board-Konfiguration der Bibliothek muss `ESP_PANEL_BOARD_LCD_RGB_BOUNCE_BUF_SIZE` gesetzt sein, das ist ab Werk so. Hilft auch bei WLAN-Nutzung. |
| **Touch reagiert nicht** oder **Bild falsch** | Falsche Board-Variante ausgewählt. 4.3 und 4.3B sind verschieden, siehe [Schritt 4](#schritt-4-board-auswahl-prüfen). |
| **Kein Text im seriellen Monitor** | **USB CDC On Boot** passt nicht zur verwendeten Buchse, siehe [Schritt 5](#schritt-5-einstellungen-in-der-arduino-ide). |
| Kompilierfehler mit **„FILE_VERSION“** oder „configuration file version“ | Die Bibliothek ist neuer als `esp_panel_board_supported_conf.h`. Die Datei neu aus dem Bibliotheksordner `Arduino/libraries/ESP32_Display_Panel/` in den Sketch-Ordner kopieren und die zwei Änderungen aus [Schritt 4](#schritt-4-board-auswahl-prüfen) wiederholen. |
| Kompilierfehler **„requires arduino-esp32 …“** oder fehlende `esp_lcd`-Dateien | Boardpaket esp32 ist älter als 3.1.0. Aktualisieren. |
| `lernfont_28`, `lerncode_28` oder `board.h` **nicht gefunden** | Nicht alle Dateien im Sketch-Ordner. Den ganzen Ordner `Lernhelper_Waveshare` aus dem Repository nehmen, nicht nur die `.ino`. |
| **Hochladen bricht ab** mit „Failed to connect“ oder „No serial data received“ | Seriellen Monitor schließen. Board von Hand in den Hochlade-Modus bringen: **BOOT** gedrückt halten, **RESET** kurz drücken, BOOT loslassen. Unter **Werkzeuge → Port** prüfen, ob sich die COM-Nummer geändert hat. Nach dem Hochladen einmal RESET drücken. |
| Hochladen klappt, aber die Meldung `exceeds flash chip size` bleibt | Bei `partitions.bin` steht im Ausgabefenster „No changed sectors found“: Die IDE baut immer noch eine Aufteilung für 16 MB. **Partition Scheme** auf „Huge APP“ oder „8M with spiffs“ stellen, nichts mit „16M“. |
| `lv_conf.h` **nicht gefunden** | Die Datei muss in `Arduino/libraries/` liegen, **neben** dem Ordner `lvgl`. Am einfachsten `Gemeinsam/lv_conf.h` dorthin kopieren. Bei neueren LVGL-Versionen steht in der Fehlermeldung `../../../../lv_conf.h`, gemeint ist derselbe Ort. |
| Warnung **„deprecated“** bei `lv_obj_add_flag` oder `lv_obj_remove_flag` | Harmlos. Ab LVGL 9.6 gibt es dafür neue Funktionen. Die alten funktionieren weiter und werden absichtlich verwendet, damit der Code auch mit älteren 9.x-Versionen läuft. |
| Kompilierfehler wie `lv_button_create` **nicht gefunden** | LVGL 8 statt 9 installiert. Im Bibliotheksverwalter eine Version 9.x wählen. |
| **Kästchen statt Buchstaben** | Zeichen, das nicht in der eigenen Schrift ist. Welche Zeichen es gibt, steht in [SEITEN_UND_CODE.md](../Gemeinsam/SEITEN_UND_CODE.md#eigene-schriften). |
| **Inhalte auf CYD und Waveshare verschieden** | Eine Seiten-Datei wurde nur in einem Ordner geändert. Die Datei in den anderen Sketch-Ordner kopieren. |

---

## 10. Unterschiede zum CYD-Projekt

| | CYD 2,8" | **Waveshare 4,3"** (dieser Ordner) |
|---|---|---|
| Ordner | `CYD_2.8_Zoll/Lernhelper_CYD/` | `Waveshare_4.3_Zoll/Lernhelper_Waveshare/` |
| Chip | ESP32, kein PSRAM | ESP32-S3, 8 MB PSRAM |
| Display-Anschluss | SPI | RGB (16 Datenleitungen) |
| Display-Bibliothek | TFT_eSPI + XPT2046_Touchscreen | ESP32_Display_Panel |
| Pins einstellen | `User_Setup.h` in den **Bibliotheksordner** kopieren | `esp_panel_board_supported_conf.h` liegt im **Sketch-Ordner** |
| Touch | resistiv, muss kalibriert werden | kapazitiv, keine Kalibrierung |
| Helligkeit | 10 bis 100 % | nur an / aus |
| Bytes tauschen in `display_flush()` | ja | nein |
| Boardpaket | esp32 (bei Problemen 2.0.17) | esp32 **ab 3.1.0** |
| Board in der IDE | ESP32 Dev Module | Waveshare ESP32-S3-Touch-LCD-4.3 (oder ESP32S3 Dev Module + OPI PSRAM) |
| `board.h` | 320 × 240, Schriften 14 / 20 px | 800 × 480, Schriften 28 / 40 px |
| Seiten-Dateien, LVGL, `lv_conf.h` | dieselben | dieselben |

---

## 11. Ideen für später

- [x] Eigene Schrift mit Umlauten und spanischen Zeichen (ä ö ü ß ñ á ¿ Ω)
- [x] Alle Inhalte und Einstellungen vom CYD übernommen
- [x] Ganze Schaltpläne anzeigen (Übungsschaltungen)
- [x] Python, Schnittstellen, mehr Bauteile und Vokabeln
- [x] Quiz-Modus mit mehreren Antworten zur Auswahl (Vokabeln, Bauteile)
- [x] Lernfortschritt merken („gewusst“ / „nochmal“), im Flash-Speicher
- [x] Aufgedeckte Karte mit einem Klick wieder zudecken
- [x] Suchliste in jedem Menü (Lupe oben rechts)
- [x] Englisch, Informatik, OPV, MOSFET, Oszilloskop, Python-Bibliotheken
- [x] Bash und Mikrocontroller (Arduino, ESP32, Raspberry Pi)
- [x] Inhalte von der **SD-Karte** laden statt im Code (siehe `SD_Version/`)
- [ ] Wischen statt „Weiter“-Button, mit dem kapazitiven Touch gut möglich
- [ ] Die größere Breite nutzen, z. B. Schaltplan und Lösung nebeneinander

---

## 12. Verlauf

| Schritt | Was passiert ist |
|---|---|
| 1 | Erste Code-Version für das Waveshare 4,3" geprüft. Gefunden: fehlende LVGL-Zeitquelle, falscher Buffer-Typ, geratene Touch-Funktion (`getTouchPoint()` gibt es nicht), alle Buttons mit gleicher Reaktion. |
| 2 | Zunächst auf das CYD 2,8" gewechselt, dafür ein eigenes Projekt erstellt (siehe `CYD_2.8_Zoll/`). |
| 3 | Eigenes Projekt für das Waveshare 4,3" angelegt. Grundlage ist die echte Bibliothek ESP32_Display_Panel v1.0.5: Board-API, `drawBitmap()`, `readPoints()` und die Board-Konfiguration wurden im Quellcode der Bibliothek nachgelesen. Seiten aus dem CYD-Projekt übernommen und für 800 × 480 vergrößert. |
| 4 | Alle Seiten auf dem PC mit LVGL 9.2 gerendert und die Bedienung per simuliertem Antippen geprüft: Menü → Spanisch → Aufdecken → Weiter → Zurück → Elektrotechnik → Weiter → Zurück. Keine Fehler oder Warnungen beim Kompilieren. |
| 5 | Erster Test auf echter Hardware: Das Board hatte 8 MB statt 16 MB Flash. Einstellungen für Flash Size und Partition Scheme korrigiert. |
| 6 | Hochladen klappte zunächst nicht: Das Partition Scheme stand noch auf 16 MB („No changed sectors found“), danach „No serial data received“ wegen der Neustart-Schleife. Mit 8-MB-Aufteilung und BOOT/RESET-Hochlademodus läuft das Board. |
| 7 | **Gleicher Code wie beim CYD:** Seiten rechnen in Punkten, `board.h` mit `SKALIERUNG = 2`. Damit hat das Waveshare jetzt alles: eigene Schriften mit Umlauten (28 / 40 px), Spanisch-Untermenü, 44 Bauteile, Schnittstellen, Übungsschaltungen, Python, Einstellungen mit Speichern im Flash und Bildschirm-Timeout. Jede Karte in der Simulation automatisch auf Überlappungen geprüft. |
| 8 | **Gewusst / Nochmal** auf allen Karteikarten (im Flash gespeichert), „Gewusste überspringen“, „Gewusst löschen“. Aufgedeckte Karten und Lösungen lassen sich mit einem Klick wieder zudecken. Neu: **Vokabel-Quiz** und **Bauteil-Quiz** mit vier Antworten. Einstellungen-Version 2: gespeicherte Einstellungen werden einmal auf Standard zurückgesetzt. |
| 9 | **Suchliste** mit Suchfeld und Bildschirmtastatur in Spanisch, Elektrotechnik und Python (Lupe oben rechts). Suche ohne Groß/klein und Akzente, Antippen öffnet die Karte, „<“ führt zurück zur Liste. |
| 10 | **Akkuanzeige** an GPIO 6 (Anschluss „Sensor“) über Spannungsteiler 2 × 100 kΩ. **Gehäuse** mit Akku (das Board lädt selbst über die Buchse „BAT“): 3D-Modell, Einkaufsliste und Bauanleitung in `Gehaeuse/ANLEITUNG.md`. |
| 11 | Erster Druck des Gehäuses: Die Schale passte nicht, weil das Board an den Ecken angelötete Abstandshalter hat und die USB-C-Buchsen an der kurzen Seite sitzen. Schale neu: Säulen auf den Abstandshaltern mit Schrauben M2,5, zwei USB-C-Öffnungen, Schalter an die untere Wand, Schlitz für den Hebel tiefer. |
| 12 | **Viel mehr Inhalt:** Hauptmenü mit 6 Bereichen. Neu: **Englisch** (959 Vokabeln, 182 Sätze, 41 Grammatik-Themen) und **Informatik** (147 Karten: Zahlensysteme, Register, Netzwerke, IPv4, IPv6, MAC, Grundlagen). Elektrotechnik: 71 Bauteile, 36 Schaltungen, neu **OPV** (25), **MOSFET** (28) und **Oszilloskop** (33 Grundlagen, 25 Bauteile messen). Spanisch: 1070 Vokabeln, 277 Sätze. Python: 162 Befehle, 68 Themen, neu 36 **Bibliotheken**. Lange Untermenüs kann man schieben. Schrift um α β π ω ∞ ∑ ∧ ∨ ⊕ ↑ ↓ ergänzt. Der Lernfortschritt bleibt erhalten, wenn hinten neue Karten dazukommen. Alles in der Simulation auf beiden Boards geprüft (0 Fehler), jedes Vokabel-Quiz mit 5 × so vielen Fragen wie Vokabeln. |
| 13 | Hauptmenü mit 8 Feldern. Neu: **Bash** (150 Befehle, 43 Skripte, 33 Quizfragen, mit echter Bash geprüft) und **Mikrocontroller** (Grundlagen 29, Arduino 38, ESP32 40, Raspberry Pi 35). Simulation auf beiden Boards: 0 Fehler. |
| 14 | Neu: **Java** (127 Befehle, 33 Themen, 32 Quizfragen) mit Unterpunkt **Minecraft Forge** (1.20.1 mit Forge 47: Einrichten, Grundlagen, Items, Blöcke, Ressourcen, Events und Befehle, Fortgeschrittenes, 44 Begriffe, dazu 20 Karten zu Minecraft 26.3 mit Forge 66). Das Hauptmenü hat jetzt 9 Felder und lässt sich nach oben schieben. Simulation auf beiden Boards: 0 Fehler. |
| 15 | **Branch `Mechatronik`:** alle bisherigen Themen entfernt, Code für Mechatroniker umgebaut. Neue allgemeine Bereich-Seite (`bereich.cpp`), alle Inhalte in `inhalt.cpp`, erzeugt aus den Textdateien der SD-Version (`flash_inhalt.py`). Neu: **Maschinenelemente** (Achsen und Wellen, 29 Lernkarten, 25 Fragen, Quiz) und **Toleranzen / Passungen** (45 Lernkarten, 27 Abkürzungen, Quiz), 34 neue Zeichnungen. Simulation auf beiden Boards, normal und SD-Version: alle Karten durchgeblättert, Bilder pixelgleich. |
| 16 | Neue Arbeitsblätter eingearbeitet: **Führungen** und **Kupplungen** (Metallbalgkupplung, Lamellenkupplung mit Berechnung) bei den Maschinenelementen, neue Bereiche **Wechselstrom** (AC-Modul, 87 Karten), **Fertigungsorganisation** (33) und **Politik und Gesellschaft** (33). 28 neue Zeichnungen. Schriften neu erzeugt, mit γ und δ. Simulation auf beiden Boards, normal und SD-Version: alle 309 Karten, Bilder pixelgleich. |
| 17 | Fertigungsorganisation mit Tafelbild und Notiz ergänzt: Einteilung nach Stückzahl (Einmal 1, Einzel 1 bis 3, Kleinserie 3 bis 100, Serie ab ca. 100, Masse), mehr Beispiele, Einflussfaktoren, eigener Betrieb, Layout. 12 neue Fragen. 325 Karten, Simulation ohne Unterschiede. |
| 18 | Neuer Bereich **Fertigungsverfahren** aus den Blättern Bohren, Drehen, Fräsen und Biegen (66 Karten, 13 Zeichnungen). Korrigiert gegenüber den ausgefüllten Blättern: gestreckte Länge Abflussrohr 658,5 mm (nicht 846,8), Spitzenwinkel-Fazit (kleiner Winkel = lange Schneiden), Drehzahl 111,4 1/min, Messing ist Bohrertyp H. Schriften mit σ und ψ. 391 Karten, Simulation pixelgleich. |
| 19 | Drehen und Fräsen stark erweitert (Drehmaschine, Schneidengeometrie, Spanungsgrößen, Fräsverfahren, Werkzeuge, Rechenübungen), Biegen II mit Ausgleichswert, bei den Maschinenelementen **Fügen** und **Schrauben/Muttern**, neuer Bereich **Werkstoffe und Mathe**. Korrigiert: Flächenaufgabe 1 13 m² (Schlitz), Pleuelstange x = 22 mm, Gewindelänge M3 b = 12 mm, Einheit von f ist mm. Schriften mit allen griechischen Kleinbuchstaben. 526 Karten, Simulation pixelgleich. |
| 20 | Neue Blätter: Stahl- und NE-Bezeichnungen, Kunststoffe, Verbundwerkstoffe, mechanische Spannung und Festigkeit (Kette am Werkstattkran), Löten, Kleben, Pressverband mit Fügetemperatur, Methodenwahl r/s bei der gestreckten Länge, Kunststoffformgebung. Korrigiert: PÜM = -0,015 mm (nicht -15 mm). 600 Karten, Simulation pixelgleich. |
| 21 | Neue Blätter: Schweißen (E-Hand, MSG), Kleben (Info), Umformen, Keil/Spanen, Feilen, Sägen, Stahlherstellung, Stahlbezeichnungen-Übung, Schwermetalle, neuer Bereich **Kräfte und Winkel** (Winkelfunktionen, Kräfte, Hebelgesetz). 10 neue Zeichnungen. 724 Karten, Simulation pixelgleich. |
| 22 | Neuer Bereich **Gleichstrom** aus Grundlagenmodul, Mappe Abteilungsfest, Brückenschaltung/Spannungsteiler und Projekt Kochplatte (103 Karten, 8 Zeichnungen). Korrigiert: Kochplatte parallel 6,24 A / 1436 W. 827 Karten, Simulation pixelgleich. |
| 23 | Kondensator (AED), Energiekosten, Wirkungsgrad, Ohm-Messübung und Messfehler im Bereich Gleichstrom, neue Bereiche **IT-Systeme** und **Steuerungstechnik**. Korrigiert: Notlicht-Kondensator 5 mF (nicht 5 mAs), Wirkungsgrad Kochplatte ca. 38 %. 917 Karten, Simulation pixelgleich. |
| 24 | Politik: Berufsausbildung (BBiG, duales System) und Arbeitsrecht (JArbSchG, ArbZG, BUrlG, Arbeitsgerichte). Korrigiert: Berufsschule nur einmal pro Woche ganz frei, ArbZG Verlängerung auf 10 h mit Ausgleich in 6 Monaten, Fall 7c 16:45 Uhr. 965 Karten, Simulation pixelgleich. |
| 25 | Kündigungsschutz im Arbeitsrecht, Steuern und Regeln in der Steuerungstechnik, neuer Bereich **Pneumatik und Druck**. Korrigiert: Je-desto Kolbenkraft (größere Fläche = größere Kraft). 1022 Karten, Simulation pixelgleich. |
| 26 | Pneumatik ergänzt: Einführung (Begriff, Drosselrückschlagventil, Drucklufterzeugung, Behälter, Netz), Messgeräte, Druckaufgaben, doppelt wirkender Zylinder mit Weichen-Aufgabe. 1038 Karten, Simulation pixelgleich. |
| 27 | Kunst- und Verbundstoffe (Duroplaste, Elastomere, GFK/CFK, Faserverbund-Herstellung), Kunststoffformgebung jetzt aus dem Handout (Spritzgießen, Extrudieren, Formpressen dazu). Korrigiert: Elastomere sind schon bei Raumtemperatur gummielastisch. 1067 Karten, Simulation pixelgleich. |
| 28 | Thermoplaste aus der Präsentation ergänzt (Begriff, Polymerisation, amorph/teilkristallin, drei Zustände, Vorteile, Beispiele, Recycling). 1079 Karten, Simulation pixelgleich. |

**Stand der Tests:** Der Stand aus Schritt 5 lief auf dem echten Board. Der Stand ab Schritt 7 läuft fehlerfrei in der PC-Simulation, auf dem echten Board aber noch nicht ausprobiert. Neu für die Hardware sind nur das Hintergrundlicht (`getBacklight()`, `on()`, `off()`) und das Speichern mit `Preferences`. Beides wurde gegen den Quellcode der Bibliothek geprüft.
