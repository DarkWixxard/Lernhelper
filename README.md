# Lernhelper Mechatronik

Ein selbstgebautes Lerngerät mit Touch-Display für die Ausbildung zum **Mechatroniker**, gebaut mit ESP32, LVGL 9 und der Arduino IDE.

> Das ist der Branch **`Mechatronik`**. Der Code (Bedienung, Hardware, Gehäuse) ist derselbe wie im `main`-Branch, die Inhalte sind aber neu: nur Themen für Mechatroniker, erstellt aus den Arbeitsblättern der Berufsschule. Weitere Themen kommen dazu.

Das Projekt gibt es für **zwei verschiedene Displays**. Jedes hat seinen eigenen Ordner mit eigenem Code und eigener Dokumentation:

| Ordner | Board | Bildfläche | Dokumentation |
|---|---|---|---|
| [`CYD_2.8_Zoll/`](CYD_2.8_Zoll/) | ESP32-2432S028R („Cheap Yellow Display“), 2,8" | 5,7 × 4,3 cm, 320 × 240 Pixel | [DOKUMENTATION.md](CYD_2.8_Zoll/DOKUMENTATION.md) |
| [`Waveshare_4.3_Zoll/`](Waveshare_4.3_Zoll/) | Waveshare ESP32-S3-Touch-LCD-4.3, 4,3" | 9,4 × 5,6 cm, 800 × 480 Pixel | [DOKUMENTATION.md](Waveshare_4.3_Zoll/DOKUMENTATION.md) |

Für beide Boards gibt es ein **Gehäuse mit Akku** zum Mitnehmen: 3D-Modell, Einkaufsliste und Bauanleitung im Ordner `Gehaeuse/`, für das [Waveshare](Gehaeuse/ANLEITUNG.md) und das [CYD](Gehaeuse/ANLEITUNG_CYD.md).

Dazu gibt es den Ordner [`Gemeinsam/`](Gemeinsam/) mit der `lv_conf.h`, die beide Projekte brauchen, und der Beschreibung aller Seiten: [SEITEN_UND_CODE.md](Gemeinsam/SEITEN_UND_CODE.md).

> **Wichtig:** Nur den Ordner des Boards öffnen, das du wirklich angeschlossen hast. Der Code des einen Boards läuft nicht auf dem anderen.

### SD-Karten-Version

Im Ordner [`SD_Version/`](SD_Version/) gibt es ein **eigenes zweites Projekt**: Dort liegen alle Inhalte als Textdateien auf der **microSD-Karte**, im Flash ist nur das Programm, das sie liest. Anleitung und Dateiformat: [SD_Version/README.md](SD_Version/README.md).

**Die Inhalte werden nur einmal geschrieben**, als Textdateien in [`SD_Version/SD-Karte/`](SD_Version/SD-Karte/). Für das normale Projekt macht `python3 SD_Version/Werkzeuge/flash_inhalt.py` daraus die Datei `inhalt.cpp` (für beide Boards). So haben beide Versionen immer dieselben Karten.

## Welche Datei öffne ich?

| Board | In der Arduino IDE öffnen |
|---|---|
| CYD 2,8" | `CYD_2.8_Zoll/Lernhelper_CYD/Lernhelper_CYD.ino` |
| Waveshare 4,3" | `Waveshare_4.3_Zoll/Lernhelper_Waveshare/Lernhelper_Waveshare.ino` |

## Was beide Projekte gemeinsam haben

