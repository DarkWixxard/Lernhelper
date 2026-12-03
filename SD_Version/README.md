# Lernhelper – SD-Karten-Version

Das ist ein **eigenes Projekt**, getrennt vom normalen Lernhelper. Der Code in
`CYD_2.8_Zoll/` und `Waveshare_4.3_Zoll/` bleibt unverändert und funktioniert weiter.

**Der Unterschied:**

| | Normaler Lernhelper | SD-Version |
|---|---|---|
| Wo sind die Inhalte (Vokabeln, Bauteile, Code …)? | im Programm, also im Flash des ESP32 | als Textdateien auf der **microSD-Karte** |
| Neue Vokabel hinzufügen | Code ändern, neu kompilieren, hochladen | Textdatei am PC ändern, Karte wieder einstecken |
| Flash wird voller, wenn Inhalte dazukommen | ja | nein |
| Verschiedene Karten für verschiedene Themen | – | ja, einfach die Karte tauschen |
| Bilder (Schaltungen, Oszi-Bilder …) | im Programm | weiter im Programm (siehe [BILDER.md](BILDER.md)), auf der Karte steht nur der Name |

Im Flash ist nur noch das Programm, das die Karte liest und die Seiten anzeigt.
Die Bedienung (Karteikarten, Lernkarten, Quiz, Suche, Einstellungen) ist dieselbe wie beim normalen Lernhelper.

## Ordner

```
SD_Version/
├── README.md                      ← diese Anleitung
├── BILDER.md                      ← alle Bild- und Schaltzeichen-Namen
├── SD-Karte/                      ← DAS kommt auf die microSD-Karte
│   ├── 01_maschinenelemente/      ← Achsen und Wellen, Führungen, Kupplungen, Fügen, Schrauben
│   ├── 02_toleranzen_passungen/   ← Grundbegriffe, Toleranzangaben, Passungsarten, Grenzpassungen
│   ├── 03_wechselstrom/           ← AC-Modul
│   ├── 04_fertigung/              ← Organisationsformen in der Produktion
│   ├── 05_politik/                ← Grundgesetz, Ausbildung, Arbeitsrecht
│   ├── 06_fertigungsverfahren/    ← Bohren, Drehen, Fräsen, Biegen
│   ├── 07_grundlagen/             ← Werkstoffe, Flächen, Festigkeit, Stahlherstellung
│   ├── 08_mechanik/               ← Winkelfunktionen, Kräfte, Hebelgesetz
│   ├── 09_gleichstrom/            ← Grundlagen, Schaltungen, Leitung, Sensoren, Leistung, Kondensator
│   ├── 10_it/                     ← Hardware, Zahlensysteme, Netzwerk
│   ├── 11_steuerung/              ← Schütz, Selbsthaltung, Wendeschütz, Zeitrelais, Steuern/Regeln
│   └── 12_pneumatik/              ← Druck, Druckarten, Zylinder, Luftverbrauch, Kolbenkraft
├── CYD_2.8_Zoll/Lernhelper_SD_CYD/                ← Programm für das CYD
├── Waveshare_4.3_Zoll/Lernhelper_SD_Waveshare/    ← Programm für das Waveshare
└── Werkzeuge/                     ← Python-Skripte zum Prüfen (für den PC)
```

## So richtest du es ein

### 1. Die Karte vorbereiten

1. Eine **microSD-Karte** nehmen (2 bis 32 GB sind am sichersten).
2. Am PC als **FAT32** formatieren. Unter Windows: Rechtsklick auf das Laufwerk → *Formatieren* → Dateisystem *FAT32*.
   Karten über 32 GB bietet Windows oft nur als exFAT an, das kann der ESP32 **nicht** lesen.
3. Den **Inhalt** des Ordners `SD_Version/SD-Karte/` auf die Karte kopieren, also die Ordner `01_maschinenelemente`, `02_toleranzen_passungen` … direkt ins Hauptverzeichnis der Karte:

   ```
   E:\                     ← die SD-Karte
   ├── 01_maschinenelemente\
   ├── 02_englisch\
   └── ...
   ```

   Nicht den Ordner `SD-Karte` selbst kopieren, sonst liegt alles eine Ebene zu tief.

4. Die Karte in den Kartenschlitz des Displays stecken.

### 2. Das Programm hochladen

