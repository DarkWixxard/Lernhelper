# Gehäuse mit Akku für den Lernhelper: CYD 2,8"

> Die Anleitung für das **Waveshare 4,3"** steht in [ANLEITUNG.md](ANLEITUNG.md).

Ein flaches Gehäuse für die Hosentasche: CYD-Display, Akku, Lademodul, 5-V-Wandler und Ein/Aus-Schalter.

![Gehäuse auseinandergezogen](bilder/explosion.png)

| | |
|---|---|
| **Größe** | **111 × 62 × 21 mm**, etwa wie ein kleines Smartphone, nur dicker |
| **Gewicht** | ca. 120 g mit Akku |
| **Laufzeit** | ca. 7–10 Stunden mit 2000 mAh, mit „Bildschirm aus“ deutlich länger |
| **Laden** | USB-C am Gehäuse, ca. 2–3 Stunden |
| **Teile** | 2 Druckteile, 4 Schrauben |

> **Warum nicht der 10000-mAh-Akku?** Der Akku 1160100 ist 11 × 60 × 100 mm groß. Damit würde das Gehäuse etwa **125 × 70 × 28 mm** groß, für die Hosentasche zu dick. Ein Akku mit **6 mm** Dicke reicht für einen ganzen Lerntag. Den großen Akku kannst du später für eine Tischversion mit dem Waveshare nehmen.

---

## Inhalt