- **Dieselben Seiten:** Alle Seiten-Dateien (`screens.h`, `zeichnen.h`, `bilder.h` und alle `.cpp`) sind in beiden Sketch-Ordnern **genau gleich**. Unterschiedlich sind nur `board.h`, die `.ino` und die Schriften.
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
  | Maschinenelemente | **Achsen und Wellen:** 29 Lernkarten mit Zeichnungen (Achse oder Welle, Biegung und Torsion, Wellenarten, Durchmesser und Übergänge, Zapfen, Fehlbewegungen, Prüfungen, Achsenarten, Fallbeispiel Förderband). **Führungen** (10: Flach-, Schwalbenschwanz-, Flach-V- und Rundführung, offen und geschlossen). **Kupplungen** (9: Metallbalgkupplung, Lamellenkupplung mit Berechnung). **Fügen** (7), **Schrauben und Muttern** (17: Teile, Gewinde, Kopfformen, Normbezeichnung, Festigkeitsklassen, Muttern, Sicherungen), **Löten, Kleben, Pressverband** (17, mit Fügetemperatur-Berechnung). 36 + 38 Fragen, zwei Quiz |
  | Toleranzen / Passungen | **Grundbegriffe**, **Toleranzangaben** (ISO 2768, ISO 286, Form und Lage, Fertigungsmaß), **Passungsarten**, **Grenzpassungen** mit Rechenbeispielen, 27 Abkürzungen als Karteikarten, Quiz |
  | Gleichstrom | Grundlagenmodul, Abteilungsfest, Kochplatte: Grundlagen mit Messfehler (12), Gefahren und Sicherheitsregeln (5), Widerstandsschaltungen mit Ohm-Messübung (13), Spannungsteiler und Brücke (7), Leitung und Schutzeinrichtungen (12), NTC/LDR/DMS (5), Leistung, Arbeit, Wirkungsgrad, Energiekosten (16), Prüfungsaufgaben (9), **Kondensator (AED)** (11: Aufbau, Kapazität, Platten, Schaltungen, Zeitkonstante, AED-Aufgaben), 41 Fragen, Quiz |
  | IT-Systeme | Hardware, EVA, Schnittstellen, Zahlensysteme mit Umrechnungen, Host/Switch/Router, Topologien, MAC- und IP-Adresse, Ping (13), 16 Fragen, Quiz |
  | Steuerungstechnik | Steuern, VPS/SPS, Schütz, Kontaktbezeichnung, Rolltor, Tippbetrieb, Selbsthaltung, Drahtbruchsicherheit, Wendeschütz, Folgeschaltung, Zeitrelais, Stern-Dreieck (15), Steuern und Regeln (4), 24 Fragen, Quiz |
  | Pneumatik und Druck | Druck, Druckeinheiten, Druckarten, Messgeräte mit Rechenübungen (9), Pneumatik-Einführung, Drosselrückschlagventil, Drucklufterzeugung und -netz, Verdichter, einfach und doppelt wirkender Zylinder, Luftverbrauch, Kolbenkraft mit allen Rechenübungen (15), 25 Fragen, Quiz |
  | Wechselstrom | AC-Modul: Erzeugung und Kenngrößen, Oszilloskop, Effektivwert, Zeiger, Kreisfrequenz, Sinus und Cosinus, R, L und C an Wechselspannung, reale Spule und realer Kondensator, Phasenwinkel, Wirk-, Blind- und Scheinleistung, 16 Übungen mit Lösung, 24 Formeln als Karteikarten, Quiz |
  | Fertigungsorganisation | Einzel-, Serien-, Massenfertigung, Lager-, Auftrags-, Mischfertigung, Werkstatt-, Fließ- und Gruppenfertigung, Einflussfaktoren, Layout (19 Lernkarten), 30 Fragen, Quiz |
  | Fertigungsverfahren | **Bohren** (16 Lernkarten), **Drehen** (25: Drehmaschine, Drehverfahren, Schneidengeometrie, Spanungsgrößen, Werkzeuge, Schnittdaten mit Rechenübungen, Arbeitsplan), **Fräsen** (20: Fräsmaschine, Bewegungen, Gegen-/Gleichlauf, Fräsverfahren, Werkzeuge, Kenngrößen, 4 Rechenübungen), **Biegen** (12: Mindestbiegeradius, Biegeverfahren, gestreckte Länge, Methodenwahl r/s, Ausgleichswert, 5 Aufgaben), **Kunststoff formen** (7: Spritzgießen, Extrudieren, Formpressen, Hohlkörperblasen, Kalandrieren, 3D-Druck), **Keil und Spanen** (12: Kräfte am Keil, Winkel am Schneidkeil), **Feilen und Sägen** (10), **Umformen und Schweißen** (7: DIN 8582, E-Hand, MAG/MIG), 66 Fragen, Quiz |
  | Werkstoffe und Mathe | Einteilung der Werkstoffe (8 Lernkarten), Flächenberechnung (5), **Stahl, NE-Metalle, Kunststoffe** (16: Stahlbezeichnungen, Aluminium- und Kupferbezeichnungen, Kunststoffgruppen, Verbundwerkstoffe), **Festigkeit** (12: Belastungsarten, Spannung, elastisch/plastisch, Re, Rm, Sicherheit, Kette am Werkstattkran), **Stahlherstellung** (9: Sinteranlage bis Strangguss, Elektrostahl), **Kunst- und Verbundstoffe** (15: Thermoplaste mit Struktur, Erwärmung und Beispielen, Duroplaste, Elastomere, GFK/CFK, Faserverbund-Herstellung), 61 Fragen, Quiz |
  | Kräfte und Winkel | **Winkelfunktionen** (11: sin, cos, tan, Pythagoras, Übungen), **Kräfte** (10: Gewichtskraft, Darstellung, Zusammensetzen, Parallelogramm, Zerlegung, Weihnachtsstern), **Hebelgesetz** (11, mit allen 9 Aufgaben), 18 Fragen, Quiz |
  | Politik und Gesellschaft | Grundgesetz: Menschen- und Staatsbild, Freiheits-, Schutz- und Gleichheitsrechte, Ewigkeitsklausel, Karikaturen, Fragen zum Weiterdenken (16 Lernkarten), 17 Grundrechte als Karteikarten, Quiz. **Berufsausbildung** (14: duales System, BBiG, Vertrag, Pflichten, Probezeit, Kündigung, Übungsfälle), **Arbeitsrecht** (21: Jugendarbeitsschutz, Arbeitszeitgesetz, Bundesurlaubsgesetz, Arbeits- und Sozialgericht, Kündigung und Kündigungsschutz), 27 Fragen, Quiz |
  | Suchen | Lupe in jedem Bereich: Liste aller Karten mit Suchfeld, Antippen öffnet die Karte |
  | Akku | Akkustand im Hauptmenü (Spannungsteiler an einem Analog-Pin) |
  | Lernfortschritt | „Gewusst“ / „Nochmal“ auf jeder Karteikarte, im Flash gespeichert, gewusste Karten überspringen |
  | Einstellungen | Abfragerichtung, Mischen, Zurücksetzen, Helligkeit (nur CYD), Bildschirm aus, Button-Farbe, Touch kalibrieren (nur CYD), Info |

