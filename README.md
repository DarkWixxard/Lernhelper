# Lernhelper

Ein selbstgebautes Lerngerät mit Touch-Display für **Spanisch** und **Elektrotechnik**, gebaut mit ESP32, LVGL 9 und der Arduino IDE.

Das Projekt gibt es für **zwei verschiedene Displays**. Jedes hat seinen eigenen Ordner mit eigenem Code und eigener Dokumentation:

| Ordner | Board | Bildfläche | Dokumentation |
|---|---|---|---|
| [`CYD_2.8_Zoll/`](CYD_2.8_Zoll/) | ESP32-2432S028R („Cheap Yellow Display“), 2,8" | 5,7 × 4,3 cm, 320 × 240 Pixel | [DOKUMENTATION.md](CYD_2.8_Zoll/DOKUMENTATION.md) |
| [`Waveshare_4.3_Zoll/`](Waveshare_4.3_Zoll/) | Waveshare ESP32-S3-Touch-LCD-4.3, 4,3" | 9,4 × 5,6 cm, 800 × 480 Pixel | [DOKUMENTATION.md](Waveshare_4.3_Zoll/DOKUMENTATION.md) |

Dazu gibt es den Ordner [`Gemeinsam/`](Gemeinsam/) mit der `lv_conf.h`, die beide Projekte brauchen.

> **Wichtig:** Nur den Ordner des Boards öffnen, das du wirklich angeschlossen hast. Der Code des einen Boards läuft nicht auf dem anderen.

## Welche Datei öffne ich?

| Board | In der Arduino IDE öffnen |
|---|---|
| CYD 2,8" | `CYD_2.8_Zoll/Lernhelper_CYD/Lernhelper_CYD.ino` |
| Waveshare 4,3" | `Waveshare_4.3_Zoll/Lernhelper_Waveshare/Lernhelper_Waveshare.ino` |

## Was beide Projekte gemeinsam haben

- **LVGL 9.x**: Beide nutzen dieselbe LVGL-Installation.
- **`lv_conf.h`**: eine Datei für beide Projekte. Die fertige Datei liegt in [`Gemeinsam/lv_conf.h`](Gemeinsam/lv_conf.h). Einfach in den `libraries`-Ordner deines Sketchbooks kopieren, **neben** den Ordner `lvgl`:

  ```
  Arduino/libraries/
  ├── lvgl/
  └── lv_conf.h      ← hierhin
  ```

- **Seiten:** Hauptmenü, Spanisch, Elektrotechnik (Bauteilkarten mit Schaltzeichen).
  - **CYD:** Spanisch mit Untermenü (310 Vokabeln, 44 Sätze, 17 Grammatik-Themen), 14 Bauteile, Einstellungen (Lernen und Gerät, im Flash gespeichert), eigene Schrift mit Umlauten und spanischen Zeichen.
  - **Waveshare:** noch der erste Stand (6 Vokabeln, 2 Bauteile, ohne Umlaute).

## Vorschau

| CYD 2,8" | Waveshare 4,3" |
|---|---|
| ![CYD Menü](CYD_2.8_Zoll/bilder/1_menu.png) | ![Waveshare Menü](Waveshare_4.3_Zoll/bilder/1_menu.png) |
| ![CYD Spanisch](CYD_2.8_Zoll/bilder/3_spanisch_aufgedeckt.png) | ![Waveshare Spanisch](Waveshare_4.3_Zoll/bilder/3_spanisch_aufgedeckt.png) |
| ![CYD Elektrotechnik](CYD_2.8_Zoll/bilder/5_elektro_widerstand.png) | ![Waveshare Elektrotechnik](Waveshare_4.3_Zoll/bilder/5_elektro_widerstand.png) |

Die Bilder wurden auf dem PC mit dem echten Code und LVGL 9.2 gerendert. In Wirklichkeit ist das Waveshare-Bild gut doppelt so groß wie das CYD-Bild.

## Stand

Beide Projekte kompilieren ohne Fehler und laufen in der PC-Simulation. Auf echter Hardware sind sie **noch nicht getestet**.
