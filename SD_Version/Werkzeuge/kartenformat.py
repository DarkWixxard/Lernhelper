# ============================================================
# KARTENFORMAT
#
# Liest eine Textdatei von der SD-Karte genauso, wie es der
# Lernhelper tut (inhalt.cpp). Wird von den Werkzeugen benutzt,
# um geschriebene Dateien zu prüfen.
#
#   titel: VOKABELN            <- Kopf: gilt für die ganze Datei
#   art: karteikarten
#
#   === hola                   <- neue Karte, dahinter der Titel
#   hallo                      <- normale Zeilen: der Text
#
#   === Ohmsches Gesetz
#   bild: schaltung.s_ohm      <- Feld in einer Zeile
#   code:                      <- Feld über mehrere Zeilen:
#       print(1)                  jede Zeile 4 Leerzeichen eingerückt
#   loesung:
#       I = U / R
#
# Zeilen, die mit # beginnen, sind Kommentare.
# ============================================================

import re

# Felder einer Karte. "leitung" darf mehrfach vorkommen.
SCHLUESSEL = ('bild', 'code', 'text', 'loesung', 'symbol', 'formelzeichen',
              'einheit', 'formel', 'verbindung', 'geraete', 'leitung')

FELD_RE = re.compile(r'^(' + '|'.join(SCHLUESSEL) + r'):(.*)$')
KOPF_RE = re.compile(r'^([a-z_]+):(.*)$')


def _ende(zeilen):
    while zeilen and zeilen[-1] == '':
        zeilen.pop()
    return '\n'.join(zeilen)


def lesen(text):
    """Gibt (kopf, karten) zurück. kopf und jede Karte sind Dicts."""
    if text.startswith('﻿'):
        text = text[1:]
    text = text.replace('\r', '')
    kopf, karten = {}, []
    karte = None
    feld = None          # (name, zeilen, ziel)
    normal = []          # normale Textzeilen der Karte

    def feld_fertig():
        nonlocal feld
        if feld is None:
            return
        name, zeilen, ziel = feld
        wert = _ende(zeilen)
        if name == 'leitung' and 'leitung' in ziel:
            ziel['leitung'] += '\n' + wert
        else:
            ziel[name] = wert
        feld = None

    def karte_fertig():
        feld_fertig()
        if karte is None:
            return
        rest = _ende(normal)
        if rest:
            karte['text'] = (karte['text'] + '\n' + rest) if 'text' in karte else rest
        karten.append(karte)

    for zeile in text.split('\n'):
        if zeile.startswith('==='):
            karte_fertig()
            karte = {'titel': zeile[3:].strip()}
            normal = []
            continue
        if feld is not None and (zeile.startswith('    ') or zeile == ''):
            feld[1].append(zeile[4:])
            continue
        feld_fertig()
        if zeile.startswith('#'):
            continue
        if karte is None:
            m = KOPF_RE.match(zeile)
            if m:
                rest = m.group(2).strip()
                feld = (m.group(1), [rest] if rest else [], kopf)
            continue
        m = FELD_RE.match(zeile)
        if m:
            rest = m.group(2).strip()
            feld = (m.group(1), [rest] if rest else [], karte)
            continue
        if zeile == '' and not normal:
            continue
        normal.append(zeile)
    karte_fertig()
    return kopf, karten
