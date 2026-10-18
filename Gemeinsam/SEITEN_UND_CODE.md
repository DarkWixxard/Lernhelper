# Lernhelper – Seiten und Code (für beide Boards)

Diese Datei beschreibt alles, was beim **CYD 2,8"** und beim **Waveshare 4,3"** gleich ist: die Seiten, den Aufbau des Codes und wie man neue Inhalte einträgt.

Hardware, Einrichtung und Fehlersuche stehen in der Dokumentation des jeweiligen Boards:

- [CYD 2,8": DOKUMENTATION.md](../CYD_2.8_Zoll/DOKUMENTATION.md)
- [Waveshare 4,3": DOKUMENTATION.md](../Waveshare_4.3_Zoll/DOKUMENTATION.md)

**Stand:** Oktober 2026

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
| **Spanisch** | Vokabeln, Sätze, Grammatik | 693 Vokabeln, 123 Sätze, 40 Grammatik-Themen |
| **Elektrotechnik** | Bauteile, Schnittstellen, Übungsschaltungen | 44 Bauteile, 23 Schnittstellen, 18 Schaltungen |
| **Python** | Befehle, Themen, Quiz | 89 Befehle, 34 Themen, 44 Quizfragen |
| **Einstellungen** | Lernen, Gerät | Abfragerichtung, Mischen, Zurücksetzen, Helligkeit, Bildschirm aus, Button-Farbe, Touch kalibrieren, Info |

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

> **Wichtig:** Wenn du eine Seiten-Datei änderst, z. B. eine Vokabel in `spanisch.cpp` einträgst, kopiere die Datei danach in den anderen Sketch-Ordner. Sonst haben die beiden Geräte unterschiedliche Inhalte.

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
├── *.ino               ← Hardware (je Board verschieden)
├── board.h             ← Bildschirmgröße, Skalierung, Schriften (je Board verschieden)
├── screens.h           ← alles, was die Seiten gemeinsam brauchen
├── menu.cpp            ← Hauptmenü und Bausteine: Seite, Button, Untermenü, Leiste unten
├── karten.cpp          ← Karteikarten zum Aufdecken (Vokabeln, Sätze, Python-Befehle)
├── lernkarten.cpp      ← Lernkarten mit Bild, Code, Text und Lösung (scrollbar)
├── zeichnen.h / .cpp   ← Linien, Kreise, Pfeile und Schaltzeichen
├── spanisch.cpp        ← Vokabeln, Sätze, Grammatik
├── elektrotechnik.cpp  ← Untermenü Elektrotechnik
├── bauteile.cpp        ← Bauteile mit Schaltzeichen
├── schnittstellen.cpp  ← UART, I2C, SPI, CAN, USB, WLAN, ...
├── schaltungen.cpp     ← Übungsschaltungen mit Aufgabe und Lösung
├── python.cpp          ← Python-Befehle, Themen, Quiz
├── einstellungen.cpp   ← Einstellungen, Kalibrieren, Info
└── lernfont_*.c, lerncode_*.c   ← Schriften (je Board verschieden)
```

### Die zwei Kartenarten

Fast alle Inhalte laufen über zwei Bausteine. So sieht jede Seite gleich aus, und neue Bereiche brauchen kaum eigenen Code.

| Baustein | Datei | Aussehen | Benutzt von |
|---|---|---|---|
| **Karteikarte** (`Stapel`) | `karten.cpp` | Große blaue Karte: vorne ein Wort, Antippen zeigt die Rückseite in Gelb | Vokabeln, Sätze, Python-Befehle |
| **Lernkarte** (`Lernstapel`) | `lernkarten.cpp` | Titel oben, darunter Bild, Code-Kasten, Text und eine Lösung, die man erst antippen muss | Grammatik, Schnittstellen, Schaltungen, Python-Themen, Quiz |

Ist eine Lernkarte länger als der Bildschirm, kann man den Inhalt mit dem Finger **nach oben schieben**. Rechts erscheint dann ein dünner grauer Balken.

Jeder Stapel merkt sich, bei welcher Karte man war, auch wenn man zwischendurch ins Menü geht.

---

## 4. Die Seiten

Die Bilder stammen aus der PC-Simulation des CYD (320 × 240). Beim Waveshare sieht alles gleich aus, nur doppelt so scharf und etwas breiter.

### Hauptmenü

![Hauptmenü](../CYD_2.8_Zoll/bilder/01_menu.png)

### Spanisch

![Spanisch](../CYD_2.8_Zoll/bilder/02_spanisch.png) ![Vokabel](../CYD_2.8_Zoll/bilder/03_vokabel.png)

![Satz](../CYD_2.8_Zoll/bilder/04_satz.png) ![Grammatik](../CYD_2.8_Zoll/bilder/05_grammatik.png)

- **Vokabeln** (693) und **Sätze** (123): Karte antippen deckt die Übersetzung auf. Mit Akzenten, ñ, ¿ und ¡.
- Themen der Vokabeln: Begrüßung, Zahlen, Farben, Familie, Tiere, Essen, Körper, Kleidung, Zu Hause, Schule, Verben, Adjektive, Zeit, Wetter, Stadt und Reisen, Freizeit, Berufe, **Technik** (Strom, Spannung, Schalter, programmieren ...), Fragewörter, Gefühle.
- **Grammatik** (40): Artikel, ser / estar, tener, ir, Verben auf -ar / -er / -ir, Plural, Adjektive, Verneinung, Fragen, gustar, Possessiv, hay, Uhrzeit, Zahlen bis 100, reflexive Verben, Stammwechsel (e → ie, o → ue, e → i), besondere yo-Formen, Zukunft mit ir a, estar + Gerundium, Perfekt, Indefinido (regelmäßig und Ausnahmen), Imperfecto, Indefinido oder Imperfecto, Objektpronomen, Imperativ, Vergleiche, muy / mucho, por / para, este / ese / aquel, Datum, doler, Aussprache.

### Elektrotechnik

![Elektrotechnik](../CYD_2.8_Zoll/bilder/06_elektro.png) ![Transistor](../CYD_2.8_Zoll/bilder/07_bauteil_transistor.png)

**Bauteile (44):** Jede Karte zeigt Schaltzeichen (DIN EN 60617), Formelzeichen, Einheit, Formel und Erklärung.

| Gruppe | Bauteile |
|---|---|
| Widerstände | Widerstand, Potentiometer, NTC, PTC, LDR, Varistor |
| Kondensatoren, Spulen | Kondensator, Elko, Spule, Quarz |
| Dioden | Diode, Z-Diode, Freilaufdiode, LED, Fotodiode |
| Halbleiter-Schalter | NPN, PNP, MOSFET, Thyristor, Triac, Optokoppler |
| ICs | OPV, Spannungsregler |
| Quellen | Batterie, Solarzelle, AC-Quelle, Generator |
| Verbraucher, Wandler | Lampe, Motor, Transformator, Lautsprecher, Mikrofon, Summer, Antenne |
| Schalten und Schützen | Schalter, Taster, Relais, Sicherung |
| Messen und Bezug | Voltmeter, Amperemeter, Masse / Erde |
| Digitaltechnik | UND-, ODER-, NICHT-Gatter |

![MOSFET](../CYD_2.8_Zoll/bilder/08_bauteil_mosfet.png)

**Schnittstellen (23):** Wie Geräte miteinander reden. Jede Karte hat ein Bild der Verbindung, einen Steckbrief (Leitungen, Art, Tempo, Reichweite) und eine Erklärung.

![UART](../CYD_2.8_Zoll/bilder/09_schnittstelle_uart.png) ![I2C](../CYD_2.8_Zoll/bilder/10_schnittstelle_i2c.png)

![CAN](../CYD_2.8_Zoll/bilder/11_schnittstelle_can.png) ![WLAN](../CYD_2.8_Zoll/bilder/12_schnittstelle_wlan.png)

| Gruppe | Karten |
|---|---|
| Grundlagen (ohne Bild) | Seriell / parallel, Mit oder ohne Takt, Bus oder direkt, Differenziell |
| Kabel zwischen zwei Geräten | UART, RS-232, SPI, I2S, USB, Ethernet, JTAG, SWD |
| Busse | I2C, 1-Wire, CAN, LIN, RS-485, Modbus |
| Funk und Licht | WLAN, Bluetooth, LoRa, NFC / RFID, Infrarot |

Es gibt vier Bildarten: **Punkt** (zwei Kästen mit Leitungen und Pfeilen für die Richtung), **Bus** (drei Geräte an gemeinsamen Leitungen), **Bus mit Abschlusswiderständen** (CAN, RS-485) und **Funk** (zwei Geräte mit Antennen).

**Übungsschaltungen (18):** Schaltplan und Aufgabe. **Antippen** zeigt die Lösung mit Rechenweg.

![LED mit Vorwiderstand](../CYD_2.8_Zoll/bilder/13_schaltung_led.png) ![Transistor als Schalter](../CYD_2.8_Zoll/bilder/14_schaltung_transistor.png)

Ohmsches Gesetz, LED mit Vorwiderstand, Reihenschaltung, Parallelschaltung, Spannungsteiler, Elektrische Leistung, Messen mit A und V, Transistor als Schalter, Relais mit Freilaufdiode, Taster mit Pull-up, RC-Glied, Z-Diode stabilisiert, Dämmerungsschalter, Verpolschutz, Zwei LEDs in Reihe, Kondensatoren parallel, UND mit Schaltern, ODER mit Schaltern.

### Python

![Python](../CYD_2.8_Zoll/bilder/15_python.png) ![Befehl](../CYD_2.8_Zoll/bilder/16_python_befehl.png)

![Thema](../CYD_2.8_Zoll/bilder/17_python_thema.png) ![Quiz](../CYD_2.8_Zoll/bilder/18_python_quiz.png)

- **Befehle (89):** Karteikarten. Vorne der Befehl in Code-Schrift, z. B. `s.split(",")`, hinten was er macht.
- **Themen (34):** Beispielcode mit Erklärung, von „Hallo Welt“ über Schleifen, Listen, Dictionarys, Funktionen und Klassen bis zu MicroPython auf dem ESP32.
- **Quiz (44):** „Was gibt das aus?“ Antippen zeigt die Ausgabe und warum. Jede Ausgabe wurde mit echtem Python geprüft.

Programmcode steht in einer eigenen Schrift, bei der alle Zeichen gleich breit sind (`FONT_CODE`). Nur so stimmen die Einrückungen.

### Einstellungen

![Einstellungen](../CYD_2.8_Zoll/bilder/19_einstellungen.png) ![Lernen](../CYD_2.8_Zoll/bilder/20_lernen.png)

![Gerät](../CYD_2.8_Zoll/bilder/21_geraet.png) ![Info](../CYD_2.8_Zoll/bilder/22_info.png)

| Bereich | Einstellung | Was sie macht |
|---|---|---|
| **Lernen** | Zuerst Deutsch zeigen | Vokabeln und Sätze zeigen zuerst Deutsch |
| | Zufällige Reihenfolge | Vokabeln, Sätze und Python-Befehle gemischt |
| | Fortschritt zurücksetzen | Alle Bereiche wieder ab Karte 1 |
| **Gerät** | Helligkeit | nur CYD, 10 bis 100 % |
| | Bildschirm aus | nach 1, 2, 5 oder 10 Minuten; Antippen weckt, ohne einen Button auszulösen |
| | Button-Farbe | Rot, Blau, Grün, Orange, Lila, Grau |
| | Touch kalibrieren | nur CYD |
| | Info | Anzahl der Inhalte, Board, freier Speicher, LVGL-Version |

Was ein Board nicht kann, wird gar nicht erst angezeigt (`HAT_HELLIGKEIT_REGLER` und `HAT_TOUCH_KALIBRIERUNG` in `board.h`). Alles wird sofort im Flash gespeichert.

---

## 5. Neue Inhalte eintragen

Nach jeder Änderung: **die geänderte Datei auch in den anderen Sketch-Ordner kopieren.**

### Vokabel oder Satz (`spanisch.cpp`)

```cpp
    { "el ordenador",   "der Computer" },
```

In `VOKABELN[]` bzw. `SAETZE[]` eine Zeile ergänzen. Ein Satz sollte auf der Karte höchstens 2 Zeilen lang sein.

### Grammatik-Thema (`spanisch.cpp`)

```cpp
    {
        "querer = wollen",
        "quiero, quieres, quiere,\n"
        "queremos, queréis, quieren"
    },
```

Der Titel steht oben in der Titelzeile, er sollte also kurz sein (etwa 20 Zeichen). Der Text darf beliebig lang sein, man kann scrollen.

### Python-Befehl, -Thema oder -Quizfrage (`python.cpp`)

```cpp
// BEFEHLE[]: vorne, hinten
    { "s.count(\"a\")",
      "wie oft kommt a im Text vor?" },

// THEMEN[]: Titel, Code, Erklärung, nullptr
    {
        "Schleife mit Liste",
        "for x in [1, 2, 3]:\n"
        "    print(x)",
        "for geht jedes Element durch.",
        nullptr
    },

// QUIZ[]: Titel, Code, nullptr, Lösung
    {
        "Was gibt das aus?",
        "print(5 // 2)",
        nullptr,
        "Ausgabe:\n2\n\nGanzzahlig teilen."
    },
```

- Anführungszeichen im Code als `\"` schreiben, `\n` beginnt eine neue Zeile.
- Eine Code-Zeile darf höchstens **32 Zeichen** lang sein, sonst wird sie auf dem CYD umgebrochen.
- Einrückung im Code: 4 Leerzeichen, wie in Python üblich.

### Bauteil (`bauteile.cpp`)

```cpp
    {
        "Lastwiderstand", Symbol::Widerstand,
        "R", "Ohm (Ω)",
        "P = U * I",
        "Wandelt elektrische Energie in Wärme um."
    },
```

- Mit einem **vorhandenen** Schaltzeichen reicht dieser Eintrag in `BAUTEILE[]`.
- Für ein **neues** Schaltzeichen: in `enum class Symbol` einen Namen ergänzen, die Linien als `static const lv_point_precise_t` anlegen (Fläche 120 × 60 Punkte, Leitung bei y = 30) und in `draw_symbol()` einen `case` mit `add_line()`, `add_rect()`, `add_circle()` usw. schreiben.
- Name höchstens etwa 16 Zeichen, Erklärung höchstens 3 Zeilen auf dem CYD.

### Schnittstelle (`schnittstellen.cpp`)

```cpp
    {
        "UART", Bild::Punkt, "µC", "Modul", nullptr,
        { { "TX", "RX", '>' }, { "RX", "TX", '<' }, { "GND", "GND", '-' } },
        "Leitungen: TX, RX, GND\n"
        "Erklärung ..."
    },
```

- Bildart: `Bild::Keins`, `Bild::Punkt`, `Bild::Bus`, `Bild::BusR` (mit Abschlusswiderständen) oder `Bild::Funk`.
- Danach drei Gerätenamen. Bei `Punkt` werden nur die ersten zwei gebraucht, bei `Funk` ist der dritte der Text in der Mitte (z. B. `"2,4 GHz"`). Gerätenamen höchstens etwa 8 Zeichen.
- Leitungen (höchstens 4): Name links, Name rechts, Richtung. `'>'` von links nach rechts, `'<'` umgekehrt, `'='` beide Richtungen, `'-'` ohne Pfeil. Beim Bus nur der Leitungsname, z. B. `{ "SDA", nullptr, '-' }`.

### Übungsschaltung (`schaltungen.cpp`)

1. Eine Zeichenfunktion schreiben, z. B. `static void s_meine(lv_obj_t *f)`. Die Fläche ist 280 × 110 Punkte groß.
2. Dafür gibt es fertige Schaltzeichen aus `zeichnen.h`: `bt_widerstand`, `bt_led`, `bt_batterie`, `bt_npn`, `bt_masse` und viele mehr. Jedes sitzt mittig auf (x, y), die Anschlüsse liegen 20 Punkte daneben. Die Leitungen dazwischen zeichnet `linie()`.
3. Hilfen für den typischen Stromkreis: `batterie_links()`, `stiele()`, `unten_bis()`, `strompfeil()`.
4. In `SCHALTUNGEN[]` eintragen: Titel, Zeichenfunktion, Aufgabe, Lösung.

Am einfachsten eine ähnliche Schaltung kopieren und ändern.

### Neuer Bereich im Hauptmenü

1. Neue Datei, z. B. `mathe.cpp`, mit `void show_mathe()`. Als Vorlage eignet sich `python.cpp`: Untermenü mit `create_menu_buttons()`, Inhalte als `Stapel` oder `Lernstapel`.
2. `show_mathe()` in `screens.h` eintragen.
3. In `menu.cpp` einen Button dafür ergänzen.
4. Die neue Datei in **beide** Sketch-Ordner legen.

---

## 6. Wichtige Entscheidungen

### Eigene Schriften

Die eingebauten LVGL-Schriften kennen nur A–Z. Deshalb gibt es eigene, erzeugt mit [lv_font_conv](https://github.com/lvgl/lv_font_conv):

| Schrift | Inhalt | CYD | Waveshare |
|---|---|---|---|
| `lernfont` | Montserrat mit ä ö ü ß, á é í ó ú ñ ¿ ¡, Ω Δ λ τ µ °, → ≈ ≤ ≥ ≠ √ „ “ – … | 14 und 20 px | 28 und 40 px |
| `lerncode` | DejaVu Sans Mono, alle Zeichen gleich breit | 14 px | 28 px |

Fehlt ein Zeichen in der Schrift, erscheint ein leeres Kästchen. Die genauen Einstellungen stehen oben in jeder Schrift-Datei.

### Linien werden umgerechnet gespeichert

`lv_line_set_points()` merkt sich nur einen **Zeiger** auf die Punkte. Die Punkte müssen also so lange im Speicher bleiben, wie die Linie zu sehen ist. `zeichnen.cpp` kopiert deshalb alle Punkte, schon in Pixel umgerechnet, in einen festen Speicher (`PUNKTE_MAX` = 1200 Punkte). Bei jedem neuen Bild wird er wieder von vorne benutzt.

### Alte Seiten werden verzögert gelöscht

`show_screen()` löscht die alte Seite mit `lv_obj_delete_async()`. Der Seitenwechsel passiert in der Klick-Funktion eines Buttons, der noch **auf der alten Seite** liegt. Sofortiges Löschen würde ihn entfernen, während LVGL ihn noch benutzt.

### Theme beim Waveshare

LVGL berechnet Abstände, Schalter- und Reglergrößen aus der **Punktdichte (DPI)** des Displays. Beim Waveshare wird sie in der `.ino` verdoppelt und das Theme neu erzeugt. Sonst wären Schalter und Schieberegler im Verhältnis zur doppelt großen Schrift winzig.

### Jeder Button hat seine eigene Funktion

Jeder Button bekommt beim Erstellen seine eigene Callback-Funktion, z. B. `spanisch_clicked`. So bleibt jede Funktion kurz und eindeutig.

---

## 7. Wie der Code geprüft wurde

Beide Projekte werden auf dem PC mit **LVGL 9.2** und einem Ersatz für die Hardware übersetzt und ausgeführt. Ein Testprogramm

1. öffnet jede Seite und blättert durch **jede einzelne Karte** (Vokabeln und Sätze in beiden Abfragerichtungen),
2. deckt dabei jede Karte mit Lösung auf,
3. prüft auf jeder Karte, ob ein Text oder Button **aus seinem Bereich herausragt**, ob sich zwei Texte oder Buttons **überdecken** und ob eine Überschrift mit „...“ **abgeschnitten** wird,
4. macht Bilder der Seiten.

Ergebnis für beide Boards: **0 Fehler**. Die Bilder in dieser Datei stammen aus diesem Test.

Die Python-Quizfragen wurden außerdem mit echtem Python ausgeführt. Jede angegebene Ausgabe stimmt.

Nicht geprüft werden kann so die echte Hardware: Display-Ansteuerung, Touch und Speichern im Flash. Das zeigt erst der Test auf dem Gerät.
