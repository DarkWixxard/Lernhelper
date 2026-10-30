#!/usr/bin/env python3
# ============================================================
# INHALTE AUS DEM ALTEN PROJEKT ÜBERNEHMEN
#
# Liest die Kartenlisten aus dem Code des alten Lernhelpers
# (Waveshare_4.3_Zoll/Lernhelper_Waveshare/*.cpp) und schreibt:
#
#   1. die Textdateien für die SD-Karte (SD_Version/SD-Karte/)
#   2. die Bilder-Dateien bilder_*.cpp für beide SD-Projekte.
#      Darin stehen die Zeichenfunktionen (Schaltpläne, Oszi-Bilder
#      usw.) mit einem Namen, über den die Textdateien sie finden.
#
# Das braucht man nur einmal. Danach sind die Textdateien auf der
# SD-Karte das Original und werden direkt bearbeitet.
#
# Aufruf (im Ordner des Repos):
#   python3 SD_Version/Werkzeuge/aus_altem_projekt.py
# ============================================================

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kartenformat import lesen, SCHLUESSEL  # noqa: E402

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
ALT = os.path.join(REPO, 'Waveshare_4.3_Zoll', 'Lernhelper_Waveshare')
SD = os.path.join(REPO, 'SD_Version', 'SD-Karte')
PROJEKTE = [os.path.join(REPO, 'SD_Version', 'Waveshare_4.3_Zoll', 'Lernhelper_SD_Waveshare'),
            os.path.join(REPO, 'SD_Version', 'CYD_2.8_Zoll', 'Lernhelper_SD_CYD')]


# ------------------------------------------------------------
# C++-Initialisierer lesen
# ------------------------------------------------------------

ESCAPES = {'n': '\n', 't': '\t', '\\': '\\', '"': '"', "'": "'", '0': '\0'}


def tokens(text):
    """Zerlegt C++-Quelltext in Zeichenketten, Namen und Zeichen."""
    i, n = 0, len(text)
    zeilenanfang = True
    while i < n:
        c = text[i]
        if c == '\n':
            zeilenanfang = True
            i += 1
            continue
        if c in ' \t\r':
            i += 1
            continue
        if zeilenanfang and c == '#':
            while i < n and text[i] != '\n':
                i += 1
            continue
        zeilenanfang = False
        if text.startswith('//', i):
            while i < n and text[i] != '\n':
                i += 1
            continue
        if text.startswith('/*', i):
            i = text.index('*/', i) + 2
            continue
        if c == '"':
            j, s = i + 1, []
            while text[j] != '"':
                if text[j] == '\\':
                    s.append(ESCAPES[text[j + 1]])
                    j += 2
                else:
                    s.append(text[j])
                    j += 1
            yield ('str', ''.join(s))
            i = j + 1
            continue
        if c == "'":
            if text[i + 1] == '\\':
                yield ('chr', ESCAPES[text[i + 2]])
                i += 4
            else:
                yield ('chr', text[i + 1])
                i += 3
            continue
        m = re.match(r'[A-Za-z_]\w*(?:::\w+)*', text[i:])
        if m:
            yield ('id', m.group(0))
            i += len(m.group(0))
            continue
        m = re.match(r'-?\d+(?:\.\d+)?f?', text[i:])
        if m:
            yield ('num', m.group(0))
            i += len(m.group(0))
            continue
        yield ('sym', c)
        i += 1


def wert(tk, pos):
    """Liest einen Wert ab tk[pos]: {...}, Zeichenkette(n), Name, Zahl."""
    art, w = tk[pos]
    if art == 'sym' and w == '{':
        liste, pos = [], pos + 1
        while not (tk[pos] == ('sym', '}')):
            v, pos = wert(tk, pos)
            liste.append(v)
            if tk[pos] == ('sym', ','):
                pos += 1
        return liste, pos + 1
    if art == 'str':
        s = ''
        while tk[pos][0] == 'str':        # "a" "b" gehören zusammen
            s += tk[pos][1]
            pos += 1
        return s, pos
    if art == 'id':
        return (None if w == 'nullptr' else ('ID', w)), pos + 1
    return w, pos + 1


