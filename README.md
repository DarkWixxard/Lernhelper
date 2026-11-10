# Lernhelper

Ein selbstgebautes Lerngerät mit Touch-Display für **Spanisch**, **Englisch**, **Elektrotechnik**, **Informatik**, **Python**, **Bash**, **Mikrocontroller** und **Java** (mit Minecraft-Modding), gebaut mit ESP32, LVGL 9 und der Arduino IDE.

Das Projekt gibt es für **zwei verschiedene Displays**. Jedes hat seinen eigenen Ordner mit eigenem Code und eigener Dokumentation:

| Ordner | Board | Bildfläche | Dokumentation |
|---|---|---|---|
| [`CYD_2.8_Zoll/`](CYD_2.8_Zoll/) | ESP32-2432S028R („Cheap Yellow Display“), 2,8" | 5,7 × 4,3 cm, 320 × 240 Pixel | [DOKUMENTATION.md](CYD_2.8_Zoll/DOKUMENTATION.md) |
| [`Waveshare_4.3_Zoll/`](Waveshare_4.3_Zoll/) | Waveshare ESP32-S3-Touch-LCD-4.3, 4,3" | 9,4 × 5,6 cm, 800 × 480 Pixel | [DOKUMENTATION.md](Waveshare_4.3_Zoll/DOKUMENTATION.md) |

Für beide Boards gibt es ein **Gehäuse mit Akku** zum Mitnehmen: 3D-Modell, Einkaufsliste und Bauanleitung im Ordner `Gehaeuse/`, für das [Waveshare](Gehaeuse/ANLEITUNG.md) und das [CYD](Gehaeuse/ANLEITUNG_CYD.md).

Dazu gibt es den Ordner [`Gemeinsam/`](Gemeinsam/) mit der `lv_conf.h`, die beide Projekte brauchen, und der Beschreibung aller Seiten: [SEITEN_UND_CODE.md](Gemeinsam/SEITEN_UND_CODE.md).

> **Wichtig:** Nur den Ordner des Boards öffnen, das du wirklich angeschlossen hast. Der Code des einen Boards läuft nicht auf dem anderen.

### SD-Karten-Version

Im Ordner [`SD_Version/`](SD_Version/) gibt es ein **eigenes zweites Projekt**: Dort liegen alle Inhalte als Textdateien auf der **microSD-Karte**, im Flash ist nur das Programm, das sie liest. Neue Vokabeln oder Themen braucht man dann nicht mehr zu kompilieren, man ändert nur die Dateien auf der Karte. Anleitung und Dateiformat: [SD_Version/README.md](SD_Version/README.md). Das normale Projekt oben bleibt davon unberührt.

## Welche Datei öffne ich?

| Board | In der Arduino IDE öffnen |
|---|---|
| CYD 2,8" | `CYD_2.8_Zoll/Lernhelper_CYD/Lernhelper_CYD.ino` |
| Waveshare 4,3" | `Waveshare_4.3_Zoll/Lernhelper_Waveshare/Lernhelper_Waveshare.ino` |

## Was beide Projekte gemeinsam haben

- **Dieselben Seiten:** Alle Seiten-Dateien (`screens.h`, `zeichnen.h` und alle `.cpp`) sind in beiden Sketch-Ordnern **genau gleich**. Unterschiedlich sind nur `board.h`, die `.ino` und die Schriften. Wer eine Seite ändert, kopiert die Datei in den anderen Ordner.
- **LVGL 9.x:** Beide nutzen dieselbe LVGL-Installation.
- **`lv_conf.h`**: eine Datei für beide Projekte. Die fertige Datei liegt in [`Gemeinsam/lv_conf.h`](Gemeinsam/lv_conf.h). Einfach in den `libraries`-Ordner deines Sketchbooks kopieren, **neben** den Ordner `lvgl`:

  ```
  Arduino/libraries/
  ├── lvgl/
  └── lv_conf.h      ← hierhin
  ```

