# Gehäuse mit Akku für den Lernhelper: Waveshare 4,3"

Ein Gehäuse zum Mitnehmen für das **Waveshare ESP32-S3-Touch-LCD-4.3**: Display, Akku, Ein/Aus-Schalter und Akkuanzeige.

> Für das **CYD 2,8"** gibt es eine eigene Anleitung: [ANLEITUNG_CYD.md](ANLEITUNG_CYD.md).

![Gehäuse auseinandergezogen](bilder/waveshare_explosion.png)

| | |
|---|---|
| **Größe** | **117 × 79 × 22 mm**, etwa wie ein Smartphone, nur kürzer und dicker |
| **Gewicht** | ca. 200 g mit Akku |
| **Laufzeit** | ca. 5–6 Stunden mit 3000 mAh, mit „Bildschirm aus“ länger |
| **Laden** | über die USB-C-Buchse des Boards, ca. 6 Stunden bei 3000 mAh |
| **Teile** | 2 Druckteile, 4 Schrauben M2 und 4 Schrauben M2,5 |

**Das Gute am Waveshare:** Es hat schon eine **Akku-Buchse mit eingebauter Ladeelektronik** (Buchse „BAT“, Chip CS8501). Es lädt den Akku über USB-C und macht aus den 3,7 V selbst 5 V. Ein Lademodul und einen 5-V-Wandler wie beim CYD brauchst du also **nicht**.

### So sitzt alles im Gehäuse

![Fertig zusammengebaut](bilder/komponenten_zu_beschriftet.png)

![Schnitt durch die Mitte](bilder/komponenten_schnitt_beschriftet.png)

![Schale von oben mit Akku, Schalter und Kabeln](bilder/komponenten_offen_beschriftet.png)

Die Bauteile auf der Rückseite des Boards und die Lage der Buchsen sind von einem Foto des Boards abgemessen und deshalb nur auf etwa 1 mm genau. Die Bilder kommen aus `ansicht_waveshare.scad` (in OpenSCAD öffnen, oben `ansicht` auf `"zu"`, `"schnitt"` oder `"offen"` stellen).

---

## Inhalt

