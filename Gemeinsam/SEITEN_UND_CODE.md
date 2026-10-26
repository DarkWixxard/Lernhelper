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
| **Spanisch** | Vokabeln, Sätze, Grammatik, Vokabel-Quiz | 1070 Vokabeln, 277 Sätze, 40 Grammatik-Themen |
| **Englisch** | Vokabeln, Sätze, Grammatik, Vokabel-Quiz | 959 Vokabeln, 182 Sätze, 41 Grammatik-Themen |
| **Elektrotechnik** | Bauteile, Bauteil-Quiz, Schnittstellen, Übungsschaltungen, OPV, MOSFET, Oszilloskop (Grundlagen, Bauteile messen) | 71 Bauteile, 23 Schnittstellen, 36 Schaltungen, 25 OPV, 28 MOSFET, 58 Oszi |
| **Informatik** | Zahlensysteme, Register, Netzwerk-Topologien, IPv4, IPv6, MAC-Adressen, Grundlagen | 147 Karten |
| **Python** | Befehle, Themen, Quiz, Bibliotheken | 162 Befehle, 68 Themen, 44 Quizfragen, 36 Bibliotheken |
| **Bash** | Befehle, Skripte, Quiz | 150 Befehle, 43 Skripte, 33 Quizfragen |
| **Mikrocontroller** | Grundlagen, Arduino, ESP32, Raspberry Pi | 29 + 38 + 40 + 35 = 142 Karten |
| **Einstellungen** | Lernen, Gerät | Abfragerichtung, Mischen, Gewusste überspringen, Auf Karte 1, Gewusst löschen, Helligkeit, Bildschirm aus, Button-Farbe, Touch kalibrieren, Info |

In den Menüs Spanisch, Englisch, Elektrotechnik, Informatik, Python, Bash und Mikrocontroller öffnet die **Lupe oben rechts** eine Suchliste mit allen Einträgen des Bereichs.