## Vorschau

| CYD 2,8" | Waveshare 4,3" |
|---|---|
| ![CYD Menü](CYD_2.8_Zoll/bilder/01_menu.png) | ![Waveshare Menü](Waveshare_4.3_Zoll/bilder/01_menu.png) |
| ![CYD Achse](CYD_2.8_Zoll/bilder/03_lernkarte.png) | ![Waveshare Achse](Waveshare_4.3_Zoll/bilder/03_lernkarte.png) |
| ![CYD Toleranzfeld](CYD_2.8_Zoll/bilder/05_toleranzfeld.png) | ![Waveshare Toleranzfeld](Waveshare_4.3_Zoll/bilder/05_toleranzfeld.png) |
| ![CYD Spule](CYD_2.8_Zoll/bilder/16_phase_spule.png) | ![Waveshare Spule](Waveshare_4.3_Zoll/bilder/16_phase_spule.png) |

Die Bilder wurden auf dem PC mit dem echten Code und LVGL 9.2 gerendert. In Wirklichkeit ist das Waveshare-Bild gut doppelt so groß wie das CYD-Bild.

## Stand

Alle vier Programme (CYD und Waveshare, normal und SD-Version) kompilieren auf dem PC gegen LVGL 9.2 ohne Warnungen und laufen in der PC-Simulation: Ein Testprogramm blättert durch jede Karte, deckt jede Lösung auf und macht Bilder. Normal- und SD-Version zeigen pixelgleiche Bilder. Auf echter Hardware lief der Stand des `main`-Branch; der Hardware-Code ist hier unverändert, die neuen Inhalte sind dort aber noch nicht getestet.