Alles wie beim normalen Lernhelper (Boardpaket, Bibliotheken, `lv_conf.h`, Einstellungen in der Arduino IDE).
Die Anleitung dazu steht in der Dokumentation des Boards:
[CYD](../CYD_2.8_Zoll/DOKUMENTATION.md) bzw. [Waveshare](../Waveshare_4.3_Zoll/DOKUMENTATION.md).

Nur die Datei, die du öffnest, ist eine andere:

| Board | In der Arduino IDE öffnen |
|---|---|
| CYD 2,8" | `SD_Version/CYD_2.8_Zoll/Lernhelper_SD_CYD/Lernhelper_SD_CYD.ino` |
| Waveshare 4,3" | `SD_Version/Waveshare_4.3_Zoll/Lernhelper_SD_Waveshare/Lernhelper_SD_Waveshare.ino` |

Es werden **keine** neuen Bibliotheken gebraucht. `SD` und `SPI` sind im Boardpaket esp32 schon dabei.

Das Programm ist viel kleiner als der normale Lernhelper und kompiliert deshalb auch schneller.

### 3. Einschalten

- Das Hauptmenü zeigt für jeden Ordner auf der Karte einen Knopf, darunter **EINSTELLUNGEN**.
- Steht dort **„Keine SD-Karte gefunden“**: Karte richtig einstecken (bis sie einrastet), prüfen, dass sie FAT32 ist, dann **NOCHMAL** tippen.
- Steht dort **„Auf der SD-Karte sind keine Inhalte“**: Die Ordner liegen wahrscheinlich eine Ebene zu tief (siehe oben).
- Unter *Einstellungen → Gerät → Info* siehst du, wie viel auf der Karte belegt ist.

## Eigene Inhalte schreiben

Alle Dateien sind normale Textdateien. Du kannst sie mit jedem Editor ändern
(Windows-Editor, Notepad++, VS Code). Wichtig: **als UTF-8 speichern**, sonst gehen Umlaute kaputt.
Der Windows-Editor macht das automatisch.

### Ordner = Menü, Datei = Knopf

```
SD-Karte/
├── 01_spanisch/              ← Knopf im Hauptmenü
│   ├── _titel.txt            ← wie der Knopf heißt
│   ├── 1_vokabeln.txt        ← Knopf im Untermenü
│   ├── 2_saetze.txt
│   └── 3_grammatik.txt
└── 03_elektrotechnik/
    └── 6_oszilloskop/        ← Ordner im Ordner = noch ein Untermenü
        ├── _titel.txt
        ├── 1_grundlagen.txt
        └── 2_messen.txt
```

- Die **Zahl vorne** im Namen bestimmt nur die Reihenfolge. Sie wird nicht angezeigt.
- Datei- und Ordnernamen am besten nur mit `a-z`, `0-9` und `_`, also ohne Umlaute und Leerzeichen.
- Höchstens **24 Knöpfe** pro Menü.
- Ein **neues Thema** (z. B. Französisch): neuen Ordner `08_franzoesisch` anlegen, eine `_titel.txt` hinein, dann die Dateien. Fertig – kein Kompilieren.

Die `_titel.txt` eines Ordners:

```
titel: SPANISCH
```

Ist der Name für den Knopf zu lang, kann man ihn umbrechen:

```
titel: µCONTROLLER
knopf:
    MIKRO-
    CONTROLLER
```

### Aufbau einer Datei

Jede Datei hat oben einen **Kopf** (gilt für die ganze Datei) und darunter die **Karten**.
Jede Karte beginnt mit `===` und dem Titel.

```
titel: VOKABELN
art: karteikarten
quiz: VOKABEL-QUIZ
umkehrbar: ja

=== hola
hallo

=== gracias
danke
```

Regeln:

- Eine Zeile `wort: wert` ist ein **Feld** (nur die Wörter aus den Tabellen unten zählen).
- Geht ein Feld über **mehrere Zeilen**, schreibt man nichts hinter den Doppelpunkt und rückt die folgenden Zeilen mit **4 Leerzeichen** ein:

  ```
  code:
      for i in range(3):
          print(i)
  ```

- Alle anderen Zeilen sind der **Text** der Karte.
- Zeilen, die mit `#` beginnen, sind Kommentare und werden nicht angezeigt.

### Die drei Arten (`art:`)