Bei allen Karteikarten (Vokabeln, Sätze, Python- und Bash-Befehle) kann man nach dem Aufdecken **„Gewusst“** oder **„Nochmal“** antippen. Das wird im Flash gespeichert, bleibt also auch nach dem Ausschalten erhalten.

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
├── auswahl.cpp         ← Quiz mit vier Antworten zur Auswahl
├── liste.cpp           ← Suchliste mit Suchfeld und Bildschirmtastatur
├── akku.cpp            ← Akkuanzeige (Spannung → Prozent, Anzeige im Hauptmenü)
├── zeichnen.h / .cpp   ← Linien, Kreise, Pfeile und Schaltzeichen
├── spanisch.cpp        ← Vokabeln, Sätze, Grammatik
├── englisch.cpp        ← Vokabeln, Sätze, Grammatik (aufgebaut wie Spanisch)
├── elektrotechnik.cpp  ← Untermenü Elektrotechnik
├── bauteile.cpp        ← Bauteile mit Schaltzeichen
├── schnittstellen.cpp  ← UART, I2C, SPI, CAN, USB, WLAN, ...
├── schaltungen.cpp     ← Übungsschaltungen mit Aufgabe und Lösung
├── opv.cpp             ← Operationsverstärker
├── mosfet.cpp          ← MOSFETs aller Arten
├── oszi.cpp            ← Oszilloskop: Grundlagen und Bauteile messen
├── informatik.cpp      ← Zahlensysteme, Register, Netzwerke, IP, MAC, Grundlagen
├── python.cpp          ← Python-Befehle, Themen, Quiz, Bibliotheken
├── bash.cpp            ← Bash-Befehle, Skripte, Quiz
├── mikrocontroller.cpp ← Grundlagen, Arduino, ESP32, Raspberry Pi
├── einstellungen.cpp   ← Einstellungen, Kalibrieren, Info
└── lernfont_*.c, lerncode_*.c   ← Schriften (je Board verschieden)
```

### Die drei Bausteine

Fast alle Inhalte laufen über drei Bausteine. So sieht jede Seite gleich aus, und neue Bereiche brauchen kaum eigenen Code.

| Baustein | Datei | Aussehen | Benutzt von |
|---|---|---|---|
| **Karteikarte** (`Stapel`) | `karten.cpp` | Große blaue Karte: vorne ein Wort, Antippen zeigt die Rückseite in Gelb, nochmal Antippen deckt sie wieder zu. Aufgedeckt gibt es „Nochmal“ und „Gewusst“. | Vokabeln, Sätze, Python-Befehle |
| **Lernkarte** (`Lernstapel`) | `lernkarten.cpp` | Titel oben, darunter Bild, Code-Kasten, Text und eine Lösung, die man antippen muss (nochmal Antippen deckt sie wieder zu) | Grammatik, Schnittstellen, Schaltungen, OPV, MOSFET, Oszi, Informatik, Python-Themen, -Quiz und -Bibliotheken |
| **Auswahl-Quiz** (`AuswahlQuiz`) | `auswahl.cpp` | Eine Frage, vier Antworten zum Antippen. Richtig wird grün, falsch rot. | Vokabel-Quiz, Bauteil-Quiz |
| **Suchliste** (`Liste`) | `liste.cpp` | Alle Einträge eines Bereichs, mit Suchfeld. Antippen öffnet den Eintrag. | Lupe in Spanisch, Englisch, Elektrotechnik, Informatik, Python |

Bei OPV, MOSFET, Oszi, Informatik und den Python-Bibliotheken hat jede Lernkarte ihr **eigenes Bild** (oder keins). Dafür gibt es die Struktur `Thema` in `screens.h`: Titel, Zeichenfunktion, Code, Text, Lösung. Ein `Lernstapel` mit `themen` zeigt diese Karten direkt an.

Untermenüs mit vielen Einträgen (Elektrotechnik, Informatik) passen nicht auf eine Seite. Dann kann man die Liste der Buttons mit dem Finger nach oben schieben; der nächste Button schaut unten etwas heraus.

Ist eine Lernkarte länger als der Bildschirm, kann man den Inhalt mit dem Finger **nach oben schieben**. Rechts erscheint dann ein dünner grauer Balken.

Jeder Stapel merkt sich, bei welcher Karte man war, auch wenn man zwischendurch ins Menü geht.

---

## 4. Die Seiten

Die Bilder stammen aus der PC-Simulation des CYD (320 × 240). Beim Waveshare sieht alles gleich aus, nur doppelt so scharf und etwas breiter.

### Hauptmenü

![Hauptmenü](../CYD_2.8_Zoll/bilder/01_menu.png)

Acht Felder: Spanisch, Englisch, Elektrotechnik, Informatik, Python, Bash, Mikrocontroller und Einstellungen. Oben rechts steht der **Akkustand**, wenn ein Akku angeschlossen und `AKKU_PIN` in `board.h` eingetragen ist. Unter 10 % wird er rot. Wie man den Akku anschließt, steht in [../Gehaeuse/ANLEITUNG.md](../Gehaeuse/ANLEITUNG.md) (Waveshare) und [../Gehaeuse/ANLEITUNG_CYD.md](../Gehaeuse/ANLEITUNG_CYD.md) (CYD).

### Spanisch

![Spanisch](../CYD_2.8_Zoll/bilder/02_spanisch.png) ![Vokabel](../CYD_2.8_Zoll/bilder/03_vokabel.png)

![Satz](../CYD_2.8_Zoll/bilder/04_satz.png) ![Grammatik](../CYD_2.8_Zoll/bilder/05_grammatik.png)

- **Vokabeln** (693) und **Sätze** (123): Karte antippen deckt die Übersetzung auf, nochmal antippen deckt sie wieder zu. Mit Akzenten, ñ, ¿ und ¡.
- **Vokabel-Quiz:** ein Wort und vier Übersetzungen zur Auswahl. Die falschen Antworten stammen meist aus demselben Thema, damit es nicht zu leicht wird. Mit „Zuerst Deutsch“ wird umgekehrt gefragt.
- Themen der Vokabeln: Begrüßung, Zahlen, Farben, Familie, Tiere, Essen, Körper, Kleidung, Zu Hause, Schule, Verben, Adjektive, Zeit, Wetter, Stadt und Reisen, Freizeit, Berufe, **Technik** (Strom, Spannung, Schalter, programmieren ...), Fragewörter, Gefühle.
- **Grammatik** (40): Artikel, ser / estar, tener, ir, Verben auf -ar / -er / -ir, Plural, Adjektive, Verneinung, Fragen, gustar, Possessiv, hay, Uhrzeit, Zahlen bis 100, reflexive Verben, Stammwechsel (e → ie, o → ue, e → i), besondere yo-Formen, Zukunft mit ir a, estar + Gerundium, Perfekt, Indefinido (regelmäßig und Ausnahmen), Imperfecto, Indefinido oder Imperfecto, Objektpronomen, Imperativ, Vergleiche, muy / mucho, por / para, este / ese / aquel, Datum, doler, Aussprache.

### Elektrotechnik

![Elektrotechnik](../CYD_2.8_Zoll/bilder/06_elektro.png) ![Transistor](../CYD_2.8_Zoll/bilder/07_bauteil_transistor.png)

**Bauteile (44):** Jede Karte zeigt Schaltzeichen (DIN EN 60617), Formelzeichen, Einheit, Formel und Erklärung.

**Bauteil-Quiz:** Ein Schaltzeichen, vier Namen zur Auswahl.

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

**Übungsschaltungen (18):** Schaltplan und Aufgabe. **Antippen** zeigt die Lösung mit Rechenweg, nochmal Antippen versteckt sie wieder.

![LED mit Vorwiderstand](../CYD_2.8_Zoll/bilder/13_schaltung_led.png) ![Transistor als Schalter](../CYD_2.8_Zoll/bilder/14_schaltung_transistor.png)

Ohmsches Gesetz, LED mit Vorwiderstand, Reihenschaltung, Parallelschaltung, Spannungsteiler, Elektrische Leistung, Messen mit A und V, Transistor als Schalter, Relais mit Freilaufdiode, Taster mit Pull-up, RC-Glied, Z-Diode stabilisiert, Dämmerungsschalter, Verpolschutz, Zwei LEDs in Reihe, Kondensatoren parallel, UND mit Schaltern, ODER mit Schaltern.

Neu dazugekommen:

![OPV](../CYD_2.8_Zoll/bilder/31_opv.png) ![MOSFET](../CYD_2.8_Zoll/bilder/32_mosfet.png)

![Oszi](../CYD_2.8_Zoll/bilder/33_oszi.png) ![Oszi messen](../CYD_2.8_Zoll/bilder/34_oszi_messen.png)

- **OPV (25):** idealer OPV, goldene Regeln, Versorgung, Komparator, Schmitt-Trigger, invertierender und nichtinvertierender Verstärker, Spannungsfolger, Summierer, Differenzverstärker, Integrator, Differenzierer, aktiver Tiefpass, Transimpedanz, Konstantstromquelle, Offset, GBP, Slew Rate, typische ICs. Die meisten mit Schaltplan und Rechenaufgabe.
- **MOSFET (28):** alle vier Arten (N/P, selbstsperrend/selbstleitend), Schwellspannung, RDS(on), Logic-Level, Low-Side und High-Side, Gate-Widerstand, Pull-down, Body-Diode, Motor, PWM, Gate-Treiber, H-Brücke, Pegelwandler, Verpolschutz, CMOS, Datenblatt, Kühlung.
- **Oszilloskop:** Grundlagen (33: Volt/DIV, Time/DIV, Trigger, Kopplung, Tastkopf 10:1 und Abgleich, Masse-Gefahr, XY, FFT, Bandbreite …) und **Bauteile messen** (25: Netzteil-Restwelligkeit, PWM, Gleichrichter, RC-Kurve, Spule, Schwingkreis, Quarz, Transistor, MOSFET-Gate, Relais mit/ohne Freilaufdiode, Shunt, Prellen, 555, UART, I2C …). Viele Karten zeigen einen Oszi-Bildschirm mit Raster zum Ablesen.

### Englisch

![Englisch](../CYD_2.8_Zoll/bilder/29_englisch.png)

Aufgebaut wie Spanisch: **959 Vokabeln** (auch viel Technik-Englisch), **182 Alltagssätze**, **41 Grammatik-Themen** (Zeiten, unregelmäßige Verben, If-Sätze, Passiv, indirekte Rede …) und das Vokabel-Quiz.

### Informatik

![Informatik](../CYD_2.8_Zoll/bilder/30_informatik.png) ![Netzwerk](../CYD_2.8_Zoll/bilder/35_netzwerk.png)

Sieben Bereiche mit zusammen 147 Lernkarten: **Zahlensysteme** (Binär, Hex, Zweierkomplement, Übungen), **Register** (Akku, PC, Stackpointer, Flags, 74HC595), **Netzwerk-Topologien** (jede mit Bild), **IPv4** (Subnetzmaske, CIDR, Subnetting-Übungen), **IPv6** (Kürzen, Präfixe, Link-Local), **MAC-Adressen** (OUI, ARP, Switch) und **Grundlagen** (EVA, Von-Neumann, Logikgatter, OSI, TCP/UDP, Verschlüsselung, Sortieren …).

### Python

![Python](../CYD_2.8_Zoll/bilder/15_python.png) ![Befehl](../CYD_2.8_Zoll/bilder/16_python_befehl.png)

![Thema](../CYD_2.8_Zoll/bilder/17_python_thema.png) ![Quiz](../CYD_2.8_Zoll/bilder/18_python_quiz.png)

- **Befehle (162):** Karteikarten. Vorne der Befehl in Code-Schrift, z. B. `s.split(",")`, hinten was er macht.
- **Themen (68):** Beispielcode mit Erklärung, von „Hallo Welt“ über Schleifen, Listen, Dictionarys, Funktionen und Klassen bis zu MicroPython auf dem ESP32.
- **Quiz (44):** „Was gibt das aus?“ Antippen zeigt die Ausgabe und warum. Jede Ausgabe wurde mit echtem Python geprüft.
- **Bibliotheken (36):** häufig verwendete Module mit kurzem Beispiel, von `math`, `random` und `json` über `numpy`, `pandas` und `flask` bis `pyserial` und MicroPython `machine`. Bei externen Paketen steht dabei, wie man sie installiert.

![Bibliothek](../CYD_2.8_Zoll/bilder/36_bibliothek.png)

### Bash

![Bash](../CYD_2.8_Zoll/bilder/37_bash.png)

Aufgebaut wie Python:
- **Befehle (150):** Karteikarten mit „Gewusst“: Dateien und Ordner, Rechte, Suchen (grep, find), Text (sed, awk, cut), Prozesse, Netzwerk (ssh, curl), Pakete (apt), Archive, Pipes und Umleitungen, Sonderzeichen (0,  …), Tastenkürzel.
- **Skripte (43):** Shebang, Variablen, Anführungszeichen, if, case, Schleifen, Funktionen, Arrays, Strings, Exit-Codes, cron, .bashrc, Debuggen, ein Temperatur-Skript für den Raspberry Pi.
- **Quiz (33):** „Was gibt das aus?“, jede Ausgabe mit echter Bash 5.2 geprüft.

### Mikrocontroller

![Mikrocontroller](../CYD_2.8_Zoll/bilder/38_mikrocontroller.png) ![ESP32](../CYD_2.8_Zoll/bilder/39_esp32.png)

Die Seite heißt auf dem Gerät „µCONTROLLER“, weil das ganze Wort auf dem CYD nicht in die Titelzeile passt.
- **Grundlagen (29):** Aufbau, GPIO, 5 V und 3,3 V, Pull-up/Pull-down, Prellen, ADC, PWM, Interrupts, Timer, Speicher, Watchdog, Relais nie direkt am Pin, typische Fehler. Mit Rechenaufgaben.
- **Arduino (38):** Uno, IDE, Blink, millis statt delay, Serieller Monitor, analogRead, map, Servo, Summer, I2C mit Wire, int-Überlauf, Interrupts, EEPROM.
- **ESP32 (40):** Varianten, besondere Pins, Boardverwalter, BOOT/RESET, Partition Scheme, ADC, PWM (Core 3.x), WLAN, Webserver, NTP, MQTT, BLE, Preferences, Deep Sleep, FreeRTOS, MicroPython, und die Fehler aus diesem Projekt (Brownout, „No serial data received“, falsches Partition Scheme).
- **Raspberry Pi (35):** Modelle und Pico, Imager, SSH, GPIO mit gpiozero, I2C/SPI, kein ADC eingebaut, Kamera, venv, systemd, Flask, Pico mit MicroPython, Sicherheit, Unterspannung.

Programmcode steht in einer eigenen Schrift, bei der alle Zeichen gleich breit sind (`FONT_CODE`). Nur so stimmen die Einrückungen.

### Lernfortschritt: Gewusst und Nochmal

![Gewusst und Nochmal](../CYD_2.8_Zoll/bilder/23_gewusst_nochmal.png) ![Alles gewusst](../CYD_2.8_Zoll/bilder/24_alles_gewusst.png)

- Ist eine Karteikarte aufgedeckt, werden die Buttons unten zu **„✗ Nochmal“** (rot) und **„✓ Gewusst“** (grün). Beide gehen danach zur nächsten Karte.
- Gewusste Karten haben einen **grünen Rahmen**. Oben rechts steht, wie viele Karten im Stapel schon gewusst sind.
- „Nochmal“ nimmt die Markierung wieder weg.
- Gespeichert wird 1 Bit pro Karte im Flash (`hw_daten_speichern` in der `.ino`), je Stapel unter einem eigenen Namen (`g_vokabeln`, `g_saetze`, `g_befehle`).
- Kommen neue Vokabeln dazu, passt die gespeicherte Länge nicht mehr. Dann fängt dieser Stapel ohne Markierungen neu an.

### Suchliste

![Suchliste](../CYD_2.8_Zoll/bilder/28_liste.png) ![Suche nach „haus“](../CYD_2.8_Zoll/bilder/27_suche.png)

- Die **Lupe** oben rechts in den Menüs Spanisch, Elektrotechnik und Python öffnet eine Liste aller Einträge des Bereichs:

  | Menü | In der Liste |
  |---|---|
  | Spanisch | alle Vokabeln, Sätze und Grammatik-Themen |
  | Elektrotechnik | alle Bauteile, Schnittstellen und Schaltungen |
  | Python | alle Befehle, Themen und Quizfragen |

- Links steht der Eintrag, rechts grau die Übersetzung bzw. die Art („Grammatik“, „Bauteil“, …).
- **Suchfeld antippen:** Eine Tastatur erscheint, die Liste wird bei jedem Buchstaben gefiltert. Gesucht wird links und rechts, also auf Spanisch und auf Deutsch. Groß/klein und Akzente sind egal: „nino“ findet „el niño“, „uber“ findet „über“. Der Haken blendet die Tastatur aus.
- **Eintrag antippen:** Die Karte öffnet sich genau dort, auch wenn die Karten gemischt sind. **„<“** führt zurück in die Liste, die Suche bleibt stehen.
- Es werden immer 30 Einträge auf einmal angezeigt. Mit **<** und **>** unten blättert man weiter. Unten in der Mitte steht die Seite und in Klammern die Zahl der Treffer. Mehr auf einmal würde den Speicher von LVGL sprengen.

### Quiz mit vier Antworten

![Vokabel-Quiz](../CYD_2.8_Zoll/bilder/25_vokabel_quiz.png) ![Bauteil-Quiz](../CYD_2.8_Zoll/bilder/26_bauteil_quiz.png)

Unten links steht der Punktestand der aktuellen Runde. Jedes Öffnen beginnt eine neue Runde. Nach dem Antippen einer Antwort geht es mit „Weiter“ zur nächsten Frage.

### Einstellungen

![Einstellungen](../CYD_2.8_Zoll/bilder/19_einstellungen.png) ![Lernen](../CYD_2.8_Zoll/bilder/20_lernen.png)

![Gerät](../CYD_2.8_Zoll/bilder/21_geraet.png) ![Info](../CYD_2.8_Zoll/bilder/22_info.png)

| Bereich | Einstellung | Was sie macht |
|---|---|---|
| **Lernen** | Zuerst Deutsch zeigen | Vokabeln, Sätze und Vokabel-Quiz zeigen zuerst Deutsch |
| | Zufällige Reihenfolge | Vokabeln, Sätze und Python-Befehle gemischt |
| | Gewusste überspringen | „Weiter“ und „Zurück“ lassen Karten aus, die als gewusst markiert sind. Sind alle gewusst, steht „Alles gewusst!“ da. |
| | Auf Karte 1 | Alle Bereiche wieder ab Karte 1 (die Gewusst-Markierungen bleiben) |
| | Gewusst löschen | Alle Gewusst-Markierungen löschen. Zur Sicherheit zweimal antippen („Wirklich?“). |
| **Gerät** | Helligkeit | nur CYD, 10 bis 100 % |
| | Bildschirm aus | nach 1, 2, 5 oder 10 Minuten; Antippen weckt, ohne einen Button auszulösen |
| | Button-Farbe | Rot, Blau, Grün, Orange, Lila, Grau |
| | Touch kalibrieren | nur CYD |
| | Info | Anzahl der Inhalte, wie viele Karten gewusst sind, Akku, Board, freier Speicher, LVGL-Version |

Was ein Board nicht kann, wird gar nicht erst angezeigt (`HAT_HELLIGKEIT_REGLER` und `HAT_TOUCH_KALIBRIERUNG` in `board.h`). Alles wird sofort im Flash gespeichert.

---

## 5. Neue Inhalte eintragen

Nach jeder Änderung: **die geänderte Datei auch in den anderen Sketch-Ordner kopieren.**

> **Wichtig bei Karteikarten** (Vokabeln, Sätze, Python-Befehle): Neue Einträge immer **hinten** anfügen. Gespeichert wird pro Karte nur ein Bit „gewusst“, in der Reihenfolge der Liste. Hinten angefügte Karten behalten den alten Lernfortschritt, eingeschobene würden ihn verschieben.
>
> Die Schrift enthält nur bestimmte Zeichen: ASCII, Umlaute und Latin-1 (é ñ ¿ ° ² µ …) sowie Δ Ω λ τ φ α β π ω ∞ ∑ ∧ ∨ ⊕ ← → ↑ ↓ ≈ ≤ ≥ √. Statt ’ das normale ' benutzen. Englisch steht in `englisch.cpp` genauso wie Spanisch in `spanisch.cpp`.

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

### Neues Auswahl-Quiz

Ein Quiz braucht nur zwei kleine Funktionen und einen Eintrag (Beispiel in `spanisch.cpp`, `vokabel_quiz`):

```cpp
static void meine_frage(lv_obj_t *bereich, int i)   // Frage zu Eintrag i aufbauen
{
    lv_obj_t *label = lv_label_create(bereich);
    lv_label_set_text(label, LISTE[i].frage);
    lv_obj_center(label);
}

