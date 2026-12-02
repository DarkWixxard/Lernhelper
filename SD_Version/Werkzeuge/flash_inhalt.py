#!/usr/bin/env python3
# ============================================================
# INHALT FÜR DEN NORMALEN LERNHELPER ERZEUGEN
#
# Die Inhalte werden nur EINMAL geschrieben: als Textdateien in
# SD_Version/SD-Karte. Dieses Skript macht daraus die Datei
# inhalt.cpp für den normalen Lernhelper (Inhalte im Flash) und
# schreibt sie in beide Sketch-Ordner (CYD und Waveshare).
#
# Aufruf (nach jeder Änderung an den Textdateien):
#   python3 SD_Version/Werkzeuge/flash_inhalt.py
#
# Was geht:
#   - jeder Ordner auf der Karte wird ein Knopf im Hauptmenü
#   - art: lernkarten     -> Lernkarten (Bild, Code, Text, Lösung)
#   - art: karteikarten   -> Karteikarten, mit "quiz:" auch ein Quiz
# Unterordner im Ordner und art: bauteile gibt es (noch) nur in
# der SD-Version, sie werden hier übersprungen (mit Hinweis).
# ============================================================

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kartenformat import lesen  # noqa: E402

HIER = os.path.dirname(os.path.abspath(__file__))
KARTE = os.path.join(HIER, '..', 'SD-Karte')
REPO = os.path.join(HIER, '..', '..')
ZIELE = [
    os.path.join(REPO, 'CYD_2.8_Zoll', 'Lernhelper_CYD', 'inhalt.cpp'),
    os.path.join(REPO, 'Waveshare_4.3_Zoll', 'Lernhelper_Waveshare', 'inhalt.cpp'),
]

AUFDECKEN = 'Tippen für die Lösung'


def c_text(text, einrueckung='        '):
    """Python-Text -> C-String, bei Zeilenumbrüchen über mehrere Zeilen."""
    if text is None or text == '':
        return 'nullptr'
    teile = text.split('\n')
    zeilen = []
    for i, t in enumerate(teile):
        t = t.replace('\\', '\\\\').replace('"', '\\"')
        if i < len(teile) - 1:
            t += '\\n'
        zeilen.append(f'"{t}"')
    if len(zeilen) == 1:
        return zeilen[0]
    return ('\n' + einrueckung).join(zeilen)


def bild_funktion(name):
    """mech.biegung -> mech_biegung"""
    return re.sub(r'\W', '_', name)


def ordner_lesen(pfad):
    titel = {}
    datei = os.path.join(pfad, '_titel.txt')
    if os.path.exists(datei):
        titel, _ = lesen(open(datei, encoding='utf-8').read())
    return titel