1. [Welcher Akku?](#1-welcher-akku)
2. [Einkaufsliste](#2-einkaufsliste)
3. [Schaltplan](#3-schaltplan)
4. [Gehäuse anpassen und drucken](#4-gehäuse-anpassen-und-drucken)
5. [Zusammenbauen](#5-zusammenbauen)
6. [Akkuanzeige im Code](#6-akkuanzeige-im-code)
7. [Sicherheit](#7-sicherheit)
8. [Dateien](#8-dateien)

---

## 1. Welcher Akku?

Das Board lädt mit **580 mA**. Waveshare empfiehlt deshalb Akkus **bis 2000 mAh**. Größere gehen auch, das Laden dauert dann nur entsprechend länger.

| Akku | Maße (D × B × L) | Laufzeit ca. | Laden ca. | Gehäusedicke |
|---|---|---|---|---|
| 604060, 2000 mAh | 6 × 40 × 60 mm | 3–4 h | 4 h | 22 mm |
| **605080, ca. 3000 mAh** (Empfehlung) | 6 × 50 × 80 mm | 5–6 h | 6 h | **22 mm** |
| 1160100, 10000 mAh (dein Akku) | 11 × 60 × 100 mm | 15–18 h | 18 h und mehr | 27 mm |

**Mit deinem 10000-mAh-Akku** wird das Gehäuse 27 mm dick. Für die Hosentasche ist das zu klobig, und über Nacht wird er nicht ganz voll. Außerdem ist er dann so lang, dass für den Schalter kein Platz bleibt. Für die Tasche ist ein **6 mm dünner Akku mit etwa 3000 mAh** der beste Kompromiss.

Die Werte trägst du oben in `lernhelper_waveshare_gehaeuse.scad` ein (`akku_l`, `akku_b`, `akku_d`). Das Fach wird dann passend gedruckt.

---

## 2. Einkaufsliste

| Anzahl | Teil | Suchbegriff | Wichtig | ca. Preis |
|---|---|---|---|---|
| 1 | **Li-Po-Akku 3,7 V** | „LiPo 605080 3000mAh JST PH2.0“ | **6 mm dick**, höchstens 60 × 90 mm, mit Schutzplatine, Stecker **JST-PH 2.0** (2 Pin) | 8–12 € |
| 1 | Schiebeschalter | „SS12D00G4 Schiebeschalter“ | 8,6 × 3,6 mm Körper | 2 € (10er-Pack) |
| 2 | Widerstand 100 kΩ | „Widerstand 100k 1/4W“ | für die Akkuanzeige | Cent-Betrag |
| 1 | Kondensator 100 nF (optional) | „Keramikkondensator 100nF“ | macht die Akkuanzeige ruhiger | Cent-Betrag |
| 1 | Kabel für den Anschluss „Sensor“ | liegt dem Board meist bei | sonst passendes Kabel zur Buchse | – |
| 1 | JST-PH-2.0-Kabel mit Stecker | „JST PH 2.0 2 Pin Kabel Stecker“ | falls die Polung am Akku falsch ist (siehe unten) | 3 € (Set) |
| 4 | Schrauben **M2 × 10** | „M2x10 Zylinderkopf Edelstahl“ | halten den Rahmen, schneiden ihr Gewinde selbst in den Kunststoff | 4 € (Sortiment) |
| 4 | Schrauben **M2,5 × 10** | „M2.5x10 Zylinderkopf Edelstahl“ | halten das Board an seinen Abstandshaltern (Länge siehe Schritt 1 unten) | 3 € (Sortiment) |
| – | Litze 0,14 mm² (AWG 26), Schrumpfschlauch, doppelseitiges Schaumklebeband, Kaptonband | | | |

**Werkzeug:** Lötkolben, **Multimeter** (für die Polung des Akkus unbedingt), Lineal oder Messschieber, 3D-Drucker oder ein Druckdienst.

**Filament:** ca. 55 g **PETG** (verträgt Wärme in der Hosentasche besser) oder PLA.

**Zusammen etwa 20 €**, ohne Drucker und Werkzeug.

---

## 3. Schaltplan

So sieht die Verkabelung aus, mit echten Bauteilen und Kabelfarben:

![Verdrahtung mit Akku, Schalter und Akkuanzeige](bilder/verdrahtung_waveshare.png)

Darunter dasselbe noch einmal als Schaltplan:

```
   Akku 3,7 V                Schalter
    + ─── rot ──────────────o/ o──────┬────────────────► Board: BAT +
                                      │
                                    [100k]
                                      │
                                      ├────────────────► Board: Sensor, IO6 (AD)
                                      │
                                    [100k]   (100nF parallel, optional)
                                      │
    - ─── schwarz ────────────────────┴────────────────► Board: BAT -
                                                         Board: Sensor, GND
```

In Worten:

1. Den **Schalter** in die **rote Plus-Leitung** zwischen Akku und Stecker löten.
2. **Akkuanzeige:** Zwei 100-kΩ-Widerstände in Reihe von **Plus (hinter dem Schalter)** nach **Minus**. Die Mitte zwischen den Widerständen geht an den Anschluss **„Sensor“** des Boards, an den Pin **IO6** (bzw. „AD“). Minus geht an **GND** desselben Anschlusses. Die Beschriftung steht auf der Platine.
3. Den Stecker in die Buchse **„BAT“** des Boards stecken. **Vorher die Polung prüfen!** (siehe unten)

**Warum der Spannungsteiler hinter dem Schalter sitzt:** So fließt bei ausgeschaltetem Gerät kein Strom durch die Widerstände.

**Laden:** USB-C-Kabel an das Board stecken. Weil der Schalter den Akku abtrennt, muss er **zum Laden auf „an“** stehen. Mit „Bildschirm aus“ in den Einstellungen braucht das Gerät dabei kaum Strom. Die LED **CHG** auf dem Board leuchtet beim Laden, **DONE**, wenn der Akku voll ist.

### Polung des Akkusteckers prüfen (wichtig!)

Bei JST-PH-Steckern ist die Belegung **nicht einheitlich**. Viele günstige Akkus haben Plus und Minus genau andersherum als das Board. Verpolt kann das Board kaputtgehen.

1. Auf der Platine neben der Buchse „BAT“ stehen **+** und **-**.
2. Mit dem Multimeter am Akkustecker messen, welcher Kontakt Plus ist (rotes Kabel ist meist, aber nicht immer, Plus).
3. Passt es nicht: Die Metallkontakte lassen sich mit einer Nadel aus dem Stecker lösen (kleine Lasche anheben) und tauschen. Oder ein neues Kabel mit Stecker anlöten.

---

## 4. Gehäuse anpassen und drucken

Die Datei `lernhelper_waveshare_gehaeuse.scad` ist ein **einstellbares 3D-Modell**. Sie wird mit **OpenSCAD** geöffnet (kostenlos, [openscad.org](https://openscad.org)).

### Schritt 1: Nachmessen

Die Vorgaben stammen aus den Angaben von Waveshare (Board 106,1 × 67,8 mm, Bild 95 × 54 mm). Einige Werte gibt es nicht genau, die musst du an **deinem** Board nachmessen und oben in der Datei eintragen:

| Wert | Was messen | Vorgabe |
|---|---|---|
| `platine_l`, `platine_b` | Länge und Breite des Boards (Glas) | 106,1 × 67,8 |
| `display_h` | Wie hoch steht das Display mit Touch-Glas über der Platine? | 4,8 |
| **`stift_h`** | **Wie hoch stehen die vier Messing-Abstandshalter an den Ecken der Rückseite über der Platine?** (Wichtigster Wert!) | 6,0 |
| `stift_abst` | Kante des Boards bis zur Mitte eines Abstandshalters | 3,7 |
| `bauteile_h` | Höchstes Teil über dem Akku (Stecker, USB-C, Taster) | 6,0 |
| `bild_mitte_x` | Linke Kante bis zur **Mitte des leuchtenden Bildes** | 53 |
| `bild_mitte_y` | Untere Kante bis zur Mitte des Bildes (das Bild sitzt nicht in der Mitte des Boards) | 31,5 |
| `usb_seite`, `usb_mitten` | An welcher Seite sitzen die USB-C-Buchsen, und wo sind ihre Mitten? | links, 12,9 und 32,9 |
| `akku_l`, `akku_b`, `akku_d` | Maße deines Akkus | 80, 50, 6 |

Das Board liegt dabei mit dem **Display nach vorne** vor dir, die beiden **USB-C-Buchsen an der linken Kante**. „Links“ und „unten“ beziehen sich auf diese Lage. Unten ist dann die Kante mit den Tastern BOOT und RESET und dem Kartenhalter.

**Abstandshalter:** Die Schale steht mit vier Säulen auf den Abstandshaltern und wird von hinten mit vier Schrauben M2,5 hineingeschraubt. Ist `stift_h` zu klein eingetragen, sind die Säulen zu hoch und das Gehäuse geht nicht zu. Ist er etwas zu groß, bleibt nur ein kleiner Spalt, und die Schrauben ziehen das Board an die Säulen. Im Zweifel also lieber 0,5 mm mehr eintragen. Die passende Schraubenlänge zeigt OpenSCAD unten im Fenster an („Schrauben fürs Board: M2,5 x …“).

### Schritt 2: Testteil drucken (10 Minuten)

`teil = "test";` einstellen, rendern (F6), als STL exportieren und drucken. Das ist eine 1 mm dünne Platte mit dem Fenster und einer Kante zum Anlegen. Leg sie auf das Board: Liegt das Fenster genau über dem Bild? Wenn nicht, `bild_mitte_x` bzw. `bild_mitte_y` anpassen.

### Schritt 3: Die zwei Teile drucken

| Teil | Einstellung | Druckzeit (ca.) | Lage auf dem Druckbett |
|---|---|---|---|
| Rahmen vorne | `teil = "vorne";` | 1,5 h | Fenster nach unten (ist im Modell schon so gedreht) |
| Schale hinten | `teil = "hinten";` | 3 h | Boden nach unten |

- **Schichthöhe** 0,2 mm, **Wände** 3 Linien, **Füllung** 20 %
- **Keine Stützen** nötig
- Die fertigen STL-Dateien in diesem Ordner sind mit den Vorgabe-Maßen gerechnet. Nach dem Nachmessen besser neu exportieren.

---

## 5. Zusammenbauen

1. **Polung prüfen** (siehe oben), dann **verlöten** wie im Schaltplan, **noch ohne Gehäuse**. Alle Lötstellen mit Schrumpfschlauch isolieren, auch die Widerstände.
2. **Testen:** Schalter an, Akku in „BAT“ stecken. Das Board muss starten, oben rechts im Hauptmenü erscheint der Akkustand. USB-C anstecken, die LED **CHG** muss leuchten.
3. **Einbauen** in die Schale hinten:
   - Akku auf doppelseitiges Schaumklebeband in sein Fach.
   - **Kaptonband** über die Akku-Oberseite, damit keine Lötstelle oder spitze Kontakte des Boards den Akku berühren.
   - Schalter in die Führung an der **unteren Wand rechts** legen (flach auf den Boden), Hebel durch den Schlitz. Mit einem Tropfen Heißkleber sichern.
   - Kabel und Widerstände in den freien Platz rechts neben dem Akku legen, nicht über die Säulen.
4. **Board einlegen:** Display nach unten in den Rahmen vorne, dann die Schale so aufsetzen, dass die beiden USB-C-Buchsen vor ihren Öffnungen liegen. Die Säulen stehen jetzt auf den Abstandshaltern.
   Der Kartenhalter der microSD-Karte liegt dann vor dem breiten Schlitz in der unteren Wand, über dem Schlitz für den Schalter.
5. **Board festschrauben:** Von hinten die 4 Schrauben **M2,5** durch die Säulen in die Abstandshalter drehen. **Nicht zu fest.**
6. **Rahmen festschrauben:** Von hinten die 4 Schrauben **M2 × 10** in den Ecken eindrehen. Auch hier nicht zu fest, sonst drückt der Rahmen auf das Glas.

---

### BOOT und RESET drücken

Im Boden der Schale sind zwei kleine Löcher mit der Aufschrift **BOOT** und **RST** (Reset). Ein Röhrchen führt von dort bis kurz vor den Taster. Mit einem **Zahnstocher** oder einer **aufgebogenen Büroklammer** hineinstecken und leicht drücken, bis es klickt. Zum Hochladen musst du das Gehäuse also nicht mehr aufschrauben.

Falls das Hochladen nicht von selbst startet: **BOOT** gedrückt halten, kurz **RESET** drücken, BOOT loslassen, dann in der Arduino IDE hochladen. Danach einmal RESET drücken.

### microSD-Karte wechseln (für die SD-Karten-Version)

In der unteren Wand ist ein Schlitz mit einer Mulde davor. Dahinter sitzt der Kartenhalter des Boards. Die Karte mit den **Kontakten zum Display hin** (also Richtung Vorderseite) hineinschieben und mit dem Fingernagel oder einem Zahnstocher drücken, bis sie **einrastet**. Zum Herausnehmen noch einmal drücken, dann springt sie ein Stück heraus. Das Gehäuse muss dafür nicht geöffnet werden.

Falls der Schlitz bei deinem Board nicht genau vor dem Kartenhalter liegt: `sd_mitte` in der .scad-Datei anpassen (Mitte des Halters, von der linken Kante gemessen, mit den USB-Buchsen links und dem Display nach vorne).

## 6. Akkuanzeige im Code

Die Anzeige ist schon im Code eingebaut und beim Waveshare **eingeschaltet** (`AKKU_PIN = 6` in `Waveshare_4.3_Zoll/Lernhelper_Waveshare/board.h`).

- **Hauptmenü:** oben rechts Batterie-Symbol und Prozent. Unter 10 % wird sie rot.
- **Einstellungen → Gerät → Info:** Prozent und Spannung, z. B. „62 % (3,90 V)“.

```cpp
constexpr int   AKKU_PIN    = 6;      // -1 = keine Akkuanzeige
constexpr float AKKU_TEILER = 2.0f;   // zwei gleiche Widerstände
```

- **Solange der Spannungsteiler noch nicht angeschlossen ist**, `AKKU_PIN` auf `-1` setzen. Sonst zeigt der offene Pin vielleicht Unsinn an.
- Zeigt die Anzeige z. B. 3,8 V, während dein Multimeter am Akku 3,9 V misst, `AKKU_TEILER` etwas anpassen: `2.0f * 3.9 / 3.8 ≈ 2.05f`.
- Beim Laden zeigt die Anzeige etwas zu viel an, weil die Ladespannung höher ist als die Akkuspannung.

---

## 7. Sicherheit

- **Nur Akkus mit Schutzschaltung** (kleine Platine an den Kabeln).
- **Polung prüfen**, bevor der Akku das erste Mal angesteckt wird.
- Den Akku **nicht quetschen, knicken oder durchstechen**. Das Fach im Gehäuse hat etwas Luft.
- **Nicht direkt an die Akkulaschen löten**, die Kabel benutzen.
- Ein **aufgeblähter Akku** ist kaputt: nicht mehr laden, ausbauen, beim Wertstoffhof oder im Handel abgeben.
- Die ersten Male **nicht unbeaufsichtigt laden**. Nicht in der prallen Sonne liegen lassen, z. B. im Auto.

---

## 8. Dateien

| Datei | Inhalt |
|---|---|
| `lernhelper_waveshare_gehaeuse.scad` | Einstellbares 3D-Modell für das Waveshare (OpenSCAD) |
| `lernhelper_waveshare_vorne.stl` | Rahmen vorne (Vorgabe-Maße) |
| `lernhelper_waveshare_hinten.stl` | Schale hinten (Vorgabe-Maße) |
| `lernhelper_waveshare_test.stl` | Testplatte für die Lage des Fensters |
| `lernhelper_cyd_*` | dasselbe für das CYD, siehe [ANLEITUNG_CYD.md](ANLEITUNG_CYD.md) |
| `ansicht_waveshare.scad` | Ansicht mit allen Teilen im Gehäuse (nur zum Anschauen) |
| `bilder/` | Ansichten der Modelle |
| `step/lernhelper_waveshare_vorne.step`, `..._hinten.step` | Die Teile als **STEP** zum Öffnen in **SolidWorks**, Fusion 360, FreeCAD usw. |
| `step/lernhelper_waveshare_zusammen.step` | Beide Teile zusammengebaut |

### In SolidWorks öffnen

**Datei → Öffnen**, als Dateityp „STEP (*.step; *.stp)“ wählen und die Datei öffnen. Die Teile kommen als echte Volumenkörper mit Flächen und Kanten. Man kann darin messen, Schnitte machen und sie mit **Datei → Speichern unter** als `.SLDPRT` bzw. die Baugruppe als `.SLDASM` speichern.

Die STEP-Dateien haben die Vorgabe-Maße. Wenn du in der `.scad`-Datei Maße änderst, ändere sie auch in `step/gehaeuse_step.py` und starte es neu (`pip install cadquery`, dann `python gehaeuse_step.py`). Oder du änderst die Teile direkt in SolidWorks.

> **Hinweis:** Das Gehäuse ist am Computer konstruiert, aber noch nicht gedruckt und an einem echten Board ausprobiert. Für einige Maße gibt es keine genaue Zeichnung von Waveshare. Deshalb gibt es das Testteil und die Maße zum Nachmessen. Wenn etwas nicht passt, schick mir deine Messwerte, dann passe ich das Modell an.
