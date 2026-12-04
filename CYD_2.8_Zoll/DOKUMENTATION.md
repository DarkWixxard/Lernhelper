# Lernhelper – Dokumentation: CYD 2,8"

Ein selbstgebautes Lerngerät mit Touch-Display für die Ausbildung zum **Mechatroniker**: Maschinenelemente, Toleranzen und Passungen, Gleichstrom, Wechselstrom, IT-Systeme, Steuerungstechnik, Pneumatik, Fertigungsorganisation, Fertigungsverfahren, Werkstoffe und Mathe, Kräfte und Winkel sowie Politik und Gesellschaft.

> Diese Dokumentation gilt für das **ESP32-2432S028R („Cheap Yellow Display“, 2,8")**.
> Für das Waveshare 4,3" gibt es eine eigene: [../Waveshare_4.3_Zoll/DOKUMENTATION.md](../Waveshare_4.3_Zoll/DOKUMENTATION.md)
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
8. [Besonderheiten des CYD](#8-besonderheiten-des-cyd)
9. [Fehlersuche](#9-fehlersuche)
10. [Unterschiede zum Waveshare-Projekt](#10-unterschiede-zum-waveshare-projekt)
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

> **Achtung:** Es gibt eine Variante des Boards mit **zwei USB-Buchsen**. Sie hat oft einen **ST7789** statt eines ILI9341 als Display-Chip. Siehe [Fehlersuche](#9-fehlersuche).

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

Mehr ist nicht nötig. Die Datei enthält nur die Einstellungen, die vom Standard abweichen. Alles andere setzt LVGL automatisch. Sie funktioniert für **beide** Projekte und für alle LVGL-Versionen 9.x (getestet mit 9.2 und 9.6). Eine ältere Kopie der Datei funktioniert auch, sie muss nicht ersetzt werden.

> **Lieber die große Vorlage?** Dann `Arduino/libraries/lvgl/lv_conf_template.h` als `lv_conf.h` neben den `lvgl`-Ordner kopieren und ganz oben `#if 0` in `#if 1` ändern. Mehr braucht es nicht, die Schriften bringt das Projekt selbst mit.

### Schritt 5: Hochladen

1. `Lernhelper_CYD/Lernhelper_CYD.ino` öffnen. Die anderen Dateien erscheinen automatisch als Tabs.
2. Board per USB anschließen und den richtigen Port wählen.
3. Hochladen. Meldet die IDE „Sketch zu groß“, unter **Werkzeuge → Partition Scheme** „**Huge APP (3MB No OTA/1MB SPIFFS)**“ wählen.
4. **Seriellen Monitor** mit **115200 Baud** öffnen und die Startmeldungen prüfen.

---

## 5. Aufbau des Codes

```
CYD_2.8_Zoll/
├── DOKUMENTATION.md          ← diese Datei
├── bilder/                   ← Bilder der Seiten (aus der PC-Simulation)
└── Lernhelper_CYD/           ← der Arduino-Sketch
    ├── Lernhelper_CYD.ino    ← Hardware: Display, Touch, Helligkeit, Speichern, setup(), loop()
    ├── board.h               ← 320 × 240, SKALIERUNG 1, Schriften 14 / 20 px
    ├── User_Setup.h          ← Vorlage für TFT_eSPI (wird kopiert, siehe Schritt 3)
    ├── lernfont_14.c         ← Schrift 14 px mit ä ö ü ß á é ñ ¿ ¡ Ω
    ├── lernfont_20.c         ← dieselbe Schrift in 20 px
    ├── lerncode_14.c         ← Schrift für Programmcode, alle Zeichen gleich breit
    └── screens.h, *.cpp      ← alle Seiten, beim Waveshare genau gleich
```

Was in den Seiten-Dateien steht, erklärt [SEITEN_UND_CODE.md](../Gemeinsam/SEITEN_UND_CODE.md#3-die-dateien).

**Grundidee:** Nur `Lernhelper_CYD.ino` und `board.h` wissen, welches Display verbaut ist. Alle Seiten benutzen ausschließlich LVGL und die Funktionen `hw_...()` aus der `.ino`. Deshalb laufen dieselben Seiten-Dateien auch auf dem Waveshare.

> **Wichtig:** Wer eine Seiten-Datei ändert (z. B. `bereich.cpp`), kopiert sie danach auch in den Ordner `Waveshare_4.3_Zoll/Lernhelper_Waveshare/`. Die Inhalte (`inhalt.cpp`) nicht von Hand ändern: Sie werden aus den Textdateien in `SD_Version/SD-Karte/` erzeugt.

---

## 6. Wie das Programm funktioniert

### Ablauf beim Start (`setup()`)

```
Serial starten
     ↓
Display starten (TFT_eSPI), Querformat, Farben umkehren
     ↓
Einstellungen aus dem Flash laden, Zufall starten
     ↓
Hintergrundlicht per PWM auf die gespeicherte Helligkeit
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

Danach prüft `loop()`, ob „Bildschirm aus“ abgelaufen ist, und schaltet dann das Licht ab.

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
2. LVGL ruft die zugehörige Funktion auf, z. B. `bereich_clicked()` im Hauptmenü.
3. Diese ruft `show_bereich()` auf, das eine **neue Seite** baut.
4. `show_screen()` zeigt die neue Seite an und **löscht die alte**, damit der Speicher nicht vollläuft.

---

## 7. Seiten und Inhalte

Alle Seiten mit Bildern, die Liste aller Inhalte und die Anleitung zum Eintragen neuer Themen stehen in **[SEITEN_UND_CODE.md](../Gemeinsam/SEITEN_UND_CODE.md)**.

| | |
|---|---|
| ![Achse](bilder/03_lernkarte.png) | ![Toleranzfeld](bilder/05_toleranzfeld.png) |
| ![Grenzpassung](bilder/07_grenzpassung.png) | ![Karteikarte](bilder/09_karteikarte.png) |

Speziell beim CYD:

- **Helligkeit** (Einstellungen → Gerät): Das Hintergrundlicht an Pin 21 wird per PWM 10 bis 100 % hell geschaltet.
- **Touch kalibrieren** (Einstellungen → Gerät): Zwei Kreuze antippen, das Gerät rechnet die Kalibrierung selbst aus. Funktioniert auch, wenn der Touch gerade völlig daneben liegt oder eine Achse gespiegelt ist.

---

## 8. Besonderheiten des CYD

### LVGL braucht eine Zeitquelle

```cpp
lv_tick_set_cb([]() -> uint32_t { return millis(); });
```

Ohne diese Zeile weiß LVGL nicht, wie viel Zeit vergeht. Dann funktionieren Touch, Timer und Neuzeichnen nicht, und der Bildschirm bleibt oft leer.

### Der Buffer ist ein Byte-Array

In LVGL 9 ist `lv_color_t` immer 3 Byte groß, auch wenn das Display nur 2 Byte pro Pixel nutzt. Deshalb wird der Buffer als `uint8_t`-Array mit **2 Byte pro Pixel** angelegt und nicht als `lv_color_t`-Array.

### Bytes tauschen beim Senden

LVGL speichert Farben im Little-Endian-Format, der ILI9341 erwartet Big-Endian. Deshalb steht in `display_flush()`:

```cpp
tft.pushColors((uint16_t *)px_map, w * h, true);   // true = Bytes tauschen
```

Falls die Farben „verrauscht“ oder falsch aussehen, ist das die erste Stelle zum Prüfen.

### Farben umkehren

Manche CYD-Boards zeigen ab Werk alle Farben invertiert an. Deshalb gibt es in `Lernhelper_CYD.ino` den Schalter `DISPLAY_INVERTIEREN`. Er steht auf `true`, weil das getestete Board invertiert.

### Aufwecken ohne Klick

Ist der Bildschirm wegen „Bildschirm aus“ dunkel, schaltet die erste Berührung nur das Licht an. `touch_read()` meldet LVGL so lange „nicht gedrückt“, bis der Finger losgelassen wird. Sonst würde das Aufwecken gleich einen Button auslösen.

---

### Akku und Gehäuse

Für den Betrieb mit Akku gibt es eine eigene Anleitung mit Einkaufsliste, Schaltplan und 3D-Modell: **[../Gehaeuse/ANLEITUNG_CYD.md](../Gehaeuse/ANLEITUNG_CYD.md)**. Die Akkuspannung wird über einen Spannungsteiler an **GPIO 35** (Buchse P3) gemessen. Ohne Akku in `board.h` `AKKU_PIN = -1` setzen.

---

## 9. Fehlersuche

| Problem | Mögliche Ursache und Lösung |
|---|---|
| Bildschirm bleibt **weiß oder schwarz** | `User_Setup.h` nicht in den TFT_eSPI-Ordner kopiert. Beim Board mit **zwei USB-Buchsen** in `User_Setup.h` `ST7789_DRIVER` statt `ILI9341_2_DRIVER` aktivieren. |
| **Farben invertiert** (Hintergrund weiß statt dunkel, Schrift schwarz, rote Buttons türkis) | In `Lernhelper_CYD.ino` `DISPLAY_INVERTIEREN` umstellen (`true` ↔ `false`). Ab Werk steht es auf `true`, weil das CYD, mit dem getestet wurde, invertiert. |
| **Rot und Blau vertauscht** | In `User_Setup.h` `#define TFT_RGB_ORDER TFT_BGR` aktivieren. |
| **Touch trifft daneben** | **Einstellungen → Gerät → Touch kalibrieren** und die zwei Kreuze antippen. Kommt man wegen des Touchs nicht bis dorthin: Die Standardwerte stehen oben in `einstellungen.cpp` (`touch_x_min` usw.). |
| **Touch gespiegelt** (links ↔ rechts oder oben ↔ unten) | Ebenfalls **Touch kalibrieren**, das erkennt gespiegelte Achsen automatisch. |
| **Touch reagiert gar nicht** | Fester drücken, der Touch ist resistiv. Mit `TOUCH_DEBUG = true` prüfen, ob überhaupt Werte kommen. |
| **Absturz direkt beim Start** (Neustart-Schleife) | TFT_eSPI hat mit manchen Versionen des esp32-Boardpakets 3.x Probleme. Version **2.0.17** installieren. |
| `lernfont_14`, `lerncode_14` oder `board.h` **nicht gefunden** | Nicht alle Dateien im Sketch-Ordner. Den ganzen Ordner `Lernhelper_CYD` aus dem Repository nehmen, nicht nur die `.ino`. |
| **„Sketch zu groß“** / „text section exceeds available space“ | **Werkzeuge → Partition Scheme → Huge APP (3MB No OTA/1MB SPIFFS)** wählen. |
| `XPT2046_Touchscreen.h`, `TFT_eSPI.h` oder `lvgl.h` **nicht gefunden** | Bibliothek nicht installiert, oder sie liegt nicht im `libraries`-Ordner des aktuellen Sketchbook-Speicherorts (**Datei → Einstellungen**). Bei der Touch-Bibliothek genau **XPT2046_Touchscreen von Paul Stoffregen** nehmen. `XPT2046_Touchscreen_TT` passt nicht, weil ihre Datei anders heißt. Findet der Bibliotheksverwalter das Original nicht: auf [github.com/PaulStoffregen/XPT2046_Touchscreen](https://github.com/PaulStoffregen/XPT2046_Touchscreen) unter **Code → Download ZIP** herunterladen und mit **Sketch → Bibliothek einbinden → .ZIP-Bibliothek hinzufügen** installieren. |
| `lv_conf.h` **nicht gefunden** | Die Datei muss in `Arduino/libraries/` liegen, **neben** dem Ordner `lvgl`. Am einfachsten `Gemeinsam/lv_conf.h` dorthin kopieren. Bei neueren LVGL-Versionen steht in der Fehlermeldung `../../../../lv_conf.h`, gemeint ist derselbe Ort. |
| Warnung **„deprecated“** bei `lv_obj_add_flag` oder `lv_obj_remove_flag` | Harmlos. Ab LVGL 9.6 gibt es dafür neue Funktionen. Die alten funktionieren weiter und werden absichtlich verwendet, damit der Code auch mit älteren 9.x-Versionen läuft. |
| **Kästchen statt Buchstaben** | Zeichen, das nicht in der eigenen Schrift ist. Welche Zeichen es gibt, steht in [SEITEN_UND_CODE.md](../Gemeinsam/SEITEN_UND_CODE.md#eigene-schriften). |
| **Inhalte auf CYD und Waveshare verschieden** | Eine Seiten-Datei wurde nur in einem Ordner geändert. Die Datei in den anderen Sketch-Ordner kopieren. |

---

## 10. Unterschiede zum Waveshare-Projekt

Für das Waveshare ESP32-S3-Touch-LCD-4.3 gibt es ein eigenes Projekt im Ordner [`../Waveshare_4.3_Zoll/`](../Waveshare_4.3_Zoll/), mit eigener Dokumentation. Die Seiten sind dieselben.

| | CYD (dieser Ordner) | Waveshare |
|---|---|---|
| Display-Bibliothek | TFT_eSPI + XPT2046_Touchscreen | ESP32_Display_Panel |
| Pins einstellen | `User_Setup.h` in den Bibliotheksordner kopieren | Board-Auswahl in `esp_panel_board_supported_conf.h`, liegt im Sketch-Ordner |
| Touch-Kalibrierung | ja | entfällt (kapazitiv) |
| Helligkeit | 10 bis 100 % | nur an / aus |
| Bytes tauschen in `display_flush()` | ja | nein |
| `board.h` | 320 × 240, Schriften 14 / 20 px | 800 × 480, Schriften 28 / 40 px |
| Seiten-Dateien, LVGL, `lv_conf.h` | dieselben | dieselben |

---

## 11. Ideen für später

- [x] Eigene Schrift mit Umlauten und spanischen Zeichen (ä ö ü ß ñ á ¿ Ω)
- [x] Vokabeln mit Akzenten (adiós, el niño, el café …), jetzt 693
- [x] Mehr Bauteile: Thyristor, MOSFET, Optokoppler, Quarz, Spannungsregler, Logikgatter u. a., jetzt 44
- [x] Schnittstellen (UART, I2C, SPI, CAN, USB, WLAN …) mit Bildern
- [x] Übungsschaltungen mit Aufgabe und Lösung
- [x] Python: Befehle, Themen, Quiz
- [x] Einstellungsseite: Helligkeit, Touch-Kalibrierung per Antippen
- [x] Quiz-Modus mit mehreren Antworten zur Auswahl (Vokabeln, Bauteile)
- [x] Lernfortschritt merken („gewusst“ / „nochmal“), im Flash-Speicher
- [x] Aufgedeckte Karte mit einem Klick wieder zudecken
- [x] Suchliste in jedem Menü (Lupe oben rechts)
- [x] Englisch, Informatik, OPV, MOSFET, Oszilloskop, Python-Bibliotheken
- [x] Bash und Mikrocontroller (Arduino, ESP32, Raspberry Pi)
- [x] Inhalte von der **SD-Karte** laden statt im Code (siehe `SD_Version/`)
- [ ] Weitere Mechatronik-Themen (Lager, Kupplungen, Pneumatik, Steuerungstechnik …)
- [ ] RGB-LED als Feedback: grün für richtig, rot für falsch

---

## 12. Verlauf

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
| 13 | **Ein Code für beide Boards:** Seiten rechnen in Punkten, nur `board.h` und `.ino` sind je Board verschieden. Neu: **Python** (Befehle, Themen, Quiz), **Schnittstellen**, **Übungsschaltungen**, 16 weitere Bauteile (44), 383 weitere Vokabeln (693), 79 Sätze (123), 23 Grammatik-Themen (40). Lernkarten mit Scrollen, Code-Schrift. Jede Karte in der Simulation automatisch auf Überlappungen geprüft. |
| 14 | **Gewusst / Nochmal** auf allen Karteikarten (im Flash gespeichert), „Gewusste überspringen“, „Gewusst löschen“. Aufgedeckte Karten und Lösungen lassen sich mit einem Klick wieder zudecken. Neu: **Vokabel-Quiz** und **Bauteil-Quiz** mit vier Antworten. Einstellungen-Version 2: gespeicherte Einstellungen werden einmal auf Standard zurückgesetzt. |
| 15 | **Suchliste** mit Suchfeld und Bildschirmtastatur in Spanisch, Elektrotechnik und Python (Lupe oben rechts). Suche ohne Groß/klein und Akzente, Antippen öffnet die Karte, „<“ führt zurück zur Liste. |
| 16 | **Akkuanzeige** im Hauptmenü und unter Info (GPIO 35 über Spannungsteiler 2 × 100 kΩ). **Gehäuse** für die Hosentasche mit Akku, Lademodul und Schalter: 3D-Modell, Einkaufsliste und Bauanleitung in `Gehaeuse/`. |
| 17 | **Viel mehr Inhalt:** Hauptmenü mit 6 Bereichen. Neu: **Englisch** (959 Vokabeln, 182 Sätze, 41 Grammatik-Themen) und **Informatik** (147 Karten: Zahlensysteme, Register, Netzwerke, IPv4, IPv6, MAC, Grundlagen). Elektrotechnik: 71 Bauteile, 36 Schaltungen, neu **OPV** (25), **MOSFET** (28) und **Oszilloskop** (33 Grundlagen, 25 Bauteile messen). Spanisch: 1070 Vokabeln, 277 Sätze. Python: 162 Befehle, 68 Themen, neu 36 **Bibliotheken**. Lange Untermenüs kann man schieben. Schrift um α β π ω ∞ ∑ ∧ ∨ ⊕ ↑ ↓ ergänzt. Der Lernfortschritt bleibt erhalten, wenn hinten neue Karten dazukommen. Alles in der Simulation auf beiden Boards geprüft (0 Fehler), jedes Vokabel-Quiz mit 5 × so vielen Fragen wie Vokabeln. |
| 18 | Hauptmenü mit 8 Feldern. Neu: **Bash** (150 Befehle, 43 Skripte, 33 Quizfragen, mit echter Bash geprüft) und **Mikrocontroller** (Grundlagen 29, Arduino 38, ESP32 40, Raspberry Pi 35). Simulation auf beiden Boards: 0 Fehler. |
| 19 | Neu: **Java** (127 Befehle, 33 Themen, 32 Quizfragen) mit Unterpunkt **Minecraft Forge** (1.20.1 mit Forge 47: Einrichten, Grundlagen, Items, Blöcke, Ressourcen, Events und Befehle, Fortgeschrittenes, 44 Begriffe, dazu 20 Karten zu Minecraft 26.3 mit Forge 66). Das Hauptmenü hat jetzt 9 Felder und lässt sich nach oben schieben. Simulation auf beiden Boards: 0 Fehler. |
| 20 | **Branch `Mechatronik`:** alle bisherigen Themen entfernt, Code für Mechatroniker umgebaut. Neue allgemeine Bereich-Seite (`bereich.cpp`), alle Inhalte in `inhalt.cpp`, erzeugt aus den Textdateien der SD-Version (`flash_inhalt.py`). Neu: **Maschinenelemente** (Achsen und Wellen, 29 Lernkarten, 25 Fragen, Quiz) und **Toleranzen / Passungen** (45 Lernkarten, 27 Abkürzungen, Quiz), 34 neue Zeichnungen. Simulation auf beiden Boards, normal und SD-Version: alle Karten durchgeblättert, Bilder pixelgleich. |
| 21 | Neue Arbeitsblätter eingearbeitet: **Führungen** und **Kupplungen** (Metallbalgkupplung, Lamellenkupplung mit Berechnung) bei den Maschinenelementen, neue Bereiche **Wechselstrom** (AC-Modul, 87 Karten), **Fertigungsorganisation** (33) und **Politik und Gesellschaft** (33). 28 neue Zeichnungen. Schriften neu erzeugt, mit γ und δ. Simulation auf beiden Boards, normal und SD-Version: alle 309 Karten, Bilder pixelgleich. |
| 22 | Fertigungsorganisation mit Tafelbild und Notiz ergänzt: Einteilung nach Stückzahl (Einmal 1, Einzel 1 bis 3, Kleinserie 3 bis 100, Serie ab ca. 100, Masse), mehr Beispiele, Einflussfaktoren, eigener Betrieb, Layout. 12 neue Fragen. 325 Karten, Simulation ohne Unterschiede. |
| 23 | Neuer Bereich **Fertigungsverfahren** aus den Blättern Bohren, Drehen, Fräsen und Biegen (66 Karten, 13 Zeichnungen). Korrigiert gegenüber den ausgefüllten Blättern: gestreckte Länge Abflussrohr 658,5 mm (nicht 846,8), Spitzenwinkel-Fazit (kleiner Winkel = lange Schneiden), Drehzahl 111,4 1/min, Messing ist Bohrertyp H. Schriften mit σ und ψ. 391 Karten, Simulation pixelgleich. |
| 24 | Drehen und Fräsen stark erweitert (Drehmaschine, Schneidengeometrie, Spanungsgrößen, Fräsverfahren, Werkzeuge, Rechenübungen), Biegen II mit Ausgleichswert, bei den Maschinenelementen **Fügen** und **Schrauben/Muttern**, neuer Bereich **Werkstoffe und Mathe**. Korrigiert: Flächenaufgabe 1 13 m² (Schlitz), Pleuelstange x = 22 mm, Gewindelänge M3 b = 12 mm, Einheit von f ist mm. Schriften mit allen griechischen Kleinbuchstaben. 526 Karten, Simulation pixelgleich. |
| 25 | Neue Blätter: Stahl- und NE-Bezeichnungen, Kunststoffe, Verbundwerkstoffe, mechanische Spannung und Festigkeit (Kette am Werkstattkran), Löten, Kleben, Pressverband mit Fügetemperatur, Methodenwahl r/s bei der gestreckten Länge, Kunststoffformgebung. Korrigiert: PÜM = -0,015 mm (nicht -15 mm). 600 Karten, Simulation pixelgleich. |
| 26 | Neue Blätter: Schweißen (E-Hand, MSG), Kleben (Info), Umformen, Keil/Spanen, Feilen, Sägen, Stahlherstellung, Stahlbezeichnungen-Übung, Schwermetalle, neuer Bereich **Kräfte und Winkel** (Winkelfunktionen, Kräfte, Hebelgesetz). 10 neue Zeichnungen. 724 Karten, Simulation pixelgleich. |
| 27 | Neuer Bereich **Gleichstrom** aus Grundlagenmodul, Mappe Abteilungsfest, Brückenschaltung/Spannungsteiler und Projekt Kochplatte (103 Karten, 8 Zeichnungen). Korrigiert: Kochplatte parallel 6,24 A / 1436 W. 827 Karten, Simulation pixelgleich. |
| 28 | Kondensator (AED), Energiekosten, Wirkungsgrad, Ohm-Messübung und Messfehler im Bereich Gleichstrom, neue Bereiche **IT-Systeme** und **Steuerungstechnik**. Korrigiert: Notlicht-Kondensator 5 mF (nicht 5 mAs), Wirkungsgrad Kochplatte ca. 38 %. 917 Karten, Simulation pixelgleich. |
| 29 | Politik: Berufsausbildung (BBiG, duales System) und Arbeitsrecht (JArbSchG, ArbZG, BUrlG, Arbeitsgerichte). Korrigiert: Berufsschule nur einmal pro Woche ganz frei, ArbZG Verlängerung auf 10 h mit Ausgleich in 6 Monaten, Fall 7c 16:45 Uhr. 965 Karten, Simulation pixelgleich. |
| 30 | Kündigungsschutz im Arbeitsrecht, Steuern und Regeln in der Steuerungstechnik, neuer Bereich **Pneumatik und Druck**. Korrigiert: Je-desto Kolbenkraft (größere Fläche = größere Kraft). 1022 Karten, Simulation pixelgleich. |
| 31 | Pneumatik ergänzt: Einführung (Begriff, Drosselrückschlagventil, Drucklufterzeugung, Behälter, Netz), Messgeräte, Druckaufgaben, doppelt wirkender Zylinder mit Weichen-Aufgabe. 1038 Karten, Simulation pixelgleich. |
| 32 | Kunst- und Verbundstoffe (Duroplaste, Elastomere, GFK/CFK, Faserverbund-Herstellung), Kunststoffformgebung jetzt aus dem Handout (Spritzgießen, Extrudieren, Formpressen dazu). Korrigiert: Elastomere sind schon bei Raumtemperatur gummielastisch. 1067 Karten, Simulation pixelgleich. |
| 33 | Thermoplaste aus der Präsentation ergänzt (Begriff, Polymerisation, amorph/teilkristallin, drei Zustände, Vorteile, Beispiele, Recycling). 1079 Karten, Simulation pixelgleich. |

**Stand der Tests:** Bis Schritt 12 auf dem echten CYD getestet. Der Stand ab Schritt 13 läuft fehlerfrei in der PC-Simulation, auf dem echten Board aber noch nicht ausprobiert.