def main():
    bilder = set()
    teile = []        # C-Code der Stapel
    bereiche = []     # (titel, knopf, [eintraege])
    hinweise = []

    for nr, ordner in enumerate(sorted(os.listdir(KARTE))):
        pfad = os.path.join(KARTE, ordner)
        if not os.path.isdir(pfad) or ordner.startswith(('.', '_')):
            continue
        kopf = ordner_lesen(pfad)
        b_titel = kopf.get('titel', ordner.upper())
        b_knopf = kopf.get('knopf', b_titel)
        eintraege = []

        for name in sorted(os.listdir(pfad)):
            datei = os.path.join(pfad, name)
            if os.path.isdir(datei):
                hinweise.append(f'{ordner}/{name}: Unterordner gibt es nur in der SD-Version')
                continue
            if not name.endswith('.txt') or name == '_titel.txt':
                continue
            k, karten = lesen(open(datei, encoding='utf-8').read())
            art = k.get('art', '')
            stamm = name[:-4]
            id_ = str(nr) + '_' + re.sub(r'\W', '_', stamm)
            titel = k.get('titel', stamm.upper())
            knopf = k.get('knopf', titel)

            if art == 'lernkarten':
                z = [f'// {ordner}/{name}', f'static const Thema T_{id_}[] =', '{']
                for karte in karten:
                    bild = 'nullptr'
                    if 'bild' in karte:
                        bild = bild_funktion(karte['bild'])
                        bilder.add(bild)
                    z.append('    {')
                    z.append(f'        {c_text(karte["titel"])},')
                    z.append(f'        {bild},')
                    z.append(f'        {c_text(karte.get("code"))},')
                    z.append(f'        {c_text(karte.get("text"))},')
                    z.append(f'        {c_text(karte.get("loesung"))}')
                    z.append('    },')
                z.append('};')
                z.append(f'static Lernstapel L_{id_} = {{ {c_text(titel)}, ANZAHL_VON(T_{id_}), '
                         f'nullptr, nullptr, 0, {c_text(k.get("aufdecken", AUFDECKEN))}, 0, T_{id_} }};')
                teile.append('\n'.join(z))
                eintraege.append(f'{{ E_LERNKARTEN, {c_text(knopf)}, {c_text(titel)}, '
                                 f'&L_{id_}, nullptr, nullptr }}')

            elif art == 'karteikarten':
                speicher = f'g{nr}_{stamm}'[:15]
                umkehrbar = 'true' if k.get('umkehrbar', 'nein') == 'ja' else 'false'
                vorne_code = 'true' if k.get('vorne_code', 'nein') == 'ja' else 'false'
                z = [f'// {ordner}/{name}', f'static const Karte K_{id_}[] =', '{']
                for karte in karten:
                    z.append(f'    {{ {c_text(karte["titel"], "      ")}, '
                             f'{c_text(karte.get("text", ""), "      ")} }},')
                z.append('};')
                z.append(f'static uint16_t R_{id_}[ANZAHL_VON(K_{id_})];')
                z.append(f'static uint8_t  G_{id_}[(ANZAHL_VON(K_{id_}) + 7) / 8];')
                z.append(f'static Stapel S_{id_} = {{ {c_text(titel)}, K_{id_}, ANZAHL_VON(K_{id_}), '
                         f'R_{id_}, G_{id_}, "{speicher}", {umkehrbar}, {vorne_code}, '
                         f'0, false, false, false }};')
                eintraege.append(f'{{ E_KARTEIKARTEN, {c_text(knopf)}, {c_text(titel)}, '
                                 f'nullptr, &S_{id_}, nullptr }}')
                if 'quiz' in k:
                    z.append(f'static AuswahlQuiz Q_{id_} = {{ {c_text(k["quiz"])}, 0, nullptr, nullptr, 0, 0 }};')
                    eintraege.append(f'{{ E_QUIZ, {c_text(k["quiz"])}, {c_text(k["quiz"])}, '
                                     f'nullptr, &S_{id_}, &Q_{id_} }}')
                teile.append('\n'.join(z))

            else:
                hinweise.append(f'{ordner}/{name}: art "{art}" gibt es nur in der SD-Version')

        if eintraege:
            bereiche.append((b_titel, b_knopf, f'E_{nr}', eintraege))

    out = ['// ============================================================',
           '// INHALT',
           '//',
           '// AUTOMATISCH ERZEUGT von SD_Version/Werkzeuge/flash_inhalt.py',
           '// aus den Textdateien in SD_Version/SD-Karte. Nicht von Hand',
           '// ändern: Textdatei ändern und das Skript neu ausführen.',
           '// ============================================================',
           '',
           '#include "screens.h"',
           '',
           '// Bilder aus bilder_mechatronik.cpp',
           ]
    out += [f'void {b}(lv_obj_t *f);' for b in sorted(bilder)]
    out.append('')
    for t in teile:
        out += ['', t]
    out += ['', '', '// ------------------------------------------------------------',
            '// Bereiche (Knöpfe im Hauptmenü)',
            '// ------------------------------------------------------------', '']
    for _, _, name, eintraege in bereiche:
        out.append(f'static const BereichEintrag {name}[] =')
        out.append('{')
        out += [f'    {e},' for e in eintraege]
        out.append('};')
        out.append('')
    out.append('extern const Bereich BEREICHE[] =')
    out.append('{')
    for titel, knopf, name, _ in bereiche:
        out.append(f'    {{ {c_text(titel)}, {c_text(knopf, "      ")}, {name}, ANZAHL_VON({name}) }},')
    out.append('};')
    out.append('')
    out.append('extern const int ANZAHL_BEREICHE = ANZAHL_VON(BEREICHE);')
    out.append('')

    text = '\n'.join(out)
    for ziel in ZIELE:
        open(ziel, 'w', encoding='utf-8').write(text)
        print('geschrieben:', os.path.relpath(ziel, REPO))
    for h in hinweise:
        print('Hinweis:', h)
    print(f'{len(bereiche)} Bereiche, {len(teile)} Stapel')


if __name__ == '__main__':
    main()