| `art:` | Wie es aussieht | Beispiel |
|---|---|---|
| `karteikarten` | Vorne der Titel, umdrehen zeigt den Text. „Gewusst“ / „Nochmal“, Fortschritt wird gespeichert | Vokabeln, Sätze, Befehle |
| `lernkarten` | Eine Seite mit Titel, Bild, Code und Text. Mit `loesung:` erscheint ein Feld „Tippen für die Lösung“ | Grammatik, Schaltungen, Oszi, Informatik |
| `bauteile` | Schaltzeichen mit Formelzeichen, Einheit, Formel und Text, dazu ein Bauteil-Quiz | Bauteile |

### Felder im Kopf

| Feld | Bedeutung | Beispiel |
|---|---|---|
| `titel:` | Name des Stapels (Knopf und Überschrift) | `titel: VOKABELN` |
| `art:` | `karteikarten`, `lernkarten` oder `bauteile` (muss da sein) | `art: lernkarten` |
| `knopf:` | anderer Text für den Knopf (z. B. mit Umbruch) | siehe oben |
| `quiz:` | zusätzlicher Knopf für ein Quiz mit 4 Antworten (nur `karteikarten` und `bauteile`) | `quiz: VOKABEL-QUIZ` |
| `umkehrbar:` | `ja`: Die Einstellung „Zuerst Deutsch zeigen“ gilt für diesen Stapel (Vokabeln). Bei Befehlen `nein` | `umkehrbar: ja` |
| `vorne_code:` | `ja`: Der Titel wird in Code-Schrift angezeigt (für Befehle) | `vorne_code: ja` |
| `suche:` | `code`: In der Suchliste steht links der Code statt des Titels | `suche: code` |
| `aufdecken:` | anderer Text für das Lösungsfeld | `aufdecken: Tippen für die Antwort` |

### Felder einer Karte

| Feld | Wofür | Art |
|---|---|---|
| (normale Zeilen) | der Text | alle |
| `text:` | auch der Text (wenn man ihn als Feld schreiben will) | alle |
| `code:` | Code in Code-Schrift, höchstens **32 Zeichen pro Zeile** (sonst Umbruch auf dem CYD) | `lernkarten` |
| `loesung:` | Lösung, erst nach Antippen sichtbar | `lernkarten` |
| `bild:` | Name eines Bildes aus [BILDER.md](BILDER.md) | `lernkarten` |
| `symbol:` | Name eines Schaltzeichens aus [BILDER.md](BILDER.md) | `bauteile` |
| `formelzeichen:`, `einheit:`, `formel:` | die drei Zeilen neben dem Schaltzeichen | `bauteile` |
| `verbindung:`, `geraete:`, `leitung:` | gezeichnetes Verbindungsbild, siehe unten | `lernkarten` |

Beispiel Lernkarte mit Bild und Lösung:

```
=== Fehler: Parallelversatz
bild: mech.fehler_parallel
Fehler: Das Ritzel läuft unrund.
loesung:
    Ursache: Die Mittelachsen liegen nicht auf einer Linie, sondern sind parallel verschoben (Abstand e).
```

Beispiel Bauteil:

```
=== Widerstand
symbol: widerstand
formelzeichen: R
einheit: Ohm (Ω)
formel: U = R * I
Begrenzt den Strom im Stromkreis.
```

#### Schnittstellen (Verbindungsbild)

Für Karten wie UART oder I2C wird das Bild aus diesen Feldern gezeichnet:

```
=== UART
verbindung: punkt
geraete: µC | Modul
leitung: TX > RX
leitung: RX < TX
leitung: GND - GND
TX (senden) kommt immer an RX (empfangen), also über Kreuz.
```

- `verbindung:` `punkt` (zwei Geräte), `bus` (drei Geräte an gemeinsamen Leitungen), `busr` (Bus mit Abschlusswiderständen) oder `funk`.
- `geraete:` die Namen, getrennt mit ` | `. Bei `funk` ist der dritte Teil der Text an den Funkwellen.
- `leitung:` (bis zu 4 Mal): links, Richtung, rechts. Richtung: `>` nach rechts, `<` nach links, `=` beide Richtungen, `-` ohne Pfeil.
  Bei `bus` reicht der Name: `leitung: SDA`.

### Zeichen

Die Schrift kennt alle normalen Buchstaben mit Umlauten und Akzenten (ä ö ü ß ñ é …) und
diese Sonderzeichen: `Ω Δ, alle griechischen Kleinbuchstaben α bis ω, µ ° ± ² ³ ½ · × ÷ → ← ↔ ↑ ↓ ≈ √ ≠ ≤ ≥ ∑ ∞ ∧ ∨ ⊕ – … „ “ •`.
Andere Zeichen (z. B. Emojis) werden als leeres Kästchen angezeigt.
In `code:` gibt es nur ASCII, Umlaute und `← ↑ → ↓`.