1. [Einkaufsliste](#1-einkaufsliste)
2. [Schaltplan](#2-schaltplan)
3. [Gehäuse anpassen und drucken](#3-gehäuse-anpassen-und-drucken)
4. [Zusammenbauen](#4-zusammenbauen)
5. [Akkuanzeige im Code](#5-akkuanzeige-im-code)
6. [Sicherheit](#6-sicherheit)
7. [Dateien](#7-dateien)

---

## 1. Einkaufsliste

| Anzahl | Teil | Suchbegriff | Wichtig | ca. Preis |
|---|---|---|---|---|
| 1 | **Li-Po-Akku 3,7 V, ca. 2000 mAh** | „LiPo 604060 2000mAh JST PH2.0“ | **höchstens 6 × 40 × 60 mm**, mit Schutzplatine (kleine Platine an den Kabeln) und Stecker JST-PH 2.0 | 7–10 € |
| 1 | **Lademodul TP4056 mit USB-C** | „TP4056 Type-C Lademodul mit Schutzschaltung“ | Die Variante mit **6 Anschlüssen** (B+ B- und OUT+ OUT-) hat die Schutzschaltung. Größe etwa 28 × 17 mm. | 1–2 € (oft im 5er-Pack) |
| 1 | **5-V-Wandler (Step-Up)** | „Pololu U1V11F5“ | 3,7 V → feste 5 V, nur 11 × 10 mm, schaltet nicht von selbst ab | ca. 6 € |
| 1 | Schiebeschalter | „SS12D00G4 Schiebeschalter“ | 8,6 × 3,6 mm Körper | 2 € (10er-Pack) |
| 2 | Widerstand 100 kΩ | „Widerstand 100k 1/4W“ | für die Akkuanzeige | Cent-Betrag |
| 1 | Kondensator 100 nF (optional) | „Keramikkondensator 100nF“ | macht die Akkuanzeige ruhiger | Cent-Betrag |
| 1 | JST-PH-2.0-Buchse mit Kabel | „JST PH 2.0 2 Pin Kabel Buchse“ | damit der Akku steckbar ist | 3 € (Set) |
| 2 | Kabel für die CYD-Buchsen | „JST 1.25 4 Pin Kabel“ | liegen dem CYD oft bei | 3 € (Set) |
| 4 | Schrauben **M2 × 10** | „M2x10 Zylinderkopf Edelstahl“ | schneiden ihr Gewinde selbst in den Kunststoff | 4 € (Sortiment) |
| – | Litze 0,14 mm² (AWG 26), Schrumpfschlauch, doppelseitiges Schaumklebeband, Kaptonband | | | |

**Werkzeug:** Lötkolben, **Multimeter** (zum Prüfen sehr empfohlen), Lineal oder besser Messschieber, 3D-Drucker oder ein Druckdienst.

**Filament:** ca. 35 g **PETG** (verträgt Wärme in der Hosentasche besser) oder PLA.

> **Ohne Pololu?** Billige 5-V-Step-Up-Module (z. B. „MT3608“) gehen auch, sind aber größer. Beim MT3608 muss die Spannung vorher **mit dem Multimeter auf 5,0 V eingestellt** werden. Ab Werk liefert er oft über 20 V, das würde das CYD zerstören. Powerbank-Module wie der **IP5306** schalten bei wenig Strom von selbst ab und sind deshalb ungeeignet.

---

## 2. Schaltplan

```
                USB-C (Laden)
                     │
 Akku          ┌─────┴─────┐            Schalter
 + ─── rot ────┤B+     OUT+├───────────o/ o────┬──────────────┐  A+
 - ─── schw. ──┤B-     OUT-├──┐                │              │
               └───────────┘  │          ┌─────┴─────┐      [100k]
                TP4056        │          │VIN        │        │
                              │          │   Pololu  │        ├────► CYD P3: IO35
                              │          │   5 V     │      [100k]
                              │          │       VOUT├──► CYD P1: VIN (5 V)
                              │          │GND        │        │
                              │          └─────┬─────┘        │
 GND ─────────────────────────┴────────────────┴──────────────┴──► CYD P1: GND
                                                                  CYD P3: GND
```

In Worten:

1. **Akku** an **B+ / B-** des TP4056 (rot = +, schwarz = -). **Polung zweimal prüfen!**
2. **OUT+** des TP4056 an einen Anschluss des **Schalters**. Vom mittleren Anschluss des Schalters weiter zu **VIN** des Pololu. Diese Leitung heißt hier **A+**.
3. **OUT-** des TP4056 an **GND** des Pololu.
4. **VOUT** (5 V) und **GND** des Pololu an die Buchse **P1** des CYD: an **VIN** und **GND**. Die Beschriftung steht auf der Platine neben der Buchse.
5. **Akkuanzeige:** Zwei 100-kΩ-Widerstände in Reihe zwischen **A+** und **GND**. Die Mitte geht an **IO35** der Buchse **P3**, dazu GND von P3 an GND. Optional 100 nF parallel zum unteren Widerstand.

**Warum der Spannungsteiler hinter dem Schalter sitzt:** So fließt bei ausgeschaltetem Gerät gar kein Strom durch die Widerstände. Der Akku wird nicht heimlich leer.

**Laden** geht auch bei ausgeschaltetem Gerät: Der TP4056 lädt den Akku direkt. Die rote LED auf dem Modul heißt „lädt“, die blaue bzw. grüne „voll“.

---

## 3. Gehäuse anpassen und drucken

Die Datei `lernhelper_cyd_gehaeuse.scad` ist ein **einstellbares 3D-Modell**. Sie wird mit **OpenSCAD** geöffnet (kostenlos, [openscad.org](https://openscad.org)).

### Schritt 1: Nachmessen

CYD-Boards sind nicht alle gleich gebaut. Miss an **deinem** Board nach und trage die Werte oben in der Datei ein (Abschnitt „MASSE ZUM NACHMESSEN“):

| Wert | Was messen | Vorgabe |
|---|---|---|
| `platine_l`, `platine_b` | Länge und Breite der Platine | 86 × 50 |
| `display_h` | Wie hoch steht das Display über der Platine? | 4,6 |
| `bauteile_h` | Höchstes Bauteil auf der Rückseite | 4,5 |
| `bild_mitte_x` | Linke Platinenkante (Seite mit Micro-USB) bis zur **Mitte des leuchtenden Bildes** | 40 |
| `bild_mitte_y` | Untere Platinenkante bis zur Mitte des Bildes | 25 |
| `usb_mitte_y` | Untere Platinenkante bis zur Mitte der Micro-USB-Buchse | 25 |

Am einfachsten misst du bei eingeschaltetem Display.

### Schritt 2: Testteil drucken (10 Minuten)

`teil = "test";` einstellen, rendern (F6), als STL exportieren und drucken. Das ist eine 1 mm dünne Platte mit dem Fenster und einer Kante zum Anlegen. Leg sie auf das CYD: Liegt das Fenster genau über dem Bild? Wenn nicht, `bild_mitte_x` bzw. `bild_mitte_y` anpassen und nochmal testen.

### Schritt 3: Die zwei Teile drucken

| Teil | Einstellung | Druckzeit (ca.) | Lage auf dem Druckbett |
|---|---|---|---|
| Rahmen vorne | `teil = "vorne";` | 1 h | Fenster nach unten (ist im Modell schon so gedreht) |
| Schale hinten | `teil = "hinten";` | 2 h | Boden nach unten |

- **Schichthöhe** 0,2 mm, **Wände** 3 Linien, **Füllung** 20 %
- **Keine Stützen** nötig
- Fertige STL-Dateien mit den Vorgabe-Maßen liegen schon in diesem Ordner. Sie passen aber nur, wenn dein Board genau die Vorgabe-Maße hat.

---

## 4. Zusammenbauen

1. **Verlöten** wie im Schaltplan, **noch ohne Gehäuse**. Lötstellen mit Schrumpfschlauch isolieren.
2. **Testen, bevor der Akku angesteckt wird:** Das Multimeter muss am Ausgang des Pololu (VOUT gegen GND) etwa **5,0 V** zeigen, sobald Akku und Schalter an sind. Erst dann P1 am CYD anstecken.
3. **Einschalten:** Das Display muss starten. Oben rechts im Hauptmenü erscheint der Akkustand.
4. **Einbauen** in die Schale hinten:
   - Akku auf doppelseitiges Schaumklebeband in sein Fach, links.
   - Lademodul ins Fach unten rechts, USB-C genau in die Öffnung der rechten Wand. Mit einem Tropfen Heißkleber sichern.
   - Pololu ins Fach oben rechts.
   - Schalter von innen in die Führung an der rechten Wand, Hebel durch den Schlitz.
   - Ein Stück **Kaptonband** über die Akku-Oberseite kleben, damit keine Lötstelle der CYD-Platine den Akku berühren kann.
5. **CYD einlegen:** Display nach oben, Micro-USB-Buchse links an der Öffnung. Die Platine liegt auf den vier Stützen in den Ecken.
6. **Rahmen aufsetzen** und von hinten mit den 4 Schrauben M2 × 10 verschrauben. **Nicht zu fest**, sonst drückt der Rahmen auf das Display.

**Programmieren:** Die Micro-USB-Buchse des CYD ist links von außen erreichbar. **Vorher den Schalter ausschalten!** Sonst arbeiten USB und Akku gegeneinander.

---

## 5. Akkuanzeige im Code

Die Anzeige ist schon im Code eingebaut:

- **Hauptmenü:** oben rechts Batterie-Symbol und Prozent. Unter 10 % wird sie rot.
- **Einstellungen → Gerät → Info:** Prozent und Spannung, z. B. „62 % (3,90 V)“.

Eingestellt wird sie in `board.h`:

```cpp
constexpr int   AKKU_PIN    = 35;     // -1 = keine Akkuanzeige
constexpr float AKKU_TEILER = 2.0f;   // zwei gleiche Widerstände
```

- **Ohne Akku** `AKKU_PIN` auf `-1` setzen. Sonst kann ein offener Pin eine falsche Anzeige ergeben.
- Zeigt die Anzeige z. B. 3,8 V, während dein Multimeter am Akku 3,9 V misst, kannst du `AKKU_TEILER` etwas anpassen: `2.0f * 3.9 / 3.8 ≈ 2.05f`.
- Die Prozente kommen aus einer Tabelle für Li-Ion-Akkus (`akku.cpp`). Voll sind 4,2 V, leer etwa 3,3 V.

---

## 6. Sicherheit

- **Nur Akkus mit Schutzschaltung** und ein TP4056 **mit** Schutzschaltung (6 Anschlüsse).
- **Polung prüfen**, bevor der Akku das erste Mal angesteckt wird.
- Den Akku **nicht quetschen, knicken oder durchstechen**. Die Fächer im Gehäuse haben etwas Luft, damit er nicht eingeklemmt wird.
- **Nicht direkt an die Akkulaschen löten**, die Kabel oder den Stecker benutzen.
- Ein **aufgeblähter Akku** ist kaputt: nicht mehr laden, ausbauen, beim Wertstoffhof oder im Handel abgeben.
- Die ersten Male **nicht unbeaufsichtigt laden**. Nicht in der prallen Sonne liegen lassen, z. B. im Auto.

---

## 7. Dateien

| Datei | Inhalt |
|---|---|
| `lernhelper_cyd_gehaeuse.scad` | Einstellbares 3D-Modell (OpenSCAD) |
| `lernhelper_cyd_vorne.stl` | Rahmen vorne, druckfertig (Vorgabe-Maße) |
| `lernhelper_cyd_hinten.stl` | Schale hinten, druckfertig (Vorgabe-Maße) |
| `lernhelper_cyd_test.stl` | Testplatte für die Lage des Fensters |
| `bilder/` | Ansichten des Modells |
| `step/lernhelper_cyd_vorne.step`, `..._hinten.step` | Die Teile als **STEP** zum Öffnen in **SolidWorks**, Fusion 360, FreeCAD usw. |
| `step/lernhelper_cyd_zusammen.step` | Beide Teile zusammengebaut |

### In SolidWorks öffnen

**Datei → Öffnen**, als Dateityp „STEP (*.step; *.stp)“ wählen und die Datei öffnen. Die Teile kommen als echte Volumenkörper mit Flächen und Kanten. Man kann darin messen, Schnitte machen und sie mit **Datei → Speichern unter** als `.SLDPRT` bzw. die Baugruppe als `.SLDASM` speichern.

Die STEP-Dateien haben die Vorgabe-Maße. Wenn du in der `.scad`-Datei Maße änderst, ändere sie auch in `step/gehaeuse_step.py` und starte es neu (`pip install cadquery`, dann `python gehaeuse_step.py`). Oder du änderst die Teile direkt in SolidWorks.

> **Hinweis:** Das Gehäuse ist am Computer konstruiert, aber noch nicht gedruckt und an einem echten CYD ausprobiert. Deshalb gibt es das Testteil und die Maße zum Nachmessen. Wenn etwas nicht passt, schick mir deine Messwerte, dann passe ich das Modell an.