static const char *meine_antwort(int i)              // richtige Antwort zu Eintrag i
{
    return LISTE[i].antwort;
}

static AuswahlQuiz mein_quiz = { "MEIN-QUIZ", ANZAHL_VON(LISTE),
                                 meine_frage, meine_antwort, 0, 0 };

// Öffnen:
show_auswahl_quiz(mein_quiz, back_to_menue);
```

Die Antworten sollten kurz sein (höchstens 2 Zeilen auf einem Button).

### Neue Quelle für die Suchliste

Eine Liste besteht aus Quellen. Jede Quelle braucht drei kleine Funktionen (Beispiel in `spanisch.cpp`):

```cpp
static int  vok_anzahl() { return ANZAHL_VON(VOKABELN); }
static void vok_text(int i, const char **a, const char **b) { *a = VOKABELN[i].vorne; *b = VOKABELN[i].hinten; }
static void vok_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(vokabel_stapel, i, z); }

static const ListenQuelle SPANISCH_QUELLEN[] =
{
    { vok_anzahl, vok_text, vok_oeffnen },
    // ...
};
```

`z` ist die Zurück-Funktion zur Liste, sie wird an die geöffnete Seite weitergegeben.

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
2. deckt dabei jede Karte mit Lösung auf und wieder zu,
3. markiert Karten als gewusst, schaltet „Gewusste überspringen“ ein, bis „Alles gewusst!“ erscheint, und löscht die Markierungen wieder,
4. stellt 3000 Vokabel-Quizfragen und 600 Bauteil-Quizfragen,
5. blättert durch alle Seiten der drei Suchlisten, sucht (auch ohne Treffer und ohne Akzente), öffnet Treffer und geht zurück,
6. prüft auf jeder Karte, ob ein Text oder Button **aus seinem Bereich herausragt**, ob sich zwei Texte oder Buttons **überdecken** und ob eine Überschrift mit „...“ **abgeschnitten** wird,
7. macht Bilder der Seiten.

Ergebnis für beide Boards: **0 Fehler**. Die Bilder in dieser Datei stammen aus diesem Test.

Die Python-Quizfragen wurden außerdem mit echtem Python ausgeführt. Jede angegebene Ausgabe stimmt.

Nicht geprüft werden kann so die echte Hardware: Display-Ansteuerung, Touch und Speichern im Flash (in der Simulation ersetzt durch einen Speicher im PC). Das zeigt erst der Test auf dem Gerät.