def array(datei, name):
    text = open(os.path.join(ALT, datei), encoding='utf-8').read()
    m = re.search(r'static const \w+ ' + name + r'\[\]\s*=', text)
    if not m:
        sys.exit(f'{datei}: Liste {name} nicht gefunden')
    tk = list(tokens(text[m.end():]))
    v, _ = wert(tk, 0)
    return v


def name_von(v):
    return v[1] if isinstance(v, tuple) else None


# ------------------------------------------------------------
# Textdateien schreiben
# ------------------------------------------------------------

KEY_RE = re.compile(r'^(' + '|'.join(SCHLUESSEL) + r'):')


def ist_einfach(zeilen):
    """Darf der Text ohne "text:" als normale Zeilen dastehen?"""
    for z in zeilen:
        if z.startswith((' ', '\t', '===', '#')) or KEY_RE.match(z):
            return False
    return bool(zeilen) and zeilen[0] != ''


def block(schluessel, wert_):
    zeilen = wert_.split('\n')
    if len(zeilen) == 1 and not wert_.startswith((' ', '\t')):
        return [f'{schluessel}: {wert_}']
    return [f'{schluessel}:'] + [('    ' + z) if z else '' for z in zeilen]


def karte(titel, text=None, felder=()):
    """Eine Karte als Zeilen. felder: Liste von (schlüssel, wert)."""
    out = [f'=== {titel}']
    for k, v in felder:
        if v is not None:
            out += block(k, v)
    if text:
        zeilen = text.split('\n')
        if ist_einfach(zeilen):
            out += zeilen
        else:
            out += block('text', text)
    out.append('')
    return out


def kopf(**werte):
    out = []
    for k, v in werte.items():
        if v is not None:
            out += block(k, v)
    out += ['', '']
    return out


geschrieben = []


def schreiben(pfad, zeilen, erwartet):
    voll = os.path.join(SD, pfad)
    os.makedirs(os.path.dirname(voll), exist_ok=True)
    text = '\n'.join(zeilen).rstrip('\n') + '\n'
    open(voll, 'w', encoding='utf-8').write(text)
    # Gegenprobe: dieselbe Datei wieder einlesen und vergleichen
    k, karten = lesen(text)
    if len(karten) != len(erwartet):
        sys.exit(f'{pfad}: {len(karten)} statt {len(erwartet)} Karten')
    for i, (gelesen, soll) in enumerate(zip(karten, erwartet)):
        for feld, w in soll.items():
            if gelesen.get(feld) != w:
                sys.exit(f'{pfad}, Karte {i + 1}, Feld {feld}:\n{gelesen.get(feld)!r}\nstatt\n{w!r}')
    geschrieben.append((pfad, len(karten)))


def ordner_titel(pfad, titel, knopf=None):
    voll = os.path.join(SD, pfad, '_titel.txt')
    os.makedirs(os.path.dirname(voll), exist_ok=True)
    zeilen = [f'titel: {titel}']
    if knopf:
        zeilen += block('knopf', knopf)
    open(voll, 'w', encoding='utf-8').write('\n'.join(zeilen) + '\n')


def karteikarten(pfad, liste, titel, quiz=None, umkehrbar='ja', vorne_code=None):
    zeilen = kopf(titel=titel, art='karteikarten', quiz=quiz, umkehrbar=umkehrbar,
                  vorne_code=vorne_code)
    erwartet = []
    for vorne, hinten in liste:
        zeilen += karte(vorne, hinten)
        erwartet.append({'titel': vorne, 'text': hinten})
    schreiben(pfad, zeilen, erwartet)


def lernkarten(pfad, eintraege, titel, aufdecken=None, suche=None):
    """eintraege: Dicts mit titel, bild, code, text, loesung (+ Schnittstellen-Felder)"""
    zeilen = kopf(titel=titel, art='lernkarten', aufdecken=aufdecken, suche=suche)
    erwartet = []
    for e in eintraege:
        felder = [(k, e.get(k)) for k in ('bild', 'verbindung', 'geraete')]
        for l in e.get('leitungen', []):
            felder.append(('leitung', l))
        felder += [('code', e.get('code'))]
        zeilen += karte(e['titel'], e.get('text'), felder)
        if e.get('loesung') is not None:
            zeilen += block('loesung', e['loesung']) + ['']
        soll = {k: e.get(k) for k in ('titel', 'bild', 'code', 'text', 'loesung', 'verbindung', 'geraete')}
        if e.get('leitungen'):
            soll['leitung'] = '\n'.join(e['leitungen'])
        erwartet.append(soll)
    schreiben(pfad, zeilen, erwartet)


