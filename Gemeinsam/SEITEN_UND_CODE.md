# Lernhelper Mechatronik – Seiten und Code (für beide Boards)

Diese Datei beschreibt alles, was beim **CYD 2,8"** und beim **Waveshare 4,3"** gleich ist: die Seiten, den Aufbau des Codes und wie man neue Inhalte einträgt.

Hardware, Einrichtung und Fehlersuche stehen in der Dokumentation des jeweiligen Boards:

- [CYD 2,8": DOKUMENTATION.md](../CYD_2.8_Zoll/DOKUMENTATION.md)
- [Waveshare 4,3": DOKUMENTATION.md](../Waveshare_4.3_Zoll/DOKUMENTATION.md)

**Stand:** Dezember 2026 (Branch `Mechatronik`)

---

## Inhalt

1. [Was das Gerät kann](#1-was-das-gerät-kann)
2. [Ein Code für zwei Displays](#2-ein-code-für-zwei-displays)
3. [Die Dateien](#3-die-dateien)
4. [Die Seiten](#4-die-seiten)
5. [Neue Inhalte eintragen](#5-neue-inhalte-eintragen)
6. [Wichtige Entscheidungen](#6-wichtige-entscheidungen)
7. [Wie der Code geprüft wurde](#7-wie-der-code-geprüft-wurde)

---

## 1. Was das Gerät kann

| Bereich | Unterseiten | Anzahl |
|---|---|---|
| **Maschinenelemente** | Achsen und Wellen, Fragen, Quiz, Führungen, Kupplungen, Fügen, Schrauben und Muttern, Fragen Fügen, Quiz, Löten/Kleben/Pressverband | 29 + 10 + 9 + 7 + 17 + 17 Lernkarten, 36 + 38 Fragen |
| **Toleranzen / Passungen** | Grundbegriffe, Toleranzangaben, Passungsarten, Grenzpassungen (mit Rechenbeispielen), Abkürzungen, Quiz | 45 Lernkarten, 27 Abkürzungen |
| **Gleichstrom** | Grundlagen, Gefahren/Sicherheit, Widerstandsschaltungen, Spannungsteiler, Leitung/Schutz, NTC/LDR/DMS, Leistung/Arbeit, Prüfungsaufgaben, Kondensator (AED), Fragen, Quiz | 90 Lernkarten, 41 Fragen |
| **IT-Systeme** | Grundlagen IT, Fragen, Quiz | 13 Lernkarten, 16 Fragen |
| **Steuerungstechnik** | Steuern und Schütz, Fragen, Quiz, Steuern und Regeln | 19 Lernkarten, 24 Fragen |
| **Pneumatik und Druck** | Druck, Pneumatik, Fragen, Quiz | 24 Lernkarten, 25 Fragen |
| **Wechselstrom** | Grundlagen, Oszilloskop, Effektivwert, Zeiger und Winkel, R, L und C, Leistung, Übungen, Formeln, Quiz | 63 Lernkarten, 24 Formeln |
| **Fertigungsorganisation** | Organisationsformen, Fragen, Quiz | 19 Lernkarten, 30 Fragen |
| **Fertigungsverfahren** | Bohren, Drehen, Fräsen, Biegen, Fragen, Quiz, Kunststoff formen, Keil und Spanen, Feilen und Sägen, Umformen und Schweißen | 109 Lernkarten, 72 Fragen |
| **Werkstoffe und Mathe** (Grundlagen) | Werkstoffe, Flächen, Fragen, Quiz, Stahl/NE/Kunststoff, Festigkeit, Stahlherstellung, Kunst- und Verbundstoffe | 69 Lernkarten, 61 Fragen |
| **Kräfte und Winkel** (Mechanik) | Winkelfunktionen, Kräfte, Hebelgesetz, Fragen, Quiz | 32 Lernkarten, 18 Fragen |
| **Politik und Gesellschaft** | Grundgesetz, Grundrechte, Quiz, Berufsausbildung, Arbeitsrecht, Fragen Arbeitsrecht, Quiz | 51 Lernkarten, 44 Karteikarten |
| **Einstellungen** | Lernen, Gerät | Abfragerichtung, Mischen, Gewusste überspringen, Auf Karte 1, Gewusst löschen, Helligkeit, Bildschirm aus, Button-Farbe, Touch kalibrieren, Info |

Die Inhalte kommen aus den Arbeitsblättern der Berufsschule: *Achsen und Wellen*, *Grundbegriffe an Passungen / Toleranzangaben*, *Passungsarten*, *Grenzpassungen*, *Führungen*, *Metallbalgkupplung / Kupplungsberechnung*, *AC-Modul Mechatroniker*, *Organisationsformen in der Produktion* (mit Tafelbild und Notiz) und *Grundgesetz / Grundrechte* (PuG), *Bohrwerkzeuge / Bohren*, *Drehen* (Drehmaschine, Drehverfahren, Schneidengeometrie, Spanungsgrößen, Schnittdaten), *Fräsen* (Verfahren, Werkzeuge, Zerspangrößen, Rechenübung), *Biegen / gestreckte Länge I und II*, *Fügen*, *Stationenlernen Schrauben*, *Werkstoffe und ihre Einteilung*, *Flächenberechnung*, *Stahlbezeichnungen*, *Nichteisenmetalle*, *Wiederholung Werkstoffe*, *Mechanische Spannung / Festigkeitsberechnung*, *Löten und Kleben*, *Pressverband*, *Kunststoffformgebung*, *Schweißverfahren*, *Umformen*, *Keil als Werkzeugschneide*, *Feilen*, *Sägen*, *Stahlherstellung*, *Winkelfunktionen*, *Kräfte und ihre Darstellung*, *Hebelgesetz*, *Grundlagenmodul Gleichstrom*, *Mappe Abteilungsfest* (Schutzeinrichtungen, Leitungen, NTC, LDR, DMS), *Brückenschaltung / Spannungsteiler*, *Projekt Kochplatte*, *Projekt AED (Kondensator)*, *Übung Leistung/Energiekosten/Wirkungsgrad*, *Ohmsches Gesetz*, *Grundlagen IT-Systeme* und *Steuerungstechnik (Schütz, Selbsthaltung, Wendeschütz, Zeitrelais, Stern-Dreieck)*, *Berufsbildungsgesetz*, *Duale Berufsausbildung*, *Jugendarbeitsschutzgesetz*, *Arbeitszeitgesetz*, *Bundesurlaubsgesetz* und *Arbeitsgerichtsbarkeit*, *Kündigung und Kündigungsschutz*, *Steuern und Regeln*, *Druck / Druckarten* und *Pneumatik (Verdichter, einfach wirkender Zylinder, Luftverbrauch, Kolbenkraft)*, *Thermoplaste*, *Duroplaste*, *Elastomere*, *Fragen zu Verbundstoffen* und *Handout Kunststoffformgebung*. Die Lücken der Arbeitsblätter sind als Text oder als Lösung zum Aufdecken ausgefüllt, alle Rechenaufgaben sind nachgerechnet, die Bilder sind neu gezeichnet (127 Zeichnungen).

In jedem Bereich öffnet die **Lupe oben rechts** eine Suchliste mit allen Karten des Bereichs.

Bei den Karteikarten kann man nach dem Aufdecken **„Gewusst“** oder **„Nochmal“** antippen. Das wird im Flash gespeichert, bleibt also auch nach dem Ausschalten erhalten.

Die Zahlen in den Menüs rechnet der Code selbst aus. Wer etwas einträgt, muss nirgends mitzählen.

---

## 2. Ein Code für zwei Displays

Alle Seiten-Dateien (`.cpp`, `screens.h`, `zeichnen.h`) sind in beiden Sketch-Ordnern **genau gleich**. Nur diese Dateien unterscheiden sich:

| Datei | CYD 2,8" | Waveshare 4,3" |
|---|---|---|
| `board.h` | 320 × 240 Pixel, `SKALIERUNG = 1`, Schriften 14 / 20 px | 800 × 480 Pixel, `SKALIERUNG = 2`, Schriften 28 / 40 px |
| `.ino` | TFT_eSPI, XPT2046, PWM für die Helligkeit | ESP32_Display_Panel, Hintergrundlicht nur an / aus |
| Schriften | `lernfont_14.c`, `lernfont_20.c`, `lerncode_14.c` | `lernfont_28.c`, `lernfont_40.c`, `lerncode_28.c` |
| Sonstiges | `User_Setup.h` (für TFT_eSPI) | `esp_panel_board_supported_conf.h` |

> **Wichtig:** Wenn du eine Seiten-Datei änderst, z. B. `bereich.cpp`, kopiere die Datei danach in den anderen Sketch-Ordner. Sonst haben die beiden Geräte unterschiedliche Inhalte.

### Punkte statt Pixel

Die Seiten rechnen nicht in Pixeln, sondern in **Punkten**. Eine Seite ist immer **240 Punkte hoch**.

| | CYD | Waveshare |
|---|---|---|
| 1 Punkt | 1 × 1 Pixel | 2 × 2 Pixel |
| Seite in Punkten (`BREITE` × `HOEHE`) | 320 × 240 | 400 × 240 |

Statt `lv_obj_set_pos()` benutzen die Seiten deshalb `setze_pos()`, `setze_groesse()`, `setze_breite()` und `setze_ausrichtung()`. Diese rechnen die Punkte mit `SKALIERUNG` aus `board.h` in Pixel um. Für Abstände, Strichstärken und Rundungen gibt es `px()`, z. B. `px(6)`.

Beim Waveshare ist die Seite etwas **breiter** (400 statt 320 Punkte). Alles, was mit `BREITE` gerechnet wird, nutzt diesen Platz automatisch. Texte brechen dort also später um.

---

## 3. Die Dateien

```
Lernhelper_CYD/  bzw.  Lernhelper_Waveshare/
├── *.ino                  ← Hardware (je Board verschieden)
├── board.h                ← Bildschirmgröße, Skalierung, Schriften (je Board verschieden)
├── screens.h              ← alles, was die Seiten gemeinsam brauchen
├── menu.cpp               ← Hauptmenü und Bausteine: Seite, Button, Untermenü, Leiste unten
├── bereich.cpp            ← Untermenü eines Bereichs, Suche, Quiz zu Karteikarten
├── inhalt.cpp             ← ALLE Inhalte (automatisch erzeugt, nicht von Hand ändern)
├── bilder_mechatronik.cpp ← die Zeichnungen (Wellen, Zapfen, Toleranzfelder ...)
├── bilder.h               ← Tabelle der Bildnamen
├── karten.cpp             ← Karteikarten zum Aufdecken mit Gewusst / Nochmal
├── lernkarten.cpp         ← Lernkarten mit Bild, Code, Text und Lösung (scrollbar)
├── auswahl.cpp            ← Quiz mit vier Antworten zur Auswahl
├── liste.cpp              ← Suchliste mit Suchfeld und Bildschirmtastatur
├── akku.cpp               ← Akkuanzeige (Spannung → Prozent, Anzeige im Hauptmenü)
├── zeichnen.h / .cpp      ← Linien, Kreise, Pfeile, Rechtecke, Schaltzeichen
├── einstellungen.cpp      ← Einstellungen, Kalibrieren, Info
└── lernfont_*.c, lerncode_*.c   ← Schriften (je Board verschieden)
```

### Die Bausteine

| Baustein | Datei | Aussehen | Benutzt von |
|---|---|---|---|
| **Bereich** (`Bereich`) | `bereich.cpp` | Untermenü mit einem Knopf pro Stapel, Lupe oben rechts | jeder Knopf im Hauptmenü |
| **Lernkarte** (`Lernstapel` mit `Thema`) | `lernkarten.cpp` | Titel oben, darunter Bild, Code-Kasten (für Formeln und Tabellen), Text und eine Lösung zum Antippen | Achsen und Wellen, Grundbegriffe, Toleranzangaben, Passungsarten, Grenzpassungen |
| **Karteikarte** (`Stapel`) | `karten.cpp` | Große blaue Karte: vorne die Frage, Antippen zeigt die Antwort in Gelb. Aufgedeckt gibt es „Nochmal“ und „Gewusst“. | Fragen, Abkürzungen |
| **Auswahl-Quiz** (`AuswahlQuiz`) | `auswahl.cpp` | Eine Frage, vier Antworten zum Antippen. Richtig wird grün, falsch rot. | Quiz zu den Karteikarten |
| **Suchliste** (`Liste`) | `liste.cpp` | Alle Karten eines Bereichs, mit Suchfeld. Antippen öffnet die Karte. | Lupe in jedem Bereich |

Ist eine Lernkarte länger als der Bildschirm, kann man den Inhalt mit dem Finger **nach oben schieben**. Rechts erscheint dann ein dünner grauer Balken. Untermenüs mit vielen Knöpfen kann man genauso schieben.

Jeder Stapel merkt sich, bei welcher Karte man war, auch wenn man zwischendurch ins Menü geht.

---

## 4. Die Seiten

Die Bilder stammen aus der PC-Simulation des CYD (320 × 240). Beim Waveshare sieht alles gleich aus, nur doppelt so scharf und etwas breiter.

### Hauptmenü und Bereich

![Hauptmenü](../CYD_2.8_Zoll/bilder/01_menu.png) ![Bereich](../CYD_2.8_Zoll/bilder/02_bereich.png)

Ein Knopf pro Bereich, dahinter **Einstellungen**. Kommen weitere Themen dazu, kann man die Knöpfe mit dem Finger nach oben schieben. Oben rechts steht der **Akkustand**, wenn ein Akku angeschlossen und `AKKU_PIN` in `board.h` eingetragen ist. Wie man den Akku anschließt, steht in [../Gehaeuse/ANLEITUNG.md](../Gehaeuse/ANLEITUNG.md) (Waveshare) und [../Gehaeuse/ANLEITUNG_CYD.md](../Gehaeuse/ANLEITUNG_CYD.md) (CYD).

### Lernkarten

![Achse: Belastung](../CYD_2.8_Zoll/bilder/03_lernkarte.png) ![Abgesetzte Welle](../CYD_2.8_Zoll/bilder/04_welle_abgesetzt.png)

![Toleranzfeld](../CYD_2.8_Zoll/bilder/05_toleranzfeld.png) ![Spielpassung](../CYD_2.8_Zoll/bilder/06_passungsart.png)

![Grenzpassung](../CYD_2.8_Zoll/bilder/07_grenzpassung.png) ![Rechenaufgabe mit Lösung](../CYD_2.8_Zoll/bilder/08_rechenaufgabe.png)

![Rundlaufprüfung](../CYD_2.8_Zoll/bilder/11_pruefung.png) ![Flach-V-Führung](../CYD_2.8_Zoll/bilder/15_fuehrung.png)

![Spule an Wechselspannung](../CYD_2.8_Zoll/bilder/16_phase_spule.png) ![Leistungsdreieck](../CYD_2.8_Zoll/bilder/17_leistungsdreieck.png)

![Gruppenfertigung](../CYD_2.8_Zoll/bilder/18_fertigung.png) ![Grundrechte](../CYD_2.8_Zoll/bilder/19_grundrechte.png)

![Spiralbohrer](../CYD_2.8_Zoll/bilder/20_spiralbohrer.png) ![Gestreckte Länge](../CYD_2.8_Zoll/bilder/21_gestreckte_laenge.png)

![Schraube](../CYD_2.8_Zoll/bilder/22_schraube.png) ![Gewindearten](../CYD_2.8_Zoll/bilder/23_gewindearten.png)

![Gegenlauf und Gleichlauf](../CYD_2.8_Zoll/bilder/24_gegenlauf.png) ![Werkstoffe](../CYD_2.8_Zoll/bilder/25_werkstoffe.png)

![Spannungs-Dehnungs-Diagramm](../CYD_2.8_Zoll/bilder/26_spannung_dehnung.png) ![Pressverband](../CYD_2.8_Zoll/bilder/27_pressverband.png)

![Schneidkeil](../CYD_2.8_Zoll/bilder/28_schneidkeil.png) ![Kräfteparallelogramm](../CYD_2.8_Zoll/bilder/29_parallelogramm.png)

![Hebelgesetz](../CYD_2.8_Zoll/bilder/30_hebel.png)

![Brückenschaltung](../CYD_2.8_Zoll/bilder/31_bruecke.png) ![NTC](../CYD_2.8_Zoll/bilder/32_ntc.png)

![Selbsthaltung](../CYD_2.8_Zoll/bilder/33_selbsthaltung.png) ![Kondensator](../CYD_2.8_Zoll/bilder/34_kondensator.png)

Farben in den Zeichnungen: **Blau** = Bohrung, Achse bzw. Strom, **Orange** = Welle, **Gelb** in Diagrammen = Spannung, **Rot** = Kräfte und Fehler, **Gelb** = das Wichtige. Formeln und Tabellen stehen im dunklen Kasten in einer Schrift mit gleich breiten Zeichen, damit die Spalten stimmen. Aufgaben haben unten „Tippen für die Lösung“.

### Karteikarten und Quiz

![Karteikarte](../CYD_2.8_Zoll/bilder/09_karteikarte.png) ![Quiz](../CYD_2.8_Zoll/bilder/10_quiz.png)

- Ist eine Karteikarte aufgedeckt, werden die Buttons unten zu **„✗ Nochmal“** (rot) und **„✓ Gewusst“** (grün). Beide gehen danach zur nächsten Karte.
- Gewusste Karten haben einen **grünen Rahmen**. Oben rechts steht, wie viele Karten im Stapel schon gewusst sind.
- Gespeichert wird 1 Bit pro Karte im Flash (`hw_daten_speichern` in der `.ino`), je Stapel unter einem eigenen Namen (z. B. `g0_2_fragen`).
- Das **Quiz** fragt die Vorderseiten der Karteikarten ab. Die drei falschen Antworten sind Rückseiten anderer Karten aus demselben Stapel. Unten links steht der Punktestand der Runde.

### Suchliste

![Suchliste](../CYD_2.8_Zoll/bilder/12_suche.png)

- Die **Lupe** oben rechts in einem Bereich öffnet eine Liste aller Karten des Bereichs, rechts grau der Stapel, aus dem sie kommt.
- **Suchfeld antippen:** Eine Tastatur erscheint, die Liste wird bei jedem Buchstaben gefiltert. Groß/klein und Umlaute sind egal: „uber“ findet „Übermaß“.
- **Eintrag antippen:** Die Karte öffnet sich genau dort. **„<“** führt zurück in die Liste.

### Einstellungen

![Gerät](../CYD_2.8_Zoll/bilder/13_geraet.png) ![Info](../CYD_2.8_Zoll/bilder/14_info.png)

| Bereich | Einstellung | Was sie macht |
|---|---|---|
| **Lernen** | Zuerst Deutsch zeigen | Bei den Abkürzungen steht zuerst die Bedeutung, gefragt ist die Abkürzung |
| | Zufällige Reihenfolge | Karteikarten gemischt |
| | Gewusste überspringen | „Weiter“ und „Zurück“ lassen gewusste Karten aus. Sind alle gewusst, steht „Alles gewusst!“ da. |
| | Auf Karte 1 | Alle Stapel wieder ab Karte 1 (die Gewusst-Markierungen bleiben) |
| | Gewusst löschen | Alle Gewusst-Markierungen löschen. Zur Sicherheit zweimal antippen („Wirklich?“). |
| **Gerät** | Helligkeit | nur CYD, 10 bis 100 % |
| | Bildschirm aus | nach 1, 2, 5 oder 10 Minuten; Antippen weckt, ohne einen Button auszulösen |
| | Button-Farbe | Rot, Blau, Grün, Orange, Lila, Grau |
| | Touch kalibrieren | nur CYD |
| | Info | Karten pro Bereich, wie viele Karten gewusst sind, Akku, Board, freier Speicher, LVGL-Version |

---

## 5. Neue Inhalte eintragen

**Inhalte werden nur noch als Textdateien geschrieben**, in `SD_Version/SD-Karte/`. Das Format steht in [SD_Version/README.md](../SD_Version/README.md#eigene-inhalte-schreiben). Danach:

```
python3 SD_Version/Werkzeuge/pruefen.py
python3 SD_Version/Werkzeuge/flash_inhalt.py
```

Das erste Skript prüft die Dateien (unbekannte Bilder, Zeichen, die die Schrift nicht kennt, zu lange Titel und Code-Zeilen). Das zweite schreibt `inhalt.cpp` in **beide** Sketch-Ordner. Damit hat der normale Lernhelper genau dieselben Inhalte wie die SD-Karte.

- **Neuer Bereich im Hauptmenü:** neuer Ordner, z. B. `03_pneumatik/`, mit `_titel.txt`.
- **Neuer Stapel:** neue Datei im Ordner, z. B. `3_lager.txt` mit `art: lernkarten` oder `art: karteikarten` (mit `quiz: QUIZ` gibt es dazu ein Quiz).
- **Neues Bild:** Funktion in `bilder_mechatronik.cpp` schreiben (Fläche 280 × 110 Punkte) und unten in die Tabelle eintragen. Die Datei ist in allen vier Sketch-Ordnern gleich, also überall hin kopieren. Danach `python3 SD_Version/Werkzeuge/bilder_liste.py`.

> **Wichtig bei Karteikarten:** Neue Karten immer **hinten** anfügen. Gespeichert wird pro Karte nur ein Bit „gewusst“, in der Reihenfolge der Datei.
>
> Die Schrift enthält nur bestimmte Zeichen: ASCII, Umlaute und Latin-1 (Ø ± ° ² µ × û î …) sowie Δ Ω, alle griechischen Kleinbuchstaben α bis ω, ∞ ∑ ← → ↑ ↓ ≈ ≤ ≥ ≠ √ – „ “ •. Ein Minuszeichen ist das normale `-`. Im Code-Kasten gibt es nur ASCII, Latin-1 und Pfeile (kein `–`).

Was es (noch) nur in der SD-Version gibt: Unterordner im Bereich und `art: bauteile`. `flash_inhalt.py` überspringt sie mit einem Hinweis.

---

## 6. Wichtige Entscheidungen

### Eigene Schriften

Die eingebauten LVGL-Schriften kennen nur A–Z. Deshalb gibt es eigene, erzeugt mit [lv_font_conv](https://github.com/lvgl/lv_font_conv):

| Schrift | Inhalt | CYD | Waveshare |
|---|---|---|---|
| `lernfont` | Montserrat mit ä ö ü ß, á é í ó ú ñ ¿ ¡, Ω Δ, alle griechischen Kleinbuchstaben α bis ω, µ °, → ≈ ≤ ≥ ≠ √ „ “ – … | 14 und 20 px | 28 und 40 px |
| `lerncode` | DejaVu Sans Mono, alle Zeichen gleich breit | 14 px | 28 px |

Fehlt ein Zeichen in der Schrift, erscheint ein leeres Kästchen. Die genauen Einstellungen stehen oben in jeder Schrift-Datei (Zeile `Opts`). Mit diesen Einstellungen und `npx github:lvgl/lv_font_conv` lässt sich eine Schrift neu erzeugen; im Branch `Mechatronik` kamen so alle griechischen Kleinbuchstaben dazu (für tan δ, die Winkel am Bohrer und am Drehmeißel).

### Linien werden umgerechnet gespeichert

`lv_line_set_points()` merkt sich nur einen **Zeiger** auf die Punkte. Die Punkte müssen also so lange im Speicher bleiben, wie die Linie zu sehen ist. `zeichnen.cpp` kopiert deshalb alle Punkte, schon in Pixel umgerechnet, in einen festen Speicher (`PUNKTE_MAX` = 1200 Punkte). Bei jedem neuen Bild wird er wieder von vorne benutzt.

### Alte Seiten werden verzögert gelöscht

`show_screen()` löscht die alte Seite mit `lv_obj_delete_async()`. Der Seitenwechsel passiert in der Klick-Funktion eines Buttons, der noch **auf der alten Seite** liegt. Sofortiges Löschen würde ihn entfernen, während LVGL ihn noch benutzt.

### Theme beim Waveshare

LVGL berechnet Abstände, Schalter- und Reglergrößen aus der **Punktdichte (DPI)** des Displays. Beim Waveshare wird sie in der `.ino` verdoppelt und das Theme neu erzeugt. Sonst wären Schalter und Schieberegler im Verhältnis zur doppelt großen Schrift winzig.

### Inhalte nur einmal schreiben

Die Inhalte stehen nur in den Textdateien in `SD_Version/SD-Karte/`. Für den normalen Lernhelper erzeugt `SD_Version/Werkzeuge/flash_inhalt.py` daraus `inhalt.cpp` (nur Daten). Die Bedienung (`bereich.cpp`) ist allgemein und muss für neue Themen nicht geändert werden. So können Flash- und SD-Version nicht auseinanderlaufen.

### Bilder werden mit dem Bild verschoben

Auf dem Waveshare ist die Fläche für Bilder breiter als die 280 Punkte eines Bildes. `lernkarten.cpp` setzt das Bild deshalb mit `zeichnung_verschieben()` in die Mitte. Alles, was ein Bild zeichnet, muss über die Funktionen aus `zeichnen.h` gehen (auch farbige Felder: `rechteck()` und danach umfärben), sonst wird es nicht mitverschoben.

---

## 7. Wie der Code geprüft wurde

Alle vier Programme (CYD und Waveshare, normal und SD-Version) wurden auf dem PC mit **LVGL 9.2** und einem Ersatz für die Hardware übersetzt (ohne Warnungen) und ausgeführt. Die SD-Version liest dabei die Textdateien direkt aus `SD_Version/SD-Karte/`. Ein Testprogramm

1. öffnet jeden Bereich und jeden Stapel über die echten Knöpfe,
2. blättert durch **jede einzelne Karte** (1079 Karten), deckt jede Lösung auf und schiebt den Inhalt bis ganz nach unten,
3. öffnet beide Quiz und beantwortet eine Frage,
4. öffnet die Suchliste und die Einstellungen,
5. macht von allem Bilder. Die Bilder wurden angeschaut (Zeichnungen, abgeschnittene Titel, Überlappungen).

Die Bilder des normalen Lernhelpers und der SD-Version sind **pixelgleich**. Die Bilder in dieser Datei stammen aus diesem Test.

Nicht geprüft werden kann so die echte Hardware: Display-Ansteuerung, Touch und Speichern im Flash. Das zeigt erst der Test auf dem Gerät. Der Hardware-Code (`.ino`, `board.h`) ist gegenüber dem `main`-Branch bis auf Kommentare unverändert.