- **Inhalte:**

  | Bereich | Inhalt |
  |---|---|
  | Spanisch | 1070 Vokabeln, 277 Sätze, 40 Grammatik-Themen, Vokabel-Quiz mit 4 Antworten |
  | Englisch | 959 Vokabeln (auch Technik-Englisch), 182 Alltagssätze, 41 Grammatik-Themen, Vokabel-Quiz |
  | Elektrotechnik | 71 Bauteile mit Schaltzeichen und Quiz, 23 Schnittstellen (UART, I2C, SPI, CAN, USB, WLAN …), 36 Übungsschaltungen mit Lösung, 25 Karten Operationsverstärker, 28 Karten MOSFET (alle Arten), Oszilloskop: 33 Karten Grundlagen und 25 Karten „Bauteile messen“ |
  | Informatik | 147 Karten: Zahlensysteme, Register, Netzwerk-Topologien, IPv4, IPv6, MAC-Adressen, Grundlagen (EVA, Von-Neumann, Logik, OSI, TCP/UDP, Verschlüsselung …), viele mit Übung und Lösung |
  | Python | 162 Befehle, 68 Themen mit Beispielcode, 44 Quizfragen, 36 häufig verwendete Bibliotheken |
  | Bash | 150 Befehle, 43 Skripte mit Erklärung, 33 Quizfragen (mit echter Bash geprüft) |
  | Mikrocontroller | 142 Karten: Grundlagen (GPIO, ADC, PWM, Interrupts …), Arduino, ESP32, Raspberry Pi und Pico |
  | Java | 127 Befehle, 33 Themen mit Beispielcode, 32 Quizfragen. Unterpunkt **Minecraft Forge** (146 Karten): Modding für Minecraft 1.20.1 mit Forge 47 (Einrichten, Grundlagen, Items, Blöcke, JSON-Ressourcen, Events und Befehle, Fortgeschrittenes, 44 Begriffe) und was sich für Minecraft 26.3 mit Forge 66 ändert (mit Vergleich zu NeoForge) |
  | Suchen | Lupe in jedem Menü: Liste aller Einträge mit Suchfeld, Antippen öffnet die Karte |
  | Akku | Akkustand im Hauptmenü (Spannungsteiler an einem Analog-Pin) |
  | Lernfortschritt | „Gewusst“ / „Nochmal“ auf jeder Karteikarte, im Flash gespeichert, gewusste Karten überspringen |
  | Einstellungen | Abfragerichtung, Mischen, Zurücksetzen, Helligkeit (nur CYD), Bildschirm aus, Button-Farbe, Touch kalibrieren (nur CYD), Info |

## Vorschau

| CYD 2,8" | Waveshare 4,3" |
|---|---|
| ![CYD Menü](CYD_2.8_Zoll/bilder/01_menu.png) | ![Waveshare Menü](Waveshare_4.3_Zoll/bilder/01_menu.png) |
| ![CYD Schaltung](CYD_2.8_Zoll/bilder/13_schaltung_led.png) | ![Waveshare Schaltung](Waveshare_4.3_Zoll/bilder/13_schaltung_led.png) |
| ![CYD Python](CYD_2.8_Zoll/bilder/17_python_thema.png) | ![Waveshare Python](Waveshare_4.3_Zoll/bilder/17_python_thema.png) |

Die Bilder wurden auf dem PC mit dem echten Code und LVGL 9.2 gerendert. In Wirklichkeit ist das Waveshare-Bild gut doppelt so groß wie das CYD-Bild.

## Stand

Beide Projekte kompilieren ohne Fehler und laufen in der PC-Simulation. Ein Testprogramm blättert dort durch jede Karte und prüft, ob Texte abgeschnitten werden oder sich überdecken: 0 Fehler. Auf echter Hardware lief der vorherige Stand auf beiden Boards. Der aktuelle Stand ist dort noch nicht getestet.
