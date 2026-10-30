#!/usr/bin/env python3
# ============================================================
# BILDERLISTE SCHREIBEN
#
# Schreibt SD_Version/BILDER.md: alle Bilder ("bild: ...") und
# Schaltzeichen ("symbol: ..."), die das Programm kennt, und auf
# welcher Karte sie gerade benutzt werden.
#
# Aufruf (nach einer Änderung an den bilder_*.cpp):
#   python3 SD_Version/Werkzeuge/bilder_liste.py
# ============================================================

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kartenformat import lesen  # noqa: E402

HIER = os.path.dirname(os.path.abspath(__file__))
SD = os.path.join(HIER, '..')
PROJEKT = os.path.join(SD, 'Waveshare_4.3_Zoll', 'Lernhelper_SD_Waveshare')
KARTE = os.path.join(SD, 'SD-Karte')

GRUPPEN = [
    ('bilder_schaltung.cpp', 'Schaltungen'),
    ('bilder_opv.cpp', 'Operationsverstärker'),
    ('bilder_mosfet.cpp', 'MOSFET'),
    ('bilder_oszi.cpp', 'Oszilloskop'),
    ('bilder_informatik.cpp', 'Informatik'),
    ('bilder_mikro.cpp', 'Mikrocontroller'),
]


def benutzung():
    """Name -> Liste von 'datei: Kartentitel'"""
    wo = {}
    for ordner, unterordner, dateien in os.walk(KARTE):
        unterordner.sort()
        for name in sorted(dateien):
            if not name.endswith('.txt') or name == '_titel.txt':
                continue
            pfad = os.path.join(ordner, name)
            rel = os.path.relpath(pfad, KARTE).replace(os.sep, '/')
            _, karten = lesen(open(pfad, encoding='utf-8').read())
            for k in karten:
                for feld in ('bild', 'symbol'):
                    if feld in k:
                        wo.setdefault((feld, k[feld]), []).append(f'{rel}: {k["titel"]}')
    return wo


def zelle(text):
    return text.replace('|', '\\|').replace('\n', ' ')


def main():
    wo = benutzung()
    z = ['# Bilder und Schaltzeichen',
         '',
         'Diese Namen kann man in den Dateien auf der SD-Karte benutzen.',
         'Die Bilder selbst sind im Programm (Flash), nicht auf der Karte: sie werden',
         'mit Linien und Formen gezeichnet, deshalb gibt es nur diese hier.',
         '',
         '- `bild: name` geht bei `art: lernkarten`.',
         '- `symbol: name` geht bei `art: bauteile`.',
         '',
         'Automatisch erzeugt von `Werkzeuge/bilder_liste.py`.',
         '']

    z += ['## Schaltzeichen (`symbol:`)', '', '| Name | benutzt auf |', '|---|---|']
    text = open(os.path.join(PROJEKT, 'bauteile.cpp'), encoding='utf-8').read()
    for name in re.findall(r'\{ "(\w+)", Symbol::\w+ \}', text):
        z.append(f'| `{name}` | {zelle(", ".join(k.split(": ", 1)[1] for k in wo.get(("symbol", name), [])))} |')
    z.append('')

    for datei, titel in GRUPPEN:
        text = open(os.path.join(PROJEKT, datei), encoding='utf-8').read()
        z += [f'## {titel} (`bild:`)', '', '| Name | benutzt auf |', '|---|---|']
        for name in re.findall(r'\{ "([\w.]+)", \w+ \}', text):
            z.append(f'| `{name}` | {zelle("; ".join(wo.get(("bild", name), [])))} |')
        z.append('')

    z += ['## Schnittstellen-Bilder (`verbindung:`)', '',
          'Für Karten mit Verbindungsbild (siehe README, Abschnitt Schnittstellen):', '',
          '| Name | Bild |', '|---|---|',
          '| `punkt` | zwei Geräte, Leitungen dazwischen |',
          '| `bus` | drei Geräte an gemeinsamen Leitungen |',
          '| `busr` | Bus mit Abschlusswiderständen (z. B. CAN) |',
          '| `funk` | zwei Geräte mit Funkwellen |', '']

    open(os.path.join(SD, 'BILDER.md'), 'w', encoding='utf-8').write('\n'.join(z))
    print('BILDER.md geschrieben')


if __name__ == '__main__':
    main()
