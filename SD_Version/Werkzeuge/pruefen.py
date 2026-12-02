#!/usr/bin/env python3
# ============================================================
# SD-KARTE PRÜFEN
#
# Prüft alle Textdateien auf der SD-Karte (oder im Ordner
# SD_Version/SD-Karte), bevor man sie ins Gerät steckt:
#
#   - Ist "art:" bekannt (karteikarten, lernkarten, bauteile)?
#   - Gibt es die Bilder ("bild: ...") und Schaltzeichen
#     ("symbol: ...") im Programm?
#   - Kennt die Schrift alle Zeichen?
#   - Sind Code-Zeilen höchstens 32 Zeichen lang (CYD)?
#   - Sind Titel nicht zu lang?
#
# Aufruf:
#   python3 SD_Version/Werkzeuge/pruefen.py                (Ordner SD-Karte)
#   python3 SD_Version/Werkzeuge/pruefen.py E:\            (die Karte selbst)
# ============================================================

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kartenformat import lesen  # noqa: E402

HIER = os.path.dirname(os.path.abspath(__file__))
PROJEKT = os.path.join(HIER, '..', 'Waveshare_4.3_Zoll', 'Lernhelper_SD_Waveshare')

# Zeichen in der Schrift (siehe lernfont_*.c)
SCHRIFT = set(range(0x20, 0x7F)) | set(range(0xA0, 0x100)) | set(range(0x3B1, 0x3CA)) | {
    0x394, 0x3A9, 0x2013, 0x2026, 0x201C, 0x201E, 0x2022, 0x2190, 0x2192, 0x2194,
    0x2248, 0x221A, 0x2260, 0x2264, 0x2265, 0x3B1, 0x3B2, 0x3B3, 0x3B4, 0x3BB, 0x3C0, 0x3C4,
    0x3C3, 0x3C6, 0x3C8, 0x3C9, 0x2191, 0x2193, 0x2211, 0x221E, 0x2227, 0x2228, 0x2295, 0x0A}
# Zeichen in der Code-Schrift (lerncode_*.c)
CODE_SCHRIFT = set(range(0x20, 0x7F)) | set(range(0xA0, 0x100)) | set(range(0x2190, 0x2194)) | {0x0A}


def bekannte_bilder():
    namen = set()
    for d in os.listdir(PROJEKT):
        if d.startswith('bilder_') and d.endswith('.cpp'):
            text = open(os.path.join(PROJEKT, d), encoding='utf-8').read()
            namen |= set(re.findall(r'\{ "([\w.]+)", \w+ \}', text))
    return namen


def bekannte_symbole():
    text = open(os.path.join(PROJEKT, 'bauteile.cpp'), encoding='utf-8').read()
    return set(re.findall(r'\{ "(\w+)", Symbol::\w+ \}', text))


def main():
    wurzel = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HIER, '..', 'SD-Karte')
    bilder, symbole = bekannte_bilder(), bekannte_symbole()
    fehler = warnungen = karten_gesamt = 0

    def melde(art, ort, text):
        nonlocal fehler, warnungen
        if art == 'FEHLER':
            fehler += 1
        else:
            warnungen += 1
        print(f'{art:8} {ort}: {text}')

    for ordner, unterordner, dateien in os.walk(wurzel):
        unterordner.sort()
        for name in sorted(dateien):
            if not name.endswith('.txt'):
                continue
            pfad = os.path.join(ordner, name)
            rel = os.path.relpath(pfad, wurzel)
            if not re.fullmatch(r'[A-Za-z0-9_.\-/\\]+', rel):
                melde('WARNUNG', rel, 'Umlaute oder Leerzeichen im Namen: lieber nur a-z, 0-9 und _')
            try:
                text = open(pfad, encoding='utf-8').read()
            except UnicodeDecodeError:
                melde('FEHLER', rel, 'Datei ist nicht als UTF-8 gespeichert')
                continue
            kopf, karten = lesen(text)
            if name == '_titel.txt':
                continue
            karten_gesamt += len(karten)
            art = kopf.get('art')
            if art not in ('karteikarten', 'lernkarten', 'bauteile'):
                melde('FEHLER', rel, f'"art:" fehlt oder ist unbekannt ({art!r})')
            if not karten:
                melde('WARNUNG', rel, 'keine Karten (=== fehlt?)')
            for i, k in enumerate(karten, 1):
                ort = f'{rel}, Karte {i} „{k["titel"][:30]}“'
                for feld, wert in k.items():
                    schrift = CODE_SCHRIFT if (feld == 'code' or (feld == 'titel' and kopf.get('vorne_code') == 'ja')) else SCHRIFT
                    for ch in set(wert):
                        if ord(ch) not in schrift:
                            melde('FEHLER', ort, f'Zeichen {ch!r} (U+{ord(ch):04X}) gibt es in der Schrift nicht')
                if 'bild' in k and k['bild'] not in bilder:
                    melde('FEHLER', ort, f'Bild "{k["bild"]}" gibt es nicht (Liste: SD_Version/BILDER.md)')
                if art == 'bauteile' and k.get('symbol') not in symbole:
                    melde('FEHLER', ort, f'Schaltzeichen "{k.get("symbol")}" gibt es nicht (Liste: SD_Version/BILDER.md)')
                for z in k.get('code', '').split('\n'):
                    if len(z) > 32:
                        melde('WARNUNG', ort, f'Code-Zeile länger als 32 Zeichen (bricht auf dem CYD um): {z[:40]}')
                if art != 'karteikarten' and len(k['titel']) > 24:
                    melde('WARNUNG', ort, 'Titel länger als ca. 24 Zeichen, wird evtl. abgeschnitten')
    print(f'\n{karten_gesamt} Karten geprüft: {fehler} Fehler, {warnungen} Warnungen')
    sys.exit(1 if fehler else 0)


if __name__ == '__main__':
    main()