def thema(e, praefix):
    titel, bild, code, text, loesung = e
    b = name_von(bild)
    return {'titel': titel, 'bild': f'{praefix}.{b}' if b else None,
            'code': code, 'text': text, 'loesung': loesung}


# ------------------------------------------------------------
# Bilder-Dateien erzeugen
# ------------------------------------------------------------

bild_tabellen = []


def bilder(datei, praefix, ende):
    """Schreibt bilder_<praefix>.cpp mit allen Zeichenfunktionen aus
    der alten Datei bis zur Stelle "ende" (Zeichenposition, dort
    beginnen die Inhalte). Gibt die Namen der Bilder zurück."""
    text = open(os.path.join(ALT, datei), encoding='utf-8').read()
    teil = text[:ende]
    # Alten Kopfkommentar weglassen, er beschreibt die alte Seite
    teil = teil[teil.index('#include'):]
    namen = re.findall(r'^static void (\w+)\(lv_obj_t \*f\)', teil, re.M)
    tabelle = 'BILDER_' + praefix.upper()
    eintraege = '\n'.join(f'    {{ "{praefix}.{n}", {n} }},' for n in namen)
    inhalt = f"""// ============================================================
// BILDER: {praefix.upper()}
//
// Automatisch erzeugt von SD_Version/Werkzeuge/aus_altem_projekt.py
// aus {datei} des alten Projekts. Die Textdateien auf der SD-Karte
// rufen die Bilder über ihren Namen auf, z. B.
//   bild: {praefix}.{namen[0]}
// Neue Bilder: Funktion hier schreiben und unten eintragen.
// ============================================================

#include "bilder.h"
{teil.rstrip()}


// ------------------------------------------------------------
// Namen der Bilder
// ------------------------------------------------------------

extern const BildEintrag {tabelle}[] =
{{
{eintraege}
}};

extern const int ANZAHL_{tabelle} = ANZAHL_VON({tabelle});
"""
    for p in PROJEKTE:
        open(os.path.join(p, f'bilder_{praefix}.cpp'), 'w', encoding='utf-8').write(inhalt)
    bild_tabellen.append(tabelle)
    return {f'{praefix}.{n}' for n in namen}


def bilder_registry():
    externs = '\n'.join(f'extern const BildEintrag {t}[];\nextern const int ANZAHL_{t};' for t in bild_tabellen)
    liste = '\n'.join(f'    {{ {t}, &ANZAHL_{t} }},' for t in bild_tabellen)
    inhalt = f"""// ============================================================
// BILDER NACH NAMEN SUCHEN
//
// Automatisch erzeugt von SD_Version/Werkzeuge/aus_altem_projekt.py.
// Kommt eine neue bilder_*.cpp dazu, hier ihre Tabelle eintragen.
// ============================================================

#include <string.h>
#include "bilder.h"

{externs}

struct Tabelle
{{
    const BildEintrag *eintraege;
    const int         *anzahl;
}};

static const Tabelle TABELLEN[] =
{{
{liste}
}};

BildFunktion bild_suchen(const char *name)
{{
    if (name == nullptr) return nullptr;
    for (const Tabelle &t : TABELLEN)
    {{
        for (int i = 0; i < *t.anzahl; i++)
        {{
            if (strcmp(t.eintraege[i].name, name) == 0) return t.eintraege[i].funktion;
        }}
    }}
    return nullptr;
}}
"""
    for p in PROJEKTE:
        open(os.path.join(p, 'bilder.cpp'), 'w', encoding='utf-8').write(inhalt)


def ende_der_bilder(datei):
    t = open(os.path.join(ALT, datei), encoding='utf-8').read()
    return max(m.end() for m in re.finditer(r'// INHALT-BILDER2?-ENDE\n', t))