### Vor dem Kopieren prüfen

Das Skript prüft alle Dateien auf Fehler: unbekannte `art:`, Bild- oder Schaltzeichen-Namen, die es nicht gibt,
Zeichen, die die Schrift nicht kennt, zu lange Code-Zeilen und zu lange Titel.

```
python3 SD_Version/Werkzeuge/pruefen.py          (prüft den Ordner SD_Version/SD-Karte)
python3 SD_Version/Werkzeuge/pruefen.py E:\      (prüft die Karte selbst)
```

Am Ende steht `… Karten geprüft: 0 Fehler, 0 Warnungen`, dann ist alles gut.

## Lernfortschritt

- „Gewusst“ und die Stelle, an der man aufgehört hat, werden wie beim normalen Lernhelper im **Flash des ESP32** gespeichert, nicht auf der Karte.
- Der Fortschritt gehört zum **Pfad** der Datei (z. B. `/01_maschinenelemente/2_fragen.txt`).
  - Neue Karten **am Ende** der Datei anfügen: Der Fortschritt der alten bleibt.
  - Karten **in der Mitte** einfügen oder löschen: Die „Gewusst“-Haken verrutschen.
  - Datei **umbenennen** oder verschieben: Sie fängt wieder bei null an.
- Zwei verschiedene Karten mit gleichem Dateipfad teilen sich den Fortschritt.
- *Einstellungen → Lernen → Gewusst löschen* löscht die Haken aller Dateien.

## Grenzen

- Es ist immer nur **eine Datei** im Arbeitsspeicher. Beim CYD (wenig RAM) eine Datei lieber nicht größer als etwa **40 KB** bzw. **1500 Karten** machen. Die größte mitgelieferte Datei (Achsen und Wellen) hat 9 KB.
- Die Suche (Lupe) durchsucht den Ordner und bis zu 4 Unterordner-Ebenen darunter. Sie zeigt 15 Einträge pro Seite.
- Neue **Bilder** und **Schaltzeichen** gehen nur im Programm (`bilder_mechatronik.cpp`, `bauteile.cpp`), nicht über die Karte.
  Danach `python3 SD_Version/Werkzeuge/bilder_liste.py` ausführen, damit BILDER.md stimmt.

## Was noch nicht auf echter Hardware getestet ist

Das Programm wurde im PC-Simulator mit beiden Bildschirmgrößen geprüft: alle 1022 Karten,
alle Menüs, Quiz, Suche und Einstellungen. Die Bilder sind pixelgleich mit dem normalen Lernhelper (der seine Inhalte aus denselben Textdateien erzeugt).
Die **SD-Karte selbst** konnte dabei nicht getestet werden:

- **Waveshare:** Der CS-Pin der SD-Karte hängt am IO-Expander (EXIO4). Er wird einmal auf LOW gestellt und bleibt so.
  Der SD-Bibliothek wird als Platzhalter GPIO15 gegeben (der ist am Board für RS485 gedacht, das der Lernhelper nicht benutzt).
  Pins: MOSI 11, SCK 12, MISO 13.
- **CYD:** Touch und SD-Karte teilen sich einen SPI-Bus. Das Programm schaltet den Bus zum Lesen auf die SD-Pins
  (CS 5, SCK 18, MISO 19, MOSI 23) und danach zurück auf den Touch.
- Wie viel Arbeitsspeicher beim CYD mit großen Dateien und gleichzeitig offener Suche übrig bleibt. Siehe *Einstellungen → Gerät → Info → Freier Arbeitsspeicher*.

Wenn etwas davon nicht klappt (z. B. „Keine SD-Karte gefunden“, obwohl sie steckt, oder der Touch reagiert nach dem Lesen nicht mehr),
sag Bescheid, was auf dem Bildschirm steht.

## Werkzeuge

| Datei | Wofür |
|---|---|
| `Werkzeuge/pruefen.py` | Dateien vor dem Kopieren prüfen |
| `Werkzeuge/bilder_liste.py` | BILDER.md neu schreiben |
| `Werkzeuge/kartenformat.py` | liest eine Datei genauso wie der Lernhelper (wird von den anderen benutzt) |
| `Werkzeuge/flash_inhalt.py` | schreibt aus den Textdateien `inhalt.cpp` für den normalen Lernhelper (beide Boards). Nach jeder Änderung an den Textdateien ausführen |