# ------------------------------------------------------------
# Los geht's
# ------------------------------------------------------------

def sprache(ordner, datei, quiz):
    karteikarten(f'{ordner}/1_vokabeln.txt', array(datei, 'VOKABELN'), 'VOKABELN', quiz=quiz)
    karteikarten(f'{ordner}/2_saetze.txt', array(datei, 'SAETZE'), 'SÄTZE')
    lernkarten(f'{ordner}/3_grammatik.txt',
               [{'titel': t, 'text': x} for t, x in array(datei, 'GRAMMATIK')], 'GRAMMATIK')


def main():
    import shutil
    if os.path.isdir(SD):
        shutil.rmtree(SD)

    # Bilder
    namen = set()
    t = open(os.path.join(ALT, 'schaltungen.cpp'), encoding='utf-8').read()
    namen |= bilder('schaltungen.cpp', 'schaltung',
                    t.index('// ------------------------------------------------------------\n// Inhalte\n'))
    for datei, praefix in (('opv.cpp', 'opv'), ('mosfet.cpp', 'mosfet'), ('oszi.cpp', 'oszi'),
                           ('informatik.cpp', 'informatik'), ('mikrocontroller.cpp', 'mikro')):
        namen |= bilder(datei, praefix, ende_der_bilder(datei))
    bilder_registry()

    # Spanisch und Englisch
    ordner_titel('01_spanisch', 'SPANISCH')
    sprache('01_spanisch', 'spanisch.cpp', 'VOKABEL-QUIZ')
    ordner_titel('02_englisch', 'ENGLISCH')
    sprache('02_englisch', 'englisch.cpp', 'VOKABEL-QUIZ')

    # Elektrotechnik
    E = '03_elektrotechnik'
    ordner_titel(E, 'ELEKTROTECHNIK', 'ELEKTRO-\nTECHNIK')
    bauteile = array('bauteile.cpp', 'BAUTEILE')
    zeilen = kopf(titel='BAUTEILE', art='bauteile', quiz='BAUTEIL-QUIZ')
    erwartet = []
    for name, symbol, fz, einheit, formel, erkl in bauteile:
        sym = name_von(symbol).split('::')[1].lower()
        zeilen += karte(name, erkl, [('symbol', sym), ('formelzeichen', fz),
                                     ('einheit', einheit), ('formel', formel)])
        erwartet.append({'titel': name, 'symbol': sym, 'formelzeichen': fz, 'einheit': einheit,
                         'formel': formel, 'text': erkl})
    schreiben(f'{E}/1_bauteile.txt', zeilen, erwartet)

    sst = []
    for name, art, gl, gr, g3, leitungen, text in array('schnittstellen.cpp', 'SCHNITTSTELLEN'):
        e = {'titel': name, 'text': text}
        art = name_von(art).split('::')[1].lower()
        if art != 'keins':
            e['verbindung'] = art
            e['geraete'] = ' | '.join(g for g in (gl, gr, g3) if g is not None)
            e['leitungen'] = []
            for l in leitungen:
                links, rechts, richtung = l
                e['leitungen'].append(links if rechts is None else f'{links} {richtung} {rechts}')
        sst.append(e)
    lernkarten(f'{E}/2_schnittstellen.txt', sst, 'SCHNITTSTELLEN')

    schaltungen = [{'titel': titel, 'bild': f'schaltung.{name_von(fn)}', 'text': aufgabe, 'loesung': loesung}
                   for titel, fn, aufgabe, loesung in array('schaltungen.cpp', 'SCHALTUNGEN')]
    lernkarten(f'{E}/3_schaltungen.txt', schaltungen, 'SCHALTUNGEN')
    lernkarten(f'{E}/4_opv.txt', [thema(e, 'opv') for e in array('opv.cpp', 'THEMEN')], 'OPV')
    lernkarten(f'{E}/5_mosfet.txt', [thema(e, 'mosfet') for e in array('mosfet.cpp', 'THEMEN')], 'MOSFET')
    ordner_titel(f'{E}/6_oszilloskop', 'OSZILLOSKOP')
    lernkarten(f'{E}/6_oszilloskop/1_grundlagen.txt',
               [thema(e, 'oszi') for e in array('oszi.cpp', 'GRUNDLAGEN')], 'GRUNDLAGEN')
    lernkarten(f'{E}/6_oszilloskop/2_messen.txt',
               [thema(e, 'oszi') for e in array('oszi.cpp', 'MESSEN')], 'BAUTEILE MESSEN')

    # Informatik
    I = '04_informatik'
    ordner_titel(I, 'INFORMATIK')
    for nr, (liste, titel, datei) in enumerate((
            ('ZAHLEN', 'ZAHLENSYSTEME', 'zahlensysteme'), ('REGISTER', 'REGISTER', 'register'),
            ('NETZWERK', 'NETZWERK-TOPOLOGIEN', 'netzwerke'), ('IPV4', 'IPV4-ADRESSEN', 'ipv4'),
            ('IPV6', 'IPV6-ADRESSEN', 'ipv6'), ('MAC', 'MAC-ADRESSEN', 'mac'),
            ('GRUNDLAGEN', 'GRUNDLAGEN', 'grundlagen')), 1):
        lernkarten(f'{I}/{nr}_{datei}.txt', [thema(e, 'informatik') for e in array('informatik.cpp', liste)], titel)

    # Python
    P = '05_python'
    ordner_titel(P, 'PYTHON')
    karteikarten(f'{P}/1_befehle.txt', array('python.cpp', 'BEFEHLE'), 'BEFEHLE', umkehrbar='nein', vorne_code='ja')
    def lk(e):
        titel, code, text, loesung = e
        return {'titel': titel, 'code': code, 'text': text, 'loesung': loesung}
    lernkarten(f'{P}/2_themen.txt', [lk(e) for e in array('python.cpp', 'THEMEN')], 'THEMEN')
    lernkarten(f'{P}/3_quiz.txt', [lk(e) for e in array('python.cpp', 'QUIZ')], 'QUIZ', suche='code')
    lernkarten(f'{P}/4_bibliotheken.txt', [thema(e, '-') for e in array('python.cpp', 'BIBLIOTHEKEN')], 'BIBLIOTHEKEN')

    # Bash
    B = '06_bash'
    ordner_titel(B, 'BASH')
    karteikarten(f'{B}/1_befehle.txt', array('bash.cpp', 'BEFEHLE'), 'BEFEHLE', umkehrbar='nein', vorne_code='ja')
    lernkarten(f'{B}/2_skripte.txt', [thema(e, '-') for e in array('bash.cpp', 'SKRIPTE')], 'SKRIPTE')
    lernkarten(f'{B}/3_quiz.txt', [thema(e, '-') for e in array('bash.cpp', 'QUIZ')], 'QUIZ', suche='code')

    # Mikrocontroller
    M = '07_mikrocontroller'
    ordner_titel(M, 'µCONTROLLER', 'MIKRO-\nCONTROLLER')
    for nr, (liste, titel, datei) in enumerate((
            ('GRUNDLAGEN', 'GRUNDLAGEN', 'grundlagen'), ('ARDUINO_KARTEN', 'ARDUINO', 'arduino'),
            ('ESP32_KARTEN', 'ESP32', 'esp32'), ('RASPI', 'RASPBERRY PI', 'raspberry_pi')), 1):
        lernkarten(f'{M}/{nr}_{datei}.txt', [thema(e, 'mikro') for e in array('mikrocontroller.cpp', liste)], titel)

    # Alle Bildnamen in den Dateien müssen es auch geben
    fehlt = set()
    for wurzel, _, dateien in os.walk(SD):
        for d in dateien:
            for m in re.finditer(r'^bild: (\S+)', open(os.path.join(wurzel, d), encoding='utf-8').read(), re.M):
                if m.group(1) not in namen:
                    fehlt.add(m.group(1))
    if fehlt:
        sys.exit(f'Bilder ohne Zeichenfunktion: {sorted(fehlt)}')

    summe = 0
    for pfad, n in geschrieben:
        print(f'{n:5d}  {pfad}')
        summe += n
    print(f'{summe:5d}  Karten insgesamt, {len(namen)} Bilder')


if __name__ == '__main__':
    main()
