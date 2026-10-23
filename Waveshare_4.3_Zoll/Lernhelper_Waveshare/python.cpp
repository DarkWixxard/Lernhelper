// ============================================================
// PYTHON
//
// Untermenü mit vier Bereichen:
//
//   +--------------------------------+
//   | <           PYTHON        [Q]  |
//   |   +------------------------+   |
//   |   |     BEFEHLE (162)      |   |
//   |   +------------------------+   |
//   |   |     THEMEN (68)        |   |
//   |   +------------------------+   |
//   |   |       QUIZ (44)        |   |
//   |   +------------------------+   |
//   |   |  BIBLIOTHEKEN (36)     |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// BEFEHLE:      Karteikarten, vorne der Befehl, hinten was er tut
// THEMEN:       Lernkarten mit Beispielcode und Erklärung
// QUIZ:         Was gibt das Programm aus? Antippen zeigt die Lösung.
// BIBLIOTHEKEN: häufig benutzte Module mit Beispiel
//
// Neue Befehle immer HINTEN anfügen: Gespeichert wird pro Karte
// nur ein Bit "gewusst", in der Reihenfolge der Liste.
//
// Programmcode steht in der Code-Schrift (lerncode), bei der
// alle Zeichen gleich breit sind. Eine Code-Zeile darf höchstens
// 32 Zeichen lang sein, sonst wird sie auf dem CYD umgebrochen.
// Alle Quiz-Ausgaben und alle Beispiele aus THEMEN und der
// Standardbibliothek wurden mit echtem Python geprüft.
//
// Die Lupe oben rechts öffnet eine Suchliste über alle vier Bereiche.
// ============================================================

#include <stdio.h>
#include "screens.h"


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------

static const Karte BEFEHLE[] =
{
    { "print(\"Hi\")",
      "gibt Text auf dem Bildschirm aus" },
    { "input(\"Name? \")",
      "liest eine Eingabe von der Tastatur (immer als Text)" },
    { "len(x)",
      "Länge: Anzahl der Zeichen oder Elemente" },
    { "type(x)",
      "verrät den Datentyp von x" },
    { "int(\"42\")",
      "wandelt in eine ganze Zahl um" },
    { "float(\"2.5\")",
      "wandelt in eine Kommazahl um" },
    { "str(42)",
      "wandelt in Text um" },
    { "bool(0)",
      "False: 0, \"\" und [] gelten als falsch" },
    { "round(3.67, 1)",
      "rundet auf 1 Nachkommastelle: 3.7" },
    { "abs(-5)",
      "Betrag: 5" },
    { "min(3, 1, 2)",
      "kleinster Wert: 1" },
    { "max([4, 9, 2])",
      "größter Wert: 9" },
    { "sum([1, 2, 3])",
      "Summe: 6" },
    { "sorted(liste)",
      "neue, sortierte Liste (die alte bleibt)" },
    { "reversed(liste)",
      "rückwärts durchgehen" },
    { "range(5)",
      "Zahlen 0, 1, 2, 3, 4" },
    { "enumerate(liste)",
      "Nummer und Element zugleich durchgehen" },
    { "zip(a, b)",
      "zwei Listen paarweise verbinden" },
    { "list(\"abc\")",
      "macht eine Liste: ['a', 'b', 'c']" },
    { "liste.append(x)",
      "x hinten anhängen" },
    { "liste.insert(0, x)",
      "x an Stelle 0 einfügen" },
    { "liste.remove(x)",
      "den ersten Wert x löschen" },
    { "liste.pop()",
      "letztes Element herausnehmen und zurückgeben" },
    { "liste.sort()",
      "die Liste selbst sortieren" },
    { "liste.index(x)",
      "an welcher Stelle steht x?" },
    { "liste.count(x)",
      "wie oft kommt x vor?" },
    { "del liste[0]",
      "Element an Stelle 0 löschen" },
    { "x in liste",
      "True, wenn x enthalten ist" },
    { "liste[-1]",
      "das letzte Element" },
    { "liste[1:3]",
      "Elemente 1 und 2 (Stelle 3 nicht mehr)" },
    { "s.upper()",
      "alles in GROSSBUCHSTABEN" },
    { "s.lower()",
      "alles in kleinbuchstaben" },
    { "s.strip()",
      "Leerzeichen am Anfang und Ende weg" },
    { "s.split(\",\")",
      "Text an jedem Komma zerteilen, ergibt eine Liste" },
    { "\",\".join(liste)",
      "Liste mit Kommas zu einem Text verbinden" },
    { "s.replace(\"a\", \"o\")",
      "jedes a durch o ersetzen" },
    { "s.startswith(\"Ha\")",
      "beginnt der Text mit \"Ha\"?" },
    { "s.find(\"x\")",
      "Stelle von x im Text, -1 wenn es fehlt" },
    { "s.isdigit()",
      "besteht der Text nur aus Ziffern?" },
    { "f\"{x}\"",
      "f-String: setzt den Wert von x in den Text ein" },
    { "f\"{x:.2f}\"",
      "Zahl mit 2 Nachkommastellen" },
    { "d[\"name\"]",
      "Wert zum Schlüssel \"name\" holen (Dictionary)" },
    { "d.get(\"name\", 0)",
      "Wert holen, wenn er fehlt: 0" },
    { "d.keys()",
      "alle Schlüssel des Dictionarys" },
    { "d.values()",
      "alle Werte des Dictionarys" },
    { "d.items()",
      "alle Paare aus Schlüssel und Wert" },
    { "menge.add(x)",
      "x zu einem Set hinzufügen" },
    { "if x > 0:",
      "der Block läuft nur, wenn die Bedingung wahr ist" },
    { "elif x == 0:",
      "sonst-wenn: die nächste Bedingung prüfen" },
    { "else:",
      "sonst: wenn keine Bedingung wahr war" },
    { "while x < 5:",
      "wiederholen, solange die Bedingung wahr ist" },
    { "for x in liste:",
      "jedes Element der Reihe nach durchgehen" },
    { "break",
      "Schleife sofort beenden" },
    { "continue",
      "direkt zum nächsten Durchlauf springen" },
    { "pass",
      "tut nichts, Platzhalter für einen leeren Block" },
    { "def f(x):",
      "eine eigene Funktion mit Parameter x bauen" },
    { "return x",
      "Wert zurückgeben und die Funktion beenden" },
    { "lambda x: x * 2",
      "kleine Funktion ohne Namen" },
    { "import math",
      "das Modul math laden" },
    { "from time import sleep",
      "nur sleep aus dem Modul time laden" },
    { "math.sqrt(9)",
      "Wurzel: 3.0" },
    { "math.pi",
      "Kreiszahl: 3.14159..." },
    { "random.randint(1, 6)",
      "Zufallszahl von 1 bis 6 (beide dabei)" },
    { "random.choice(liste)",
      "ein zufälliges Element" },
    { "time.sleep(1)",
      "1 Sekunde warten" },
    { "try: ... except:",
      "Fehler abfangen statt abstürzen" },
    { "raise ValueError(\"!\")",
      "selbst einen Fehler auslösen" },
    { "with open(\"a.txt\") as f:",
      "Datei öffnen, wird danach automatisch geschlossen" },
    { "f.read()",
      "die ganze Datei als Text lesen" },
    { "f.write(\"Hi\")",
      "Text in die Datei schreiben" },
    { "class Auto:",
      "eine eigene Klasse bauen (Bauplan für Objekte)" },
    { "self",
      "in einer Methode: das Objekt selbst" },
    { "def __init__(self):",
      "Konstruktor: läuft beim Erstellen eines Objekts" },
    { "None",
      "bedeutet \"kein Wert\"" },
    { "True / False",
      "die Wahrheitswerte wahr und falsch" },
    { "x == y",
      "ist x gleich y?" },
    { "x != y",
      "ist x ungleich y?" },
    { "a and b",
      "True, wenn beide wahr sind" },
    { "a or b",
      "True, wenn mindestens eins wahr ist" },
    { "not a",
      "kehrt um: aus True wird False" },
    { "x += 1",
      "x um 1 erhöhen (kurz für x = x + 1)" },
    { "a // b",
      "ganzzahlig teilen: 7 // 2 ist 3" },
    { "a % b",
      "Rest der Division: 7 % 2 ist 1" },
    { "a ** b",
      "a hoch b: 2 ** 3 ist 8" },
    { "# Kommentar",
      "wird von Python ignoriert, nur für Menschen" },
    { "global x",
      "in einer Funktion die äußere Variable x ändern" },
    { "isinstance(x, int)",
      "ist x eine ganze Zahl?" },
    { "Pin(2, Pin.OUT)",
      "MicroPython: Pin 2 als Ausgang" },
    { "led.value(1)",
      "MicroPython: Pin auf HIGH (an) setzen" },
    { "s.endswith(\".txt\")",
      "endet der Text mit \".txt\"?" },
    { "s.count(\"a\")",
      "wie oft kommt \"a\" im Text vor? \"Banane\".count(\"a\") ist 2" },
    { "s.title()",
      "jedes Wort groß: \"hallo welt\" wird \"Hallo Welt\"" },
    { "s.rstrip()",
      "Leerzeichen und \\n nur rechts entfernen" },
    { "s.zfill(3)",
      "vorne mit Nullen auffüllen: \"7\".zfill(3) ist \"007\"" },
    { "s.center(6, \"*\")",
      "mittig auffüllen: \"Hi\".center(6, \"*\") ist \"**Hi**\"" },
    { "s.splitlines()",
      "Text an den Zeilenumbrüchen zerteilen, ergibt eine Liste" },
    { "s.split()",
      "an allen Leerzeichen zerteilen: \"a b  c\" wird ['a', 'b', 'c']" },
    { "s[::-1]",
      "Text umdrehen: \"abc\" wird \"cba\"" },
    { "s[-3:]",
      "die letzten 3 Zeichen: \"Python\"[-3:] ist \"hon\"" },
    { "liste[:3]",
      "die ersten 3 Elemente" },
    { "liste[::2]",
      "jedes zweite Element: [1, 2, 3, 4, 5] gibt [1, 3, 5]" },
    { "liste.extend([4, 5])",
      "mehrere Elemente hinten anhängen" },
    { "liste.pop(0)",
      "erstes Element herausnehmen und zurückgeben" },
    { "liste.reverse()",
      "die Liste selbst umdrehen" },
    { "[0] * 5",
      "Liste mit 5 Nullen: [0, 0, 0, 0, 0]" },
    { "[x for x in l if x > 0]",
      "neue Liste nur mit den positiven Werten" },
    { "{x: x * x for x in range(3)}",
      "Dict Comprehension: {0: 0, 1: 1, 2: 4}" },
    { "del d[\"x\"]",
      "Schlüssel \"x\" mit seinem Wert löschen" },
    { "d.pop(\"x\")",
      "Wert zu \"x\" herausnehmen und zurückgeben" },
    { "d.update(d2)",
      "alle Paare aus d2 in d übernehmen" },
    { "\"x\" in d",
      "gibt es den Schlüssel \"x\" im Dictionary?" },
    { "dict(zip(a, b))",
      "aus zwei Listen ein Dictionary: Schlüssel aus a, Werte aus b" },
    { "set(liste)",
      "macht ein Set, doppelte Werte fallen weg: set([1, 1, 2]) ist {1, 2}" },
    { "menge.discard(x)",
      "x aus dem Set entfernen, kein Fehler, wenn x fehlt" },
    { "a | b  (Sets)",
      "Vereinigung: alle Werte aus a und b" },
    { "a & b  (Sets)",
      "Schnittmenge: nur Werte, die in beiden sind" },
    { "a - b  (Sets)",
      "Differenz: Werte aus a, die nicht in b sind" },
    { "enumerate(l, start=1)",
      "Nummer und Element, Zählung beginnt bei 1" },
    { "map(int, liste)",
      "wendet int auf jedes Element an: list(map(int, [\"1\", \"2\"])) ist [1, 2]" },
    { "filter(f, liste)",
      "behält nur die Elemente, bei denen f(x) True liefert" },
    { "sorted(l, key=len)",
      "nach Länge sortieren: [\"ccc\", \"a\", \"bb\"] wird ['a', 'bb', 'ccc']" },
    { "sorted(l, reverse=True)",
      "absteigend sortieren: [3, 1, 2] wird [3, 2, 1]" },
    { "max(d, key=d.get)",
      "der Schlüssel mit dem größten Wert" },
    { "any([False, True])",
      "True, wenn mindestens ein Element wahr ist" },
    { "all([True, False])",
      "True nur, wenn alle wahr sind, hier also False" },
    { "divmod(7, 2)",
      "Ergebnis und Rest zugleich: (3, 1)" },
    { "chr(65)",
      "Zeichen zum Code 65: \"A\"" },
    { "ord(\"A\")",
      "Code des Zeichens \"A\": 65" },
    { "hex(255)",
      "als Hexadezimalzahl: \"0xff\"" },
    { "bin(5)",
      "als Binärzahl: \"0b101\"" },
    { "int(\"101\", 2)",
      "Binärtext in Zahl umwandeln: 5" },
    { "int(\"ff\", 16)",
      "Hexadezimaltext in Zahl umwandeln: 255" },
    { "a < b < c",
      "Vergleichskette: True, wenn b zwischen a und c liegt" },
    { "x if a else y",
      "Kurz-if: x, wenn a wahr ist, sonst y" },
    { "a, *rest = [1, 2, 3]",
      "entpacken: a ist 1, rest ist [2, 3]" },
    { "print(\"a\", \"b\", sep=\"-\")",
      "gibt a-b aus (sep: was zwischen die Werte kommt)" },
    { "print(\"Hi\", end=\"\")",
      "keine neue Zeile nach der Ausgabe" },
    { "\"\\n\"",
      "Zeilenumbruch im Text (\"\\t\" ist ein Tabulator)" },
    { "f\"{x:>5}\"",
      "rechtsbündig auf 5 Zeichen: f\"{7:>5}\" ist \"    7\"" },
    { "f\"{x:^5}\"",
      "mittig auf 5 Zeichen auffüllen" },
    { "f\"{x:05}\"",
      "mit Nullen auf 5 Stellen: f\"{42:05}\" ist \"00042\"" },
    { "f\"{x:.0%}\"",
      "als Prozent: f\"{0.25:.0%}\" ist \"25%\"" },
    { "f\"{x=}\"",
      "zeigt Name und Wert, z. B. x=5 (gut zum Debuggen)" },
    { "open(\"a.txt\", \"w\")",
      "zum Schreiben öffnen, der alte Inhalt wird gelöscht" },
    { "open(\"a.txt\", \"a\")",
      "zum Anhängen öffnen, neuer Text kommt ans Ende" },
    { "f.readlines()",
      "alle Zeilen der Datei als Liste" },
    { "for zeile in f:",
      "die Datei Zeile für Zeile lesen" },
    { "open(n, encoding=\"utf-8\")",
      "Datei als UTF-8 öffnen, damit Umlaute stimmen" },
    { "except Exception as e:",
      "Fehler abfangen und in e merken, print(e) zeigt die Meldung" },
    { "finally:",
      "Block nach try, läuft immer, mit oder ohne Fehler" },
    { "assert x > 0",
      "Fehler (AssertionError), wenn die Bedingung falsch ist" },
    { "x is None",
      "ist x wirklich None? is prüft, ob es dasselbe Objekt ist" },
    { "yield x",
      "Generator: gibt x heraus und macht beim nächsten Mal dort weiter" },
    { "class Katze(Tier):",
      "Klasse Katze erbt alles von Tier" },
    { "super().__init__()",
      "den Konstruktor der Elternklasse aufrufen" },
    { "def __str__(self):",
      "legt fest, was print(objekt) anzeigt" },
    { "def f(*args):",
      "beliebig viele Werte, args ist ein Tupel" },
    { "def f(**kwargs):",
      "beliebig viele benannte Werte, kwargs ist ein Dictionary" },
    { "if __name__ == \"__main__\":",
      "läuft nur, wenn die Datei direkt gestartet wird, nicht beim import" },
    { "sys.exit()",
      "das Programm sofort beenden (vorher import sys)" },
    { "random.shuffle(l)",
      "mischt die Liste l" },
    { "input().split()",
      "mehrere Werte in einer Zeile eingeben, ergibt eine Liste" },
// INHALT-BEFEHLE-ENDE (neue Befehle direkt hier drüber anfügen)
};


static const Lernkarte THEMEN[] =
{
    {
        "Hallo Welt",
        "print(\"Hallo Welt!\")",
        "print() gibt Text auf dem Bildschirm aus. Text steht "
        "immer in Anführungszeichen. Python führt ein Programm "
        "Zeile für Zeile von oben nach unten aus.",
        nullptr
    },
    {
        "Kommentare",
        "# Das ist ein Kommentar\n"
        "print(\"Hi\")  # hier auch",
        "Alles hinter # ignoriert Python. Kommentare erklären den "
        "Code für Menschen, auch für dich selbst in ein paar "
        "Wochen.",
        nullptr
    },
    {
        "Variablen",
        "name = \"Ana\"\n"
        "alter = 16\n"
        "print(name, alter)",
        "Eine Variable ist ein Name für einen Wert. = speichert "
        "den Wert von rechts unter dem Namen links. Namen schreibt "
        "man klein und ohne Leerzeichen, z. B. mein_alter.",
        nullptr
    },
    {
        "Datentypen",
        "x = 5        # int\n"
        "y = 2.5      # float\n"
        "z = \"Hallo\"  # str\n"
        "ok = True    # bool\n"
        "print(type(y))",
        "int = ganze Zahl, float = Kommazahl (mit Punkt statt "
        "Komma!), str = Text, bool = True oder False. type() "
        "verrät den Typ.",
        nullptr
    },
    {
        "Rechnen",
        "print(7 + 2)   # 9\n"
        "print(7 / 2)   # 3.5\n"
        "print(7 // 2)  # 3\n"
        "print(7 % 2)   # 1\n"
        "print(2 ** 3)  # 8",
        "/ teilt immer mit Komma. // teilt ganzzahlig, % gibt den "
        "Rest. ** heißt hoch. Es gilt Punkt vor Strich, Klammern "
        "zuerst.",
        nullptr
    },
    {
        "Eingabe",
        "name = input(\"Name? \")\n"
        "zahl = int(input(\"Zahl? \"))\n"
        "print(\"Hallo\", name)",
        "input() liest Text von der Tastatur. Es liefert immer "
        "einen String, auch bei Zahlen. Zum Rechnen mit int() oder "
        "float() umwandeln.",
        nullptr
    },
    {
        "f-Strings",
        "name = \"Ana\"\n"
        "alter = 16\n"
        "print(f\"{name} ist {alter}\")\n"
        "pi = 3.14159\n"
        "print(f\"{pi:.2f}\")  # 3.14",
        "Mit f vor dem Text werden Werte in { } eingesetzt. :.2f "
        "rundet auf 2 Nachkommastellen.",
        nullptr
    },
    {
        "if und else",
        "alter = 15\n"
        "if alter >= 18:\n"
        "    print(\"Erwachsen\")\n"
        "else:\n"
        "    print(\"Jugendlich\")",
        "if prüft eine Bedingung. Der eingerückte Block läuft nur, "
        "wenn sie wahr ist, sonst der else-Block. Doppelpunkt und "
        "Einrückung (4 Leerzeichen) sind Pflicht!",
        nullptr
    },
    {
        "elif",
        "note = 2\n"
        "if note == 1:\n"
        "    print(\"sehr gut\")\n"
        "elif note == 2:\n"
        "    print(\"gut\")\n"
        "else:\n"
        "    print(\"weiter üben\")",
        "elif heißt \"sonst wenn\". Python prüft von oben nach unten "
        "und nimmt den ersten Treffer. Achtung: == vergleicht, = "
        "speichert.",
        nullptr
    },
    {
        "Vergleiche und Logik",
        "x = 7\n"
        "print(x > 5 and x < 10)  # True\n"
        "print(x < 5 or x == 7)   # True\n"
        "print(not x == 7)        # False",
        "Vergleiche: == != < > <= >=. Verknüpfen mit and (beide "
        "wahr), or (mindestens eins wahr) und not (umkehren).",
        nullptr
    },
    {
        "while-Schleife",
        "zahl = 1\n"
        "while zahl <= 3:\n"
        "    print(zahl)\n"
        "    zahl += 1",
        "while wiederholt den Block, solange die Bedingung wahr "
        "ist. Vergisst man zahl += 1, läuft die Schleife endlos.",
        nullptr
    },
    {
        "for-Schleife",
        "for i in range(3):\n"
        "    print(i)   # 0 1 2\n"
        "\n"
        "for c in \"Hey\":\n"
        "    print(c)   # H e y",
        "for geht der Reihe nach durch etwas durch: Zahlen, "
        "Buchstaben oder eine Liste. range(3) liefert 0, 1, 2, die "
        "3 selbst nicht!",
        nullptr
    },
    {
        "range()",
        "range(5)         # 0 bis 4\n"
        "range(2, 5)      # 2, 3, 4\n"
        "range(0, 10, 2)  # 0, 2, ..., 8\n"
        "range(5, 0, -1)  # 5, 4, ..., 1",
        "range(start, stop, schritt): start ist dabei, stop nie. "
        "Mit negativem Schritt zählt es rückwärts.",
        nullptr
    },
    {
        "break und continue",
        "for i in range(10):\n"
        "    if i == 3:\n"
        "        continue\n"
        "    if i == 6:\n"
        "        break\n"
        "    print(i)  # 0 1 2 4 5",
        "continue springt sofort zum nächsten Durchlauf. break "
        "beendet die ganze Schleife sofort.",
        nullptr
    },
    {
        "Listen",
        "obst = [\"Apfel\", \"Birne\"]\n"
        "obst.append(\"Kiwi\")\n"
        "print(obst[0])    # Apfel\n"
        "print(obst[-1])   # Kiwi\n"
        "print(len(obst))  # 3",
        "Eine Liste speichert mehrere Werte in [ ]. Gezählt wird "
        "ab 0, -1 ist das letzte Element. Listen kann man "
        "nachträglich ändern.",
        nullptr
    },
    {
        "Listen bearbeiten",
        "z = [3, 1, 2]\n"
        "z.sort()        # [1, 2, 3]\n"
        "z.remove(2)     # [1, 3]\n"
        "z.insert(0, 9)  # [9, 1, 3]\n"
        "x = z.pop()     # x ist 3\n"
        "print(3 in z)   # False",
        "sort sortiert, remove löscht einen Wert, insert fügt an "
        "einer Stelle ein, pop nimmt das letzte Element heraus. in "
        "prüft, ob etwas enthalten ist.",
        nullptr
    },
    {
        "Slicing",
        "s = \"Python\"\n"
        "print(s[0:2])   # Py\n"
        "print(s[2:])    # thon\n"
        "print(s[-3:])   # hon\n"
        "print(s[::-1])  # nohtyP",
        "[start:stop] schneidet ein Stück heraus, stop ist nicht "
        "dabei. Das geht bei Strings und Listen. [::-1] dreht "
        "alles um.",
        nullptr
    },
    {
        "Strings",
        "s = \"Hallo Welt\"\n"
        "print(s.upper())  # HALLO WELT\n"
        "print(s.split())\n"
        "# ['Hallo', 'Welt']\n"
        "print(s.replace(\"Welt\", \"Ana\"))",
        "Strings haben viele Methoden. Sie ändern den String "
        "nicht, sondern liefern einen neuen. Strings sind "
        "unveränderlich.",
        nullptr
    },
    {
        "Tupel",
        "punkt = (3, 4)\n"
        "x, y = punkt\n"
        "print(x)   # 3\n"
        "# punkt[0] = 5 -> Fehler!",
        "Ein Tupel ist wie eine Liste in ( ), aber nicht änderbar. "
        "Man kann es in mehrere Variablen auspacken.",
        nullptr
    },
    {
        "Dictionary",
        "alter = {\"Ana\": 16, \"Ben\": 17}\n"
        "print(alter[\"Ana\"])   # 16\n"
        "alter[\"Cem\"] = 15\n"
        "for name in alter:\n"
        "    print(name, alter[name])",
        "Ein Dictionary speichert Paare aus Schlüssel und Wert. "
        "Man sucht über den Schlüssel, nicht über eine Nummer. Wie "
        "ein Wörterbuch.",
        nullptr
    },
    {
        "Sets (Mengen)",
        "s = {1, 2, 2, 3}\n"
        "print(s)      # {1, 2, 3}\n"
        "s.add(4)\n"
        "a = {1, 2}\n"
        "b = {2, 3}\n"
        "print(a & b)  # {2}\n"
        "print(a | b)  # {1, 2, 3}",
        "Ein Set enthält jeden Wert nur einmal und hat keine feste "
        "Reihenfolge. & ist die Schnittmenge, | die Vereinigung.",
        nullptr
    },
    {
        "Funktionen",
        "def gruss(name):\n"
        "    print(\"Hallo\", name)\n"
        "\n"
        "gruss(\"Ana\")\n"
        "gruss(\"Ben\")",
        "def baut eine eigene Funktion. Code, den man oft braucht, "
        "schreibt man so nur einmal. name ist ein Parameter: Er "
        "bekommt beim Aufruf einen Wert.",
        nullptr
    },
    {
        "return",
        "def quadrat(x):\n"
        "    return x * x\n"
        "\n"
        "ergebnis = quadrat(4)\n"
        "print(ergebnis)   # 16",
        "return gibt einen Wert zurück und beendet die Funktion. "
        "Ohne return liefert eine Funktion None.",
        nullptr
    },
    {
        "Standardwerte",
        "def gruss(name=\"du\"):\n"
        "    print(\"Hallo\", name)\n"
        "\n"
        "gruss()        # Hallo du\n"
        "gruss(\"Ana\")   # Hallo Ana",
        "Ein Parameter kann einen Standardwert haben. Lässt man "
        "ihn beim Aufruf weg, wird dieser genommen.",
        nullptr
    },
    {
        "Lokale Variablen",
        "x = 10\n"
        "def f():\n"
        "    x = 5     # neues x\n"
        "    print(x)  # 5\n"
        "f()\n"
        "print(x)      # 10",
        "Variablen in einer Funktion sind lokal: Sie gelten nur "
        "dort. Das x außerhalb bleibt unverändert.",
        nullptr
    },
    {
        "Module",
        "import math\n"
        "print(math.sqrt(16))  # 4.0\n"
        "\n"
        "from random import randint\n"
        "print(randint(1, 6))",
        "import lädt fertigen Code. math rechnet, random würfelt, "
        "time wartet. Mit from ... import holt man einzelne Teile.",
        nullptr
    },
    {
        "Fehler abfangen",
        "try:\n"
        "    z = int(input(\"Zahl: \"))\n"
        "    print(10 / z)\n"
        "except ValueError:\n"
        "    print(\"Keine Zahl!\")\n"
        "except ZeroDivisionError:\n"
        "    print(\"Nicht durch 0!\")",
        "Tritt im try-Block ein Fehler auf, springt Python zum "
        "passenden except, statt abzustürzen.",
        nullptr
    },
    {
        "Dateien",
        "with open(\"a.txt\", \"w\") as f:\n"
        "    f.write(\"Hallo\\n\")\n"
        "\n"
        "with open(\"a.txt\") as f:\n"
        "    text = f.read()",
        "open öffnet eine Datei: \"w\" schreiben, \"a\" anhängen, \"r\" "
        "lesen (Standard). with schließt sie danach automatisch.",
        nullptr
    },
    {
        "List Comprehension",
        "q = [x * x for x in range(5)]\n"
        "# [0, 1, 4, 9, 16]\n"
        "gerade = [x for x in range(10)\n"
        "          if x % 2 == 0]",
        "Eine kurze Schreibweise, um mit einer Schleife eine Liste "
        "zu bauen. Mit if kann man dabei filtern.",
        nullptr
    },
    {
        "Klassen",
        "class Hund:\n"
        "    def __init__(self, name):\n"
        "        self.name = name\n"
        "    def bellen(self):\n"
        "        print(self.name, \"wuff\")\n"
        "\n"
        "h = Hund(\"Bello\")\n"
        "h.bellen()",
        "Eine Klasse ist ein Bauplan für Objekte. __init__ läuft "
        "beim Erstellen. self ist das Objekt selbst.",
        nullptr
    },
    {
        "Vererbung",
        "class Tier:\n"
        "    def laut(self):\n"
        "        print(\"...\")\n"
        "\n"
        "class Katze(Tier):\n"
        "    def laut(self):\n"
        "        print(\"Miau\")\n"
        "\n"
        "Katze().laut()  # Miau",
        "Katze erbt alles von Tier und kann Methoden "
        "überschreiben. So schreibt man gemeinsamen Code nur "
        "einmal.",
        nullptr
    },
    {
        "Fehlermeldungen lesen",
        "Traceback (most recent ...):\n"
        "  File \"main.py\", line 3\n"
        "    print(x)\n"
        "NameError: name 'x' is\n"
        "not defined",
        "Die letzte Zeile sagt, WAS falsch ist, die Zeilen davor, "
        "WO. Häufig: NameError (Name unbekannt), TypeError "
        "(falscher Typ), IndentationError (Einrückung).",
        nullptr
    },
    {
        "MicroPython: LED",
        "from machine import Pin\n"
        "import time\n"
        "led = Pin(2, Pin.OUT)\n"
        "while True:\n"
        "    led.value(not led.value())\n"
        "    time.sleep(0.5)",
        "MicroPython ist Python für Mikrocontroller wie den ESP32. "
        "Dieses Programm lässt eine LED an Pin 2 jede halbe "
        "Sekunde umschalten.",
        nullptr
    },
    {
        "MicroPython: Taster",
        "from machine import Pin\n"
        "t = Pin(0, Pin.IN, Pin.PULL_UP)\n"
        "if t.value() == 0:\n"
        "    print(\"gedrückt\")",
        "PULL_UP schaltet den eingebauten Pull-up-Widerstand ein. "
        "Gedrückt liest der Pin 0, also LOW. Der BOOT-Taster am "
        "ESP32 hängt an Pin 0.",
        nullptr
    },
    {
        "Datei zeilenweise",
        "with open(\"n.txt\", \"w\") as f:\n"
        "    f.write(\"Ana\\nBen\\n\")\n"
        "\n"
        "with open(\"n.txt\") as f:\n"
        "    for zeile in f:\n"
        "        print(zeile.strip())",
        "for zeile in f liest die Datei Zeile für Zeile. Jede Zeile "
        "endet mit einem Zeilenumbruch \\n, strip() entfernt ihn. "
        "So passt auch eine riesige Datei in den Speicher.",
        nullptr
    },
    {
        "try und finally",
        "try:\n"
        "    zahl = int(\"abc\")\n"
        "except ValueError:\n"
        "    print(\"Keine Zahl\")\n"
        "else:\n"
        "    print(\"Alles gut\")\n"
        "finally:\n"
        "    print(\"Fertig\")",
        "else läuft nur, wenn KEIN Fehler kam. finally läuft immer, "
        "mit oder ohne Fehler. Dort räumt man auf, z. B. eine "
        "Verbindung schließen.",
        nullptr
    },
    {
        "Eigene Fehler",
        "def wurzel(x):\n"
        "    if x < 0:\n"
        "        raise ValueError(\"x<0\")\n"
        "    return x ** 0.5\n"
        "\n"
        "try:\n"
        "    wurzel(-4)\n"
        "except ValueError as e:\n"
        "    print(\"Fehler:\", e)",
        "Mit raise löst du selbst einen Fehler aus, wenn ein Wert "
        "nicht passt. Wer die Funktion aufruft, kann ihn mit except "
        "abfangen. as e merkt sich den Fehler samt Meldung.",
        nullptr
    },
    {
        "Attribute",
        "class Konto:\n"
        "    def __init__(self, stand):\n"
        "        self.stand = stand\n"
        "    def einzahlen(self, b):\n"
        "        self.stand += b\n"
        "\n"
        "k = Konto(100)\n"
        "k.einzahlen(50)\n"
        "print(k.stand)   # 150",
        "Ein Attribut ist eine Variable, die zu einem Objekt gehört "
        "(self.stand). Methoden können sie ändern. Jedes Konto, das "
        "du aus der Klasse baust, hat seinen eigenen Stand.",
        nullptr
    },
    {
        "super()",
        "class Tier:\n"
        "    def __init__(self, name):\n"
        "        self.name = name\n"
        "\n"
        "class Hund(Tier):\n"
        "    def __init__(self, name):\n"
        "        super().__init__(name)\n"
        "        self.rasse = \"Mops\"\n"
        "\n"
        "h = Hund(\"Bello\")\n"
        "print(h.name, h.rasse)",
        "Hat die Kindklasse ein eigenes __init__, ruft "
        "super().__init__() den Konstruktor der Elternklasse auf. "
        "So wird name gesetzt, ohne den Code zu doppeln.",
        nullptr
    },
    {
        "__str__",
        "class Bruch:\n"
        "    def __init__(self, z, n):\n"
        "        self.z = z\n"
        "        self.n = n\n"
        "    def __str__(self):\n"
        "        z, n = self.z, self.n\n"
        "        return f\"{z}/{n}\"\n"
        "\n"
        "b = Bruch(3, 4)\n"
        "print(b)   # 3/4",
        "__str__ legt fest, was print(objekt) anzeigt. Es muss "
        "einen Text zurückgeben. Ohne __str__ erscheint nur etwas "
        "wie <__main__.Bruch object at 0x...>.",
        nullptr
    },
    {
        "Dict durchlaufen",
        "preis = {\"Brot\": 2.5,\n"
        "         \"Milch\": 1.2}\n"
        "for name, p in preis.items():\n"
        "    print(name, p)\n"
        "print(sum(preis.values()))",
        "items() liefert Schlüssel und Wert als Paar, das man "
        "gleich in zwei Variablen auspackt. keys() liefert nur die "
        "Schlüssel, values() nur die Werte.",
        nullptr
    },
    {
        "Dict Comprehension",
        "woerter = [\"Ei\", \"Hut\"]\n"
        "n = {w: len(w) for w in woerter}\n"
        "print(n)   # {'Ei': 2, 'Hut': 3}\n"
        "q = {x: x * x for x in range(4)}\n"
        "print(q)\n"
        "# {0: 0, 1: 1, 2: 4, 3: 9}",
        "Wie List Comprehension, nur mit { } und Schlüssel: Wert. "
        "So baust du mit einer Zeile ein ganzes Dictionary.",
        nullptr
    },
    {
        "enumerate und zip",
        "namen = [\"Ana\", \"Ben\"]\n"
        "noten = [1, 3]\n"
        "for i, n in enumerate(namen, 1):\n"
        "    print(i, n)\n"
        "for n, x in zip(namen, noten):\n"
        "    print(n, \"hat\", x)",
        "enumerate liefert die Nummer zum Element, hier ab 1 "
        "gezählt. zip geht zwei Listen gleichzeitig durch. Ist eine "
        "Liste kürzer, endet zip dort.",
        nullptr
    },
    {
        "Rekursion",
        "def fak(n):\n"
        "    if n <= 1:\n"
        "        return 1\n"
        "    return n * fak(n - 1)\n"
        "\n"
        "print(fak(5))   # 120",
        "Eine rekursive Funktion ruft sich selbst auf. fak(5) "
        "rechnet 5 * fak(4) usw. bis fak(1). Wichtig ist die "
        "Abbruchbedingung (n <= 1), sonst läuft es ewig und es "
        "kommt ein RecursionError.",
        nullptr
    },
    {
        "Generatoren",
        "def countdown(n):\n"
        "    while n > 0:\n"
        "        yield n\n"
        "        n -= 1\n"
        "\n"
        "for x in countdown(3):\n"
        "    print(x)   # 3 2 1",
        "yield gibt einen Wert heraus und pausiert die Funktion. "
        "Beim nächsten Durchlauf geht es genau dort weiter. Werte "
        "entstehen erst, wenn man sie braucht, das spart Speicher.",
        nullptr
    },
    {
        "sorted mit key",
        "w = [\"Kiwi\", \"Ei\", \"Banane\"]\n"
        "print(sorted(w, key=len))\n"
        "# ['Ei', 'Kiwi', 'Banane']\n"
        "p = [(\"Ana\", 17), (\"Ben\", 15)]\n"
        "p.sort(key=lambda t: t[1])\n"
        "print(p[0])   # ('Ben', 15)",
        "key bestimmt, WONACH sortiert wird: Für jedes Element wird "
        "key aufgerufen und nach dem Ergebnis sortiert. Mit lambda "
        "t: t[1] nach dem zweiten Wert, hier dem Alter.",
        nullptr
    },
    {
        "*args und **kwargs",
        "def summe(*zahlen):\n"
        "    return sum(zahlen)\n"
        "\n"
        "def info(**daten):\n"
        "    for k, v in daten.items():\n"
        "        print(k, \"=\", v)\n"
        "\n"
        "print(summe(1, 2, 3))   # 6\n"
        "info(name=\"Ana\", alter=16)",
        "*zahlen sammelt beliebig viele Werte in einem Tupel. "
        "**daten sammelt benannte Werte in einem Dictionary. Die "
        "Namen args und kwargs sind nur üblich, nicht Pflicht.",
        nullptr
    },
    {
        "Benannte Argumente",
        "def box(breite, hoehe=1):\n"
        "    return breite * hoehe\n"
        "\n"
        "print(box(3))       # 3\n"
        "print(box(3, 2))    # 6\n"
        "print(box(hoehe=4, breite=2))",
        "Beim Aufruf kannst du Parameter mit Namen angeben. Dann "
        "ist die Reihenfolge egal und der Code ist besser lesbar. "
        "Die letzte Zeile gibt 8 aus.",
        nullptr
    },
    {
        "Entpacken",
        "a, b, c = [1, 2, 3]\n"
        "erster, *rest = [5, 6, 7]\n"
        "print(erster, rest)  # 5 [6, 7]\n"
        "for n, a in [(\"Ana\", 16)]:\n"
        "    print(n, a)      # Ana 16",
        "Links stehen so viele Namen, wie Werte kommen. Ein * "
        "sammelt den Rest in einer Liste. Passt die Anzahl nicht, "
        "gibt es einen ValueError.",
        nullptr
    },
    {
        "Doppelte entfernen",
        "l = [3, 1, 3, 2, 1]\n"
        "print(set(l))      # {1, 2, 3}\n"
        "ohne = list(dict.fromkeys(l))\n"
        "print(ohne)        # [3, 1, 2]",
        "set() entfernt doppelte Werte, aber die Reihenfolge geht "
        "verloren. dict.fromkeys() behält die Reihenfolge, weil ein "
        "Dictionary sich die Einfüge-Reihenfolge merkt.",
        nullptr
    },
    {
        "Text ausrichten",
        "for n, p in [(\"Brot\", 2.5),\n"
        "             (\"Käse\", 12)]:\n"
        "    print(f\"{n:<6}{p:>7.2f}\")\n"
        "# Brot     2.50\n"
        "# Käse    12.00",
        "Im f-String bedeutet < linksbündig, > rechtsbündig und ^ "
        "mittig. Die Zahl dahinter ist die Breite. :>7.2f heißt: 7 "
        "Zeichen breit, rechtsbündig, 2 Nachkommastellen. So "
        "entstehen saubere Tabellen.",
        nullptr
    },
    {
        "Menü mit while",
        "while True:\n"
        "    print(\"1 = Hallo, 0 = Ende\")\n"
        "    w = input(\"Wahl: \")\n"
        "    if w == \"1\":\n"
        "        print(\"Hallo!\")\n"
        "    elif w == \"0\":\n"
        "        break\n"
        "    else:\n"
        "        print(\"Gibt es nicht\")\n"
        "print(\"Tschüss\")",
        "while True wiederholt das Menü, bis der Benutzer 0 wählt. "
        "Dann beendet break die Schleife. input() liefert Text, "
        "darum wird mit \"1\" verglichen, nicht mit 1.",
        nullptr
    },
    {
        "Zahlenraten",
        "import random\n"
        "ziel = random.randint(1, 100)\n"
        "tipp = 0\n"
        "while tipp != ziel:\n"
        "    tipp = int(input(\"Tipp: \"))\n"
        "    if tipp < ziel:\n"
        "        print(\"Zu klein\")\n"
        "    elif tipp > ziel:\n"
        "        print(\"Zu groß\")\n"
        "print(\"Richtig!\")",
        "Der Computer denkt sich eine Zahl von 1 bis 100. Die "
        "Schleife läuft, bis der Tipp stimmt. Idee zum Erweitern: "
        "Versuche zählen. Tipp: Mit Halbieren schaffst du es in "
        "höchstens 7 Versuchen.",
        nullptr
    },
    {
        "Taschenrechner",
        "a = float(input(\"Zahl 1: \"))\n"
        "op = input(\"Rechenart: \")\n"
        "b = float(input(\"Zahl 2: \"))\n"
        "if op == \"+\":\n"
        "    print(a + b)\n"
        "elif op == \"*\":\n"
        "    print(a * b)\n"
        "elif op == \"/\" and b != 0:\n"
        "    print(a / b)\n"
        "else:\n"
        "    print(\"Geht nicht\")",
        "Zwei Zahlen und eine Rechenart einlesen, dann mit if/elif "
        "die passende Rechnung wählen. Durch 0 teilen wird "
        "abgefangen. Übung: Ergänze - und ** selbst.",
        nullptr
    },
    {
        "Primzahlen",
        "def ist_prim(n):\n"
        "    if n < 2:\n"
        "        return False\n"
        "    for t in range(2, n):\n"
        "        if n % t == 0:\n"
        "            return False\n"
        "    return True\n"
        "\n"
        "print([n for n in range(20)\n"
        "       if ist_prim(n)])",
        "Eine Primzahl ist nur durch 1 und sich selbst teilbar. Die "
        "Funktion probiert alle Teiler. Findet sie einen, ist n "
        "keine Primzahl. Schneller: nur Teiler bis zur Wurzel von n "
        "testen.",
        nullptr
    },
    {
        "FizzBuzz",
        "for i in range(1, 16):\n"
        "    if i % 15 == 0:\n"
        "        print(\"FizzBuzz\")\n"
        "    elif i % 3 == 0:\n"
        "        print(\"Fizz\")\n"
        "    elif i % 5 == 0:\n"
        "        print(\"Buzz\")\n"
        "    else:\n"
        "        print(i)",
        "Ein Klassiker: Durch 3 teilbar gibt Fizz, durch 5 Buzz, "
        "durch beide FizzBuzz. Die Reihenfolge der Bedingungen ist "
        "wichtig: 15 muss zuerst geprüft werden.",
        nullptr
    },
    {
        "Liste filtern",
        "noten = [1, 4, 2, 6, 3, 5]\n"
        "gut = []\n"
        "for n in noten:\n"
        "    if n <= 2:\n"
        "        gut.append(n)\n"
        "print(gut)   # [1, 2]\n"
        "k = [n for n in noten if n <= 2]\n"
        "print(k)     # [1, 2]",
        "Eine leere Liste anlegen und in der Schleife nur passende "
        "Werte anhängen. Die List Comprehension in der vorletzten "
        "Zeile macht dasselbe in einer Zeile.",
        nullptr
    },
    {
        "Wörter zählen",
        "text = \"der Hund und der Ball\"\n"
        "z = {}\n"
        "for w in text.split():\n"
        "    z[w] = z.get(w, 0) + 1\n"
        "print(z[\"der\"])   # 2\n"
        "\n"
        "from collections import Counter\n"
        "c = Counter(text.split())\n"
        "print(c.most_common(1))",
        "get(w, 0) liefert 0, wenn das Wort noch fehlt. So zählt "
        "man ohne Fehler hoch. Counter aus collections macht das "
        "Gleiche fertig: most_common(1) gibt [('der', 2)].",
        nullptr
    },
    {
        "Eigenes Modul",
        "# Datei rechnen.py:\n"
        "def doppelt(x):\n"
        "    return 2 * x\n"
        "\n"
        "# Datei main.py:\n"
        "import rechnen\n"
        "print(rechnen.doppelt(4))  # 8",
        "Jede .py-Datei ist ein Modul. Liegt sie im selben Ordner, "
        "holst du ihre Funktionen mit import Dateiname (ohne .py). "
        "So teilst du große Programme in übersichtliche Teile.",
        nullptr
    },
    {
        "__name__ und main",
        "def test():\n"
        "    print(\"Test läuft\")\n"
        "\n"
        "if __name__ == \"__main__\":\n"
        "    test()",
        "Startest du die Datei direkt, ist __name__ gleich "
        "\"__main__\" und test() läuft. Wird sie mit import "
        "geladen, heißt __name__ wie das Modul und test() läuft "
        "nicht.",
        nullptr
    },
    {
        "Typ-Hinweise",
        "def flaeche(b: float,\n"
        "            h: float) -> float:\n"
        "    return b * h\n"
        "\n"
        "name: str = \"Ana\"\n"
        "print(flaeche(2, 3.5))   # 7.0",
        "Typ-Hinweise zeigen, welcher Typ erwartet wird und was "
        "herauskommt (-> float). Python selbst prüft sie beim "
        "Ausführen nicht! Editor und Tools wie mypy finden damit "
        "aber Fehler.",
        nullptr
    },
    {
        "Zeit messen",
        "import time\n"
        "start = time.perf_counter()\n"
        "s = sum(range(1_000_000))\n"
        "d = time.perf_counter() - start\n"
        "print(f\"{d:.3f} s\")",
        "perf_counter() ist eine sehr genaue Uhr. Die Differenz von "
        "Ende und Start ist die Laufzeit in Sekunden. 1_000_000 ist "
        "eine Million, der _ dient nur der Lesbarkeit.",
        nullptr
    },
    {
        "Namensregeln (PEP 8)",
        "MAX_PUNKTE = 100     # Konstante\n"
        "spieler = \"Ana\"      # Variable\n"
        "def punkte_geben():  # Funktion\n"
        "    pass\n"
        "class SpielFeld:     # Klasse\n"
        "    pass",
        "PEP 8 ist der Stil-Leitfaden für Python. Variablen und "
        "Funktionen klein_mit_unterstrich, Klassen mit großen "
        "Anfängen, Konstanten ganz GROSS. 4 Leerzeichen einrücken. "
        "Namen dürfen nicht mit einer Ziffer beginnen.",
        nullptr
    },
    {
        "Debuggen mit print",
        "def mittel(l):\n"
        "    s = sum(l)\n"
        "    print(\"DEBUG s =\", s)\n"
        "    print(f\"DEBUG {len(l)=}\")\n"
        "    return s / len(l)\n"
        "\n"
        "print(mittel([2, 4, 9]))",
        "Läuft etwas falsch, gib Zwischenwerte aus. f\"{x=}\" zeigt "
        "Name und Wert zugleich. Die DEBUG-Zeilen löschst du, wenn "
        "der Fehler gefunden ist.",
        nullptr
    },
    {
        "lambda und map",
        "doppelt = lambda x: x * 2\n"
        "print(doppelt(5))   # 10\n"
        "z = [\"1\", \"2\", \"3\"]\n"
        "zahlen = list(map(int, z))\n"
        "print(sum(zahlen))  # 6",
        "lambda baut eine kleine Funktion in einer Zeile. map "
        "wendet eine Funktion auf jedes Element an. Hier macht int "
        "aus jedem Text eine Zahl.",
        nullptr
    },
    {
        "Listen in Listen",
        "feld = [[1, 2, 3],\n"
        "        [4, 5, 6]]\n"
        "print(feld[1][0])   # 4\n"
        "for zeile in feld:\n"
        "    for x in zeile:\n"
        "        print(x, end=\" \")\n"
        "    print()",
        "Eine Liste kann Listen enthalten, z. B. für ein Spielfeld. "
        "feld[1][0] heißt: Zeile 1, Spalte 0. Mit zwei "
        "verschachtelten Schleifen gehst du alle Felder durch.",
        nullptr
    },
    {
        "global",
        "punkte = 0\n"
        "\n"
        "def treffer():\n"
        "    global punkte\n"
        "    punkte += 10\n"
        "\n"
        "treffer()\n"
        "treffer()\n"
        "print(punkte)   # 20",
        "Ohne global würde punkte += 10 einen Fehler geben, weil "
        "punkte in der Funktion lokal wäre. Besser ist meist: den "
        "Wert als Parameter übergeben und mit return zurückgeben.",
        nullptr
    },
    {
        "Eingabe prüfen",
        "while True:\n"
        "    s = input(\"Alter: \")\n"
        "    if s.isdigit():\n"
        "        alter = int(s)\n"
        "        break\n"
        "    print(\"Bitte nur Ziffern!\")\n"
        "print(\"Du bist\", alter)",
        "isdigit() prüft, ob nur Ziffern eingegeben wurden. Erst "
        "dann wird umgewandelt. So stürzt int() nie ab. Die "
        "Schleife fragt so lange, bis die Eingabe passt.",
        nullptr
    },
// INHALT-THEMEN-ENDE (neue Themen direkt hier drüber anfügen)
};


static const Lernkarte QUIZ[] =
{
    {
        "Was gibt das aus?",
        "print(3 + 4 * 2)",
        nullptr,
        "Ausgabe:\n"
        "11\n"
        "\n"
        "Punkt vor Strich: erst 4 * 2 = 8, dann 3 + 8."
    },
    {
        "Was gibt das aus?",
        "print(10 / 4)",
        nullptr,
        "Ausgabe:\n"
        "2.5\n"
        "\n"
        "/ teilt immer mit Kommastellen, das Ergebnis ist ein "
        "float."
    },
    {
        "Was gibt das aus?",
        "print(10 // 4, 10 % 4)",
        nullptr,
        "Ausgabe:\n"
        "2 2\n"
        "\n"
        "10 // 4 ist 2 (ganzzahlig), der Rest 10 % 4 ist 2."
    },
    {
        "Was gibt das aus?",
        "print(\"3\" + \"4\")",
        nullptr,
        "Ausgabe:\n"
        "34\n"
        "\n"
        "Das sind Texte, keine Zahlen. + hängt Texte aneinander."
    },
    {
        "Was gibt das aus?",
        "print(\"ab\" * 3)",
        nullptr,
        "Ausgabe:\n"
        "ababab\n"
        "\n"
        "Ein Text mal eine Zahl wiederholt den Text."
    },
    {
        "Was gibt das aus?",
        "print(2 ** 10)",
        nullptr,
        "Ausgabe:\n"
        "1024\n"
        "\n"
        "** heißt hoch: 2 hoch 10."
    },
    {
        "Was gibt das aus?",
        "x = 5\n"
        "x += 2\n"
        "x *= 3\n"
        "print(x)",
        nullptr,
        "Ausgabe:\n"
        "21\n"
        "\n"
        "x wird 5 + 2 = 7, dann 7 * 3 = 21."
    },
    {
        "Was gibt das aus?",
        "s = \"Python\"\n"
        "print(s[1], s[-1])",
        nullptr,
        "Ausgabe:\n"
        "y n\n"
        "\n"
        "Gezählt wird ab 0, also ist s[1] das y. s[-1] ist das "
        "letzte Zeichen."
    },
    {
        "Was gibt das aus?",
        "s = \"Python\"\n"
        "print(s[1:4])",
        nullptr,
        "Ausgabe:\n"
        "yth\n"
        "\n"
        "Stelle 1 bis 3, die 4 ist nicht mehr dabei."
    },
    {
        "Was gibt das aus?",
        "print(len(\"Hallo Welt\"))",
        nullptr,
        "Ausgabe:\n"
        "10\n"
        "\n"
        "Das Leerzeichen zählt mit."
    },
    {
        "Was gibt das aus?",
        "l = [1, 2, 3]\n"
        "l.append(4)\n"
        "print(l[-2])",
        nullptr,
        "Ausgabe:\n"
        "3\n"
        "\n"
        "Die Liste ist [1, 2, 3, 4], l[-2] ist das vorletzte "
        "Element."
    },
    {
        "Was gibt das aus?",
        "for i in range(3):\n"
        "    print(i, end=\" \")",
        nullptr,
        "Ausgabe:\n"
        "0 1 2\n"
        "\n"
        "range(3) zählt 0, 1, 2. end=\" \" schreibt ein Leerzeichen "
        "statt einer neuen Zeile."
    },
    {
        "Was gibt das aus?",
        "for i in range(1, 10, 3):\n"
        "    print(i)",
        nullptr,
        "Ausgabe:\n"
        "1\n"
        "4\n"
        "7\n"
        "\n"
        "Start 1, Schritt 3. Die 10 wäre die nächste, ist aber "
        "nicht mehr dabei."
    },
    {
        "Was gibt das aus?",
        "summe = 0\n"
        "for i in range(5):\n"
        "    summe += i\n"
        "print(summe)",
        nullptr,
        "Ausgabe:\n"
        "10\n"
        "\n"
        "0 + 1 + 2 + 3 + 4 = 10"
    },
    {
        "Was gibt das aus?",
        "x = 0\n"
        "while x < 10:\n"
        "    x += 3\n"
        "print(x)",
        nullptr,
        "Ausgabe:\n"
        "12\n"
        "\n"
        "x wird 3, 6, 9, 12. Bei 12 ist x < 10 falsch, die "
        "Schleife endet."
    },
    {
        "Was gibt das aus?",
        "print(bool(\"\"), bool(\"0\"))",
        nullptr,
        "Ausgabe:\n"
        "False True\n"
        "\n"
        "Ein leerer Text ist falsch. \"0\" ist ein Text mit einem "
        "Zeichen, also wahr."
    },
    {
        "Was gibt das aus?",
        "print(7 > 3 and 2 > 5)",
        nullptr,
        "Ausgabe:\n"
        "False\n"
        "\n"
        "and braucht beide Seiten wahr. 2 > 5 ist falsch."
    },
    {
        "Was gibt das aus?",
        "print(not 3 == 3 or 1 < 2)",
        nullptr,
        "Ausgabe:\n"
        "True\n"
        "\n"
        "not 3 == 3 ist False, aber 1 < 2 ist True. or reicht eine "
        "wahre Seite."
    },
    {
        "Was gibt das aus?",
        "a = [1, 2]\n"
        "b = a\n"
        "b.append(3)\n"
        "print(a)",
        nullptr,
        "Ausgabe:\n"
        "[1, 2, 3]\n"
        "\n"
        "b = a kopiert nicht! a und b sind dieselbe Liste."
    },
    {
        "Was gibt das aus?",
        "a = [1, 2]\n"
        "b = a.copy()\n"
        "b.append(3)\n"
        "print(a)",
        nullptr,
        "Ausgabe:\n"
        "[1, 2]\n"
        "\n"
        "copy() macht eine echte Kopie. a bleibt unverändert."
    },
    {
        "Was gibt das aus?",
        "def f(x):\n"
        "    return x * 2\n"
        "\n"
        "print(f(f(3)))",
        nullptr,
        "Ausgabe:\n"
        "12\n"
        "\n"
        "Von innen nach außen: f(3) = 6, dann f(6) = 12."
    },
    {
        "Was gibt das aus?",
        "def f(x):\n"
        "    x = x + 1\n"
        "\n"
        "print(f(1))",
        nullptr,
        "Ausgabe:\n"
        "None\n"
        "\n"
        "Die Funktion hat kein return, also liefert sie None."
    },
    {
        "Was gibt das aus?",
        "d = {\"a\": 1, \"b\": 2}\n"
        "d[\"a\"] = 5\n"
        "print(d[\"a\"] + d[\"b\"])",
        nullptr,
        "Ausgabe:\n"
        "7\n"
        "\n"
        "Der Wert von \"a\" wird mit 5 überschrieben: 5 + 2 = 7."
    },
    {
        "Was gibt das aus?",
        "print(len({1, 1, 2, 3, 3}))",
        nullptr,
        "Ausgabe:\n"
        "3\n"
        "\n"
        "Ein Set enthält jeden Wert nur einmal: {1, 2, 3}."
    },
    {
        "Was gibt das aus?",
        "l = [3, 1, 2]\n"
        "print(sorted(l, reverse=True))",
        nullptr,
        "Ausgabe:\n"
        "[3, 2, 1]\n"
        "\n"
        "reverse=True sortiert absteigend."
    },
    {
        "Was gibt das aus?",
        "print(\"-\".join([\"a\", \"b\", \"c\"]))",
        nullptr,
        "Ausgabe:\n"
        "a-b-c\n"
        "\n"
        "join verbindet die Elemente, dazwischen kommt der Text "
        "davor."
    },
    {
        "Was gibt das aus?",
        "print(\"Hallo\".upper()[::-1])",
        nullptr,
        "Ausgabe:\n"
        "OLLAH\n"
        "\n"
        "Erst groß machen, dann mit [::-1] umdrehen."
    },
    {
        "Was gibt das aus?",
        "print(int(\"7\") + int(2.9))",
        nullptr,
        "Ausgabe:\n"
        "9\n"
        "\n"
        "int(2.9) rundet nicht, sondern schneidet ab: 2. Also 7 + "
        "2."
    },
    {
        "Was gibt das aus?",
        "print(round(2.5), round(3.5))",
        nullptr,
        "Ausgabe:\n"
        "2 4\n"
        "\n"
        "Python rundet bei .5 zur geraden Zahl. Das nennt man "
        "Bankrunden."
    },
    {
        "Was gibt das aus?",
        "print(0.1 + 0.2 == 0.3)",
        nullptr,
        "Ausgabe:\n"
        "False\n"
        "\n"
        "Kommazahlen sind im Computer nicht ganz genau. 0.1 + 0.2 "
        "ergibt 0.30000000000000004."
    },
    {
        "Was gibt das aus?",
        "print([x * 2 for x in range(4)])",
        nullptr,
        "Ausgabe:\n"
        "[0, 2, 4, 6]\n"
        "\n"
        "Jede Zahl von 0 bis 3 wird verdoppelt."
    },
    {
        "Was gibt das aus?",
        "v = \"aeiou\"\n"
        "print([c for c in \"Hallo\"\n"
        "       if c in v])",
        nullptr,
        "Ausgabe:\n"
        "['a', 'o']\n"
        "\n"
        "Es bleiben nur die Buchstaben, die Vokale sind."
    },
    {
        "Was gibt das aus?",
        "x = 10\n"
        "if x > 5:\n"
        "    x = x - 5\n"
        "if x > 3:\n"
        "    x = 0\n"
        "print(x)",
        nullptr,
        "Ausgabe:\n"
        "0\n"
        "\n"
        "Zwei getrennte ifs: x wird erst 5. Danach ist 5 > 3 wahr, "
        "also wird x 0."
    },
    {
        "Was gibt das aus?",
        "n = 7\n"
        "if n % 2 == 0:\n"
        "    print(\"gerade\")\n"
        "else:\n"
        "    print(\"ungerade\")",
        nullptr,
        "Ausgabe:\n"
        "ungerade\n"
        "\n"
        "7 % 2 ist 1, nicht 0. Also kommt der else-Teil."
    },
    {
        "Was gibt das aus?",
        "try:\n"
        "    print(1 / 0)\n"
        "except ZeroDivisionError:\n"
        "    print(\"Fehler\")\n"
        "print(\"Ende\")",
        nullptr,
        "Ausgabe:\n"
        "Fehler\n"
        "Ende\n"
        "\n"
        "Durch 0 teilen löst einen Fehler aus. except fängt ihn "
        "ab, danach läuft das Programm weiter."
    },
    {
        "Was gibt das aus?",
        "a, b = 1, 2\n"
        "a, b = b, a\n"
        "print(a, b)",
        nullptr,
        "Ausgabe:\n"
        "2 1\n"
        "\n"
        "So tauscht man in Python zwei Werte ohne Hilfsvariable."
    },
    {
        "Was gibt das aus?",
        "t = (1, 2, 3)\n"
        "print(t[1] + len(t))",
        nullptr,
        "Ausgabe:\n"
        "5\n"
        "\n"
        "t[1] ist 2, das Tupel hat 3 Elemente: 2 + 3."
    },
    {
        "Was gibt das aus?",
        "for i, c in enumerate(\"ab\"):\n"
        "    print(i, c)",
        nullptr,
        "Ausgabe:\n"
        "0 a\n"
        "1 b\n"
        "\n"
        "enumerate liefert die Nummer und das Element."
    },
    {
        "Was gibt das aus?",
        "print(type(3 / 1))",
        nullptr,
        "Ausgabe:\n"
        "<class 'float'>\n"
        "\n"
        "Auch wenn es aufgeht: / ergibt immer einen float (3.0)."
    },
    {
        "Was gibt das aus?",
        "l = [5, 3, 8]\n"
        "print(max(l) - min(l))",
        nullptr,
        "Ausgabe:\n"
        "5\n"
        "\n"
        "Größter Wert 8 minus kleinster Wert 3."
    },
    {
        "Was gibt das aus?",
        "print(\"a\" < \"b\", \"B\" < \"a\")",
        nullptr,
        "Ausgabe:\n"
        "True True\n"
        "\n"
        "Texte werden nach dem Zeichencode verglichen. "
        "Großbuchstaben kommen vor den kleinen."
    },
    {
        "Was gibt das aus?",
        "i = 0\n"
        "while True:\n"
        "    i += 1\n"
        "    if i == 4:\n"
        "        break\n"
        "print(i)",
        nullptr,
        "Ausgabe:\n"
        "4\n"
        "\n"
        "while True läuft endlos, bis break die Schleife bei i == "
        "4 beendet."
    },
    {
        "Was gibt das aus?",
        "x = [1, 2, 3]\n"
        "for n in x:\n"
        "    n = n * 10\n"
        "print(x)",
        nullptr,
        "Ausgabe:\n"
        "[1, 2, 3]\n"
        "\n"
        "n ist nur eine Kopie des Werts. Die Liste selbst ändert "
        "sich nicht."
    },
    {
        "Was gibt das aus?",
        "def f(a, b=2):\n"
        "    return a * b\n"
        "\n"
        "print(f(3), f(3, 3))",
        nullptr,
        "Ausgabe:\n"
        "6 9\n"
        "\n"
        "Beim ersten Aufruf gilt der Standardwert b = 2."
    },
};

// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

static uint16_t befehle_reihenfolge[ANZAHL_VON(BEFEHLE)];
static uint8_t  befehle_gewusst[(ANZAHL_VON(BEFEHLE) + 7) / 8];

// Titel, Karten, Anzahl, Reihenfolge, Gewusst, Name im Flash,
// umkehrbar, Vorderseite als Code, dann Startwerte
static Stapel befehle_stapel = { "BEFEHLE", BEFEHLE, ANZAHL_VON(BEFEHLE),
                                 befehle_reihenfolge, befehle_gewusst, "g_befehle",
                                 false, true, 0, false, false, false };

// Häufig verwendete Bibliotheken: Titel, Bild (keins), Code, Text, Lösung
static const Thema BIBLIOTHEKEN[] =
{
// INHALT-BIBLIOTHEKEN-ANFANG
    {
        "math", nullptr,
        "import math\n"
        "print(math.sqrt(16))\n"
        "print(math.pi)\n"
        "print(math.floor(2.7))\n"
        "print(math.sin(math.pi / 2))",
        "Mathe-Funktionen, schon eingebaut.\n"
        "Wichtig: sqrt (Wurzel), sin, cos, tan (Winkel im Bogenmaß, "
        "math.radians(90) rechnet um), floor und ceil (ab- und "
        "aufrunden), log, pi und e.",
        "Ausgabe:\n"
        "4.0\n"
        "3.141592653589793\n"
        "2\n"
        "1.0"
    },
    {
        "random", nullptr,
        "import random\n"
        "print(random.randint(1, 6))\n"
        "print(random.random())\n"
        "l = [1, 2, 3, 4]\n"
        "random.shuffle(l)\n"
        "print(random.choice(l))\n"
        "print(random.sample(l, 2))",
        "Zufallszahlen für Spiele und Tests.\n"
        "Wichtig: randint(a, b) ganze Zahl (a und b dabei), "
        "random() von 0 bis unter 1, choice (ein Element), shuffle "
        "(mischen), sample (mehrere ohne Wiederholung). "
        "random.seed(1) macht den Zufall wiederholbar.",
        nullptr
    },
    {
        "time", nullptr,
        "import time\n"
        "print(\"Start\")\n"
        "time.sleep(1.5)\n"
        "t = time.time()\n"
        "print(t)\n"
        "print(time.strftime(\"%H:%M:%S\"))",
        "Warten und Zeit messen.\n"
        "Wichtig: sleep(s) wartet s Sekunden, time() Sekunden seit "
        "1970, perf_counter() genaue Uhr zum Messen, strftime() "
        "Uhrzeit als Text.",
        nullptr
    },
    {
        "datetime", nullptr,
        "from datetime import date\n"
        "d = date(2025, 12, 24)\n"
        "print(d.strftime(\"%d.%m.%Y\"))\n"
        "print(d.weekday())\n"
        "neu = date(2025, 1, 1)\n"
        "print((d - neu).days)",
        "Rechnen mit Datum und Uhrzeit.\n"
        "Wichtig: date (Datum), datetime (Datum und Zeit), "
        "date.today(), datetime.now(), timedelta (Zeitspanne). "
        "weekday(): 0 ist Montag, 2 also Mittwoch.",
        "Ausgabe:\n"
        "24.12.2025\n"
        "2\n"
        "357"
    },
    {
        "os", nullptr,
        "import os\n"
        "print(os.getcwd())\n"
        "print(os.listdir(\".\"))\n"
        "os.makedirs(\"neu\",\n"
        "            exist_ok=True)\n"
        "print(os.path.exists(\"neu\"))\n"
        "print(os.environ.get(\"HOME\"))",
        "Zugriff auf das Betriebssystem.\n"
        "Wichtig: getcwd() aktueller Ordner, listdir() Inhalt eines "
        "Ordners, makedirs() Ordner anlegen, remove() Datei "
        "löschen, path.exists(), path.join(), environ "
        "(Umgebungsvariablen).",
        nullptr
    },
    {
        "sys", nullptr,
        "import sys\n"
        "print(sys.version)\n"
        "print(sys.argv)\n"
        "if len(sys.argv) < 2:\n"
        "    sys.exit(\"Name fehlt!\")\n"
        "print(\"Hallo\", sys.argv[1])",
        "Infos über Python und das laufende Programm.\n"
        "Wichtig: argv ist die Liste der Start-Argumente. Bei "
        "python3 gruss.py Ana ist argv[1] gleich \"Ana\". exit() "
        "beendet das Programm, path zeigt, wo nach Modulen gesucht "
        "wird.",
        nullptr
    },
    {
        "pathlib", nullptr,
        "from pathlib import Path\n"
        "p = Path(\"daten\") / \"notiz.txt\"\n"
        "p.parent.mkdir(exist_ok=True)\n"
        "p.write_text(\"Hallo\")\n"
        "print(p.read_text())\n"
        "print(p.name, p.suffix)",
        "Moderne Art, mit Dateien und Ordnern zu arbeiten.\n"
        "Wichtig: / setzt Pfade zusammen (klappt auch unter "
        "Windows), read_text(), write_text(), exists(), mkdir(), "
        "glob(\"*.py\") findet Dateien. name, stem, suffix zerlegen "
        "den Namen.",
        "Ausgabe:\n"
        "Hallo\n"
        "notiz.txt .txt"
    },
    {
        "json", nullptr,
        "import json\n"
        "d = {\"name\": \"Ana\", \"alter\": 16}\n"
        "s = json.dumps(d)\n"
        "print(s)\n"
        "zurueck = json.loads(s)\n"
        "print(zurueck[\"alter\"])\n"
        "with open(\"d.json\", \"w\") as f:\n"
        "    json.dump(d, f, indent=2)",
        "Daten als Text speichern und austauschen, z. B. mit "
        "Webseiten.\n"
        "Wichtig: dumps (Daten zu Text), loads (Text zu Daten), "
        "dump und load arbeiten direkt mit Dateien. Achtung: JSON "
        "nutzt \" statt '.",
        "Ausgabe:\n"
        "{\"name\": \"Ana\", \"alter\": 16}\n"
        "16"
    },
    {
        "csv", nullptr,
        "import csv\n"
        "with open(\"n.csv\", \"w\",\n"
        "          newline=\"\") as f:\n"
        "    w = csv.writer(f)\n"
        "    w.writerow([\"Name\", \"Note\"])\n"
        "    w.writerow([\"Ana\", 2])\n"
        "with open(\"n.csv\") as f:\n"
        "    for zeile in csv.reader(f):\n"
        "        print(zeile)",
        "Tabellen als Textdatei, z. B. für Excel.\n"
        "Wichtig: writer/writerow schreibt, reader liest Zeile für "
        "Zeile als Liste. Alle Werte kommen als Text zurück. "
        "DictReader liest jede Zeile als Dictionary. Für deutsches "
        "Excel: delimiter=\";\".",
        "Ausgabe:\n"
        "['Name', 'Note']\n"
        "['Ana', '2']"
    },
    {
        "re", nullptr,
        "import re\n"
        "t = \"Tel: 0171-555, 089-12\"\n"
        "print(re.findall(r\"\\d+\", t))\n"
        "print(re.sub(r\"\\d\", \"#\", t))\n"
        "m = re.search(r\"(\\d+)-\", t)\n"
        "print(m.group(1))",
        "Reguläre Ausdrücke: Muster in Texten suchen.\n"
        "Wichtig: findall (alle Treffer), search (erster Treffer), "
        "sub (ersetzen), match (am Anfang). \\d Ziffer, \\w "
        "Buchstabe oder Ziffer, + einmal oder öfter. r\"...\" "
        "schreibt man, damit \\ bleibt.",
        "Ausgabe:\n"
        "['0171', '555', '089', '12']\n"
        "Tel: ####-###, ###-##\n"
        "0171"
    },
    {
        "collections", nullptr,
        "from collections import (\n"
        "    Counter, defaultdict, deque)\n"
        "c = Counter(\"banane\")\n"
        "print(c.most_common(2))\n"
        "d = defaultdict(list)\n"
        "d[\"a\"].append(1)\n"
        "print(dict(d))\n"
        "q = deque([1, 2, 3])\n"
        "q.appendleft(0)\n"
        "print(q)",
        "Praktische Sammel-Typen.\n"
        "Wichtig: Counter zählt Elemente, defaultdict legt fehlende "
        "Schlüssel selbst an, deque ist eine Liste mit schnellem "
        "Einfügen an beiden Enden, namedtuple ist ein Tupel mit "
        "Namen.",
        "Ausgabe:\n"
        "[('a', 2), ('n', 2)]\n"
        "{'a': [1]}\n"
        "deque([0, 1, 2, 3])"
    },
    {
        "itertools", nullptr,
        "import itertools as it\n"
        "k = it.combinations(\"abc\", 2)\n"
        "print([\"\".join(x) for x in k])\n"
        "p = it.product(\"01\", repeat=2)\n"
        "print([\"\".join(x) for x in p])\n"
        "z = it.count(10, 5)\n"
        "print(next(z), next(z))",
        "Werkzeuge für Schleifen und Kombinatorik.\n"
        "Wichtig: combinations (Auswahl ohne Reihenfolge), "
        "permutations (mit Reihenfolge), product (alle "
        "Kombinationen), count (endlos zählen), cycle (endlos "
        "wiederholen), chain (Listen verketten).",
        "Ausgabe:\n"
        "['ab', 'ac', 'bc']\n"
        "['00', '01', '10', '11']\n"
        "10 15"
    },
    {
        "statistics", nullptr,
        "import statistics as st\n"
        "w = [2, 4, 4, 5, 7, 8]\n"
        "print(st.mean(w))\n"
        "print(st.median(w))\n"
        "print(st.mode(w))\n"
        "print(round(st.stdev(w), 2))",
        "Statistik für Messwerte und Noten.\n"
        "Wichtig: mean (Mittelwert), median (Wert in der Mitte), "
        "mode (häufigster Wert), stdev (Standardabweichung: wie "
        "stark die Werte streuen).",
        "Ausgabe:\n"
        "5\n"
        "4.5\n"
        "4\n"
        "2.19"
    },
    {
        "string", nullptr,
        "import string\n"
        "print(string.ascii_lowercase)\n"
        "print(string.digits)\n"
        "print(string.punctuation)",
        "Fertige Zeichen-Sammlungen.\n"
        "Wichtig: ascii_letters (alle Buchstaben), ascii_uppercase, "
        "digits (Ziffern), punctuation (Satzzeichen). Mit "
        "random.choice daraus kann man z. B. Passwörter bauen.",
        "Ausgabe:\n"
        "abcdefghijklmnopqrstuvwxyz\n"
        "0123456789\n"
        "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~"
    },
    {
        "turtle", nullptr,
        "import turtle\n"
        "t = turtle.Turtle()\n"
        "for i in range(4):\n"
        "    t.forward(100)\n"
        "    t.left(90)\n"
        "t.color(\"red\")\n"
        "t.circle(50)\n"
        "turtle.done()",
        "Eine Schildkröte zeichnet Linien, gut für Einsteiger.\n"
        "Wichtig: forward (vor), left/right (drehen in Grad), "
        "penup/pendown (Stift heben und senken), goto(x, y), color, "
        "circle, speed. done() hält das Fenster offen.",
        nullptr
    },
    {
        "tkinter", nullptr,
        "import tkinter as tk\n"
        "def klick():\n"
        "    l.config(text=\"Danke!\")\n"
        "f = tk.Tk()\n"
        "f.title(\"Test\")\n"
        "l = tk.Label(f, text=\"Hallo\")\n"
        "l.pack()\n"
        "tk.Button(f, text=\"Klick\",\n"
        "          command=klick).pack()\n"
        "f.mainloop()",
        "Fenster mit Knöpfen und Feldern (grafische Oberfläche).\n"
        "Wichtig: Tk() Fenster, Label (Text), Button (Knopf, "
        "command = was beim Klick passiert), Entry (Eingabefeld, "
        ".get() liest es), pack() oder grid() ordnen an. mainloop() "
        "startet das Fenster.\n"
        "Linux: evtl. sudo apt install python3-tk",
        nullptr
    },
    {
        "sqlite3", nullptr,
        "import sqlite3\n"
        "c = sqlite3.connect(\":memory:\")\n"
        "c.execute(\"CREATE TABLE t\"\n"
        "          \"(name, note)\")\n"
        "c.execute(\"INSERT INTO t VALUES\"\n"
        "          \"(?, ?)\", (\"Ana\", 2))\n"
        "c.commit()\n"
        "r = c.execute(\"SELECT * FROM t\")\n"
        "print(r.fetchall())\n"
        "c.close()",
        "Eine kleine SQL-Datenbank, schon eingebaut.\n"
        "Wichtig: connect(\"name.db\") öffnet eine Datei "
        "(\":memory:\" nur im Speicher), execute führt SQL aus, "
        "commit speichert, fetchall holt alle Zeilen. Werte immer "
        "mit ? einsetzen, nie mit f-Strings (SQL-Injection).",
        "Ausgabe:\n"
        "[('Ana', 2)]"
    },
    {
        "socket", nullptr,
        "import socket\n"
        "s = socket.create_connection(\n"
        "    (\"example.com\", 80))\n"
        "s.sendall(b\"HEAD / HTTP/1.0\"\n"
        "          b\"\\r\\n\\r\\n\")\n"
        "antwort = s.recv(1024)\n"
        "print(antwort.decode()[:15])\n"
        "s.close()",
        "Netzwerk-Verbindungen auf unterster Ebene (TCP und UDP).\n"
        "Wichtig: create_connection (verbinden), sendall (senden, "
        "Bytes!), recv (empfangen), bind/listen/accept für einen "
        "eigenen Server. Für Webseiten ist requests viel einfacher.",
        nullptr
    },
    {
        "threading", nullptr,
        "from threading import Thread\n"
        "import time\n"
        "def arbeit(name):\n"
        "    for i in range(3):\n"
        "        print(name, i)\n"
        "        time.sleep(0.1)\n"
        "t = Thread(target=arbeit,\n"
        "           args=(\"A\",))\n"
        "t.start()\n"
        "arbeit(\"B\")\n"
        "t.join()",
        "Mehrere Dinge gleichzeitig erledigen (Threads).\n"
        "Wichtig: Thread(target=funktion, args=(...)), start() "
        "startet, join() wartet aufs Ende. Die Ausgaben von A und B "
        "mischen sich. Gemeinsame Daten mit Lock schützen.",
        nullptr
    },
    {
        "subprocess", nullptr,
        "import subprocess\n"
        "r = subprocess.run(\n"
        "    [\"python3\", \"--version\"],\n"
        "    capture_output=True,\n"
        "    text=True)\n"
        "print(r.stdout)\n"
        "print(r.returncode)",
        "Andere Programme starten.\n"
        "Wichtig: run([Programm, Argumente]) startet und wartet. "
        "capture_output=True fängt die Ausgabe ein, text=True "
        "liefert Text statt Bytes. returncode 0 heißt: alles gut.",
        nullptr
    },
    {
        "argparse", nullptr,
        "import argparse\n"
        "p = argparse.ArgumentParser()\n"
        "p.add_argument(\"name\")\n"
        "p.add_argument(\"-n\", type=int,\n"
        "               default=1)\n"
        "a = p.parse_args()\n"
        "for i in range(a.n):\n"
        "    print(\"Hallo\", a.name)",
        "Start-Argumente bequem auswerten.\n"
        "Aufruf z. B.: python3 gruss.py Ana -n 2\n"
        "Wichtig: add_argument legt Argumente fest, type wandelt "
        "um, default ist der Standardwert. Die Hilfe mit -h "
        "entsteht automatisch.",
        "Ausgabe bei python3 gruss.py Ana -n 2:\n"
        "Hallo Ana\n"
        "Hallo Ana"
    },
    {
        "logging", nullptr,
        "import logging\n"
        "logging.basicConfig(\n"
        "    level=logging.DEBUG)\n"
        "log = logging.getLogger(\"app\")\n"
        "log.debug(\"x = 5\")\n"
        "log.info(\"Programm läuft\")\n"
        "log.warning(\"Akku schwach\")\n"
        "log.error(\"Datei fehlt\")",
        "Meldungen mit Stufe ausgeben, besser als print zum "
        "Debuggen.\n"
        "Wichtig: Stufen debug, info, warning, error, critical. "
        "level legt fest, ab welcher Stufe Meldungen erscheinen. "
        "Mit filename=\"log.txt\" landen sie in einer Datei.",
        "Ausgabe:\n"
        "DEBUG:app:x = 5\n"
        "INFO:app:Programm läuft\n"
        "WARNING:app:Akku schwach\n"
        "ERROR:app:Datei fehlt"
    },
    {
        "unittest", nullptr,
        "import unittest as ut\n"
        "\n"
        "def plus(a, b):\n"
        "    return a + b\n"
        "\n"
        "class TestPlus(ut.TestCase):\n"
        "    def test_plus(self):\n"
        "        r = plus(2, 3)\n"
        "        self.assertEqual(r, 5)\n"
        "\n"
        "ut.main()",
        "Eigenen Code automatisch testen.\n"
        "Wichtig: Testklasse erbt von TestCase, jede Methode "
        "beginnt mit test_. assertEqual, assertTrue, assertRaises "
        "prüfen. Ein Punkt in der Ausgabe heißt bestanden, am Ende "
        "steht OK.",
        nullptr
    },
    {
        "requests", nullptr,
        "import requests\n"
        "url = \"https://api.github.com\"\n"
        "r = requests.get(url, timeout=5)\n"
        "print(r.status_code)\n"
        "daten = r.json()\n"
        "print(daten[\"current_user_url\"])",
        "Webseiten und Web-APIs abrufen.\n"
        "Wichtig: get und post, status_code (200 = OK), text "
        "(Inhalt als Text), json() (Inhalt als Dictionary). timeout "
        "verhindert ewiges Warten.\n"
        "Installieren: pip install requests",
        nullptr
    },
    {
        "numpy", nullptr,
        "import numpy as np\n"
        "a = np.array([1, 2, 3])\n"
        "print(a * 2)\n"
        "print(a.mean())\n"
        "m = np.zeros((2, 3))\n"
        "print(m.shape)\n"
        "x = np.linspace(0, 1, 5)\n"
        "print(x)",
        "Schnelles Rechnen mit Zahlenreihen und Matrizen.\n"
        "Wichtig: array, zeros, ones, arange, linspace "
        "(gleichmäßige Werte), Rechnen mit ganzen Arrays ohne "
        "Schleife, mean, max, sum, shape (Größe).\n"
        "Installieren: pip install numpy",
        "Ausgabe:\n"
        "[2 4 6]\n"
        "2.0\n"
        "(2, 3)\n"
        "[0.   0.25 0.5  0.75 1.  ]"
    },
    {
        "pandas", nullptr,
        "import pandas as pd\n"
        "df = pd.DataFrame(\n"
        "    {\"name\": [\"Ana\", \"Ben\"],\n"
        "     \"note\": [2, 1]})\n"
        "print(df[\"note\"].mean())\n"
        "print(df[df[\"note\"] < 2])\n"
        "df.to_csv(\"noten.csv\")",
        "Tabellen (DataFrames) auswerten, wie Excel mit Python.\n"
        "Wichtig: read_csv und read_excel laden, to_csv speichert, "
        "df[\"Spalte\"] wählt eine Spalte, df[Bedingung] filtert, "
        "mean, describe, groupby, sort_values.\n"
        "Installieren: pip install pandas",
        "Ausgabe:\n"
        "1.5\n"
        "  name  note\n"
        "1  Ben     1"
    },
    {
        "matplotlib", nullptr,
        "import matplotlib.pyplot as plt\n"
        "x = [0, 1, 2, 3, 4]\n"
        "y = [v * v for v in x]\n"
        "plt.plot(x, y, \"o-\", label=\"x²\")\n"
        "plt.xlabel(\"x\")\n"
        "plt.ylabel(\"y\")\n"
        "plt.legend()\n"
        "plt.savefig(\"bild.png\")\n"
        "plt.show()",
        "Diagramme zeichnen.\n"
        "Wichtig: plot (Linie), bar (Balken), scatter (Punkte), "
        "hist (Histogramm), xlabel, ylabel, title, legend, grid. "
        "savefig speichert ein Bild, show öffnet ein Fenster.\n"
        "Installieren: pip install matplotlib",
        nullptr
    },
    {
        "flask", nullptr,
        "from flask import Flask\n"
        "app = Flask(__name__)\n"
        "\n"
        "@app.route(\"/\")\n"
        "def start():\n"
        "    return \"Hallo Web!\"\n"
        "\n"
        "app.run(debug=True)",
        "Eine eigene kleine Webseite (Webserver) bauen.\n"
        "Wichtig: @app.route(\"/pfad\") verbindet eine Adresse mit "
        "einer Funktion, ihr return ist die Seite. Danach im "
        "Browser http://127.0.0.1:5000 öffnen. render_template lädt "
        "HTML-Dateien.\n"
        "Installieren: pip install flask",
        nullptr
    },
    {
        "pygame", nullptr,
        "import pygame as pg\n"
        "pg.init()\n"
        "f = pg.display.set_mode(\n"
        "    (400, 300))\n"
        "an = True\n"
        "while an:\n"
        "    for e in pg.event.get():\n"
        "        if e.type == pg.QUIT:\n"
        "            an = False\n"
        "    f.fill(\"black\")\n"
        "    pg.draw.circle(f, \"red\",\n"
        "        (200, 150), 30)\n"
        "    pg.display.flip()\n"
        "pg.quit()",
        "Spiele mit Grafik, Ton und Tastatur.\n"
        "Wichtig: Die Spielschleife holt Ereignisse (event.get), "
        "zeichnet (fill, draw, blit) und zeigt das Bild (flip). "
        "time.Clock().tick(60) begrenzt auf 60 Bilder pro Sekunde.\n"
        "Installieren: pip install pygame",
        nullptr
    },
    {
        "serial (pyserial)", nullptr,
        "import serial\n"
        "# Windows z. B. \"COM3\"\n"
        "port = \"/dev/ttyUSB0\"\n"
        "s = serial.Serial(port, 115200,\n"
        "                  timeout=1)\n"
        "s.write(b\"LED an\\n\")\n"
        "zeile = s.readline()\n"
        "print(zeile.decode().strip())\n"
        "s.close()",
        "Mit Arduino oder ESP32 über USB (serielle Schnittstelle) "
        "reden.\n"
        "Wichtig: Serial(port, baudrate), write (Bytes senden), "
        "readline (eine Zeile lesen), timeout in Sekunden. Die "
        "Baudrate muss auf beiden Seiten gleich sein.\n"
        "Installieren: pip install pyserial (import heißt aber "
        "serial)",
        nullptr
    },
    {
        "gpiozero", nullptr,
        "from gpiozero import LED, Button\n"
        "from signal import pause\n"
        "led = LED(17)\n"
        "taster = Button(2)\n"
        "taster.when_pressed = led.on\n"
        "taster.when_released = led.off\n"
        "pause()",
        "LEDs, Taster und Motoren am Raspberry Pi steuern.\n"
        "Wichtig: Nummern sind GPIO-Nummern, nicht Pin-Nummern der "
        "Leiste. LED: on, off, toggle, blink. Button: is_pressed, "
        "when_pressed. Button nutzt den internen Pull-up, der "
        "Taster schaltet nach GND.\n"
        "Auf Raspberry Pi OS schon installiert.",
        nullptr
    },
    {
        "machine", nullptr,
        "from machine import Pin, ADC\n"
        "import time\n"
        "led = Pin(2, Pin.OUT)\n"
        "poti = ADC(Pin(34))\n"
        "while True:\n"
        "    wert = poti.read_u16()\n"
        "    led.value(wert > 32768)\n"
        "    print(wert)\n"
        "    time.sleep(0.2)",
        "MicroPython auf dem ESP32: Hardware direkt ansteuern.\n"
        "Wichtig: Pin (Ein-/Ausgang), ADC (Spannung messen, "
        "read_u16 gibt 0 bis 65535), PWM (dimmen), I2C, SPI. Für 0 "
        "bis 3,3 V vorher poti.atten(ADC.ATTN_11DB).\n"
        "Kein pip: MicroPython-Firmware auf den ESP32 flashen, z. "
        "B. mit Thonny.",
        nullptr
    },
    {
        "PIL (Pillow)", nullptr,
        "from PIL import Image\n"
        "bild = Image.open(\"foto.jpg\")\n"
        "print(bild.size)\n"
        "klein = bild.resize((200, 150))\n"
        "grau = klein.convert(\"L\")\n"
        "grau.save(\"grau.png\")",
        "Bilder öffnen, ändern und speichern.\n"
        "Wichtig: open, save, size (Breite, Höhe), resize, rotate, "
        "crop (ausschneiden), convert(\"L\") macht Graustufen. "
        "ImageDraw zeichnet Linien und Text.\n"
        "Installieren: pip install pillow (import heißt PIL)",
        nullptr
    },
    {
        "bs4 (BeautifulSoup)", nullptr,
        "from bs4 import BeautifulSoup\n"
        "html = (\"<h1>Hallo</h1>\"\n"
        "        \"<a href='/x'>Link</a>\")\n"
        "s = BeautifulSoup(html,\n"
        "                  \"html.parser\")\n"
        "print(s.h1.text)\n"
        "for a in s.find_all(\"a\"):\n"
        "    print(a[\"href\"], a.text)",
        "HTML von Webseiten auslesen (Web-Scraping), oft mit "
        "requests.\n"
        "Wichtig: find (erstes Element), find_all (alle), select "
        "(CSS-Auswahl), .text (Inhalt), [\"href\"] (Attribut).\n"
        "Installieren: pip install beautifulsoup4",
        "Ausgabe:\n"
        "Hallo\n"
        "/x Link"
    },
    {
        "openpyxl", nullptr,
        "from openpyxl import Workbook\n"
        "wb = Workbook()\n"
        "ws = wb.active\n"
        "ws[\"A1\"] = \"Name\"\n"
        "ws[\"B1\"] = \"Note\"\n"
        "ws.append([\"Ana\", 2])\n"
        "print(ws[\"A2\"].value)\n"
        "wb.save(\"noten.xlsx\")",
        "Excel-Dateien (.xlsx) schreiben und lesen.\n"
        "Wichtig: Workbook() neue Datei, load_workbook(\"x.xlsx\") "
        "öffnen, ws[\"A1\"] eine Zelle, append fügt eine Zeile an, "
        "iter_rows geht Zeilen durch, save speichert.\n"
        "Installieren: pip install openpyxl",
        "Ausgabe:\n"
        "Ana"
    },
    {
        "pytest", nullptr,
        "# Datei: test_rechnen.py\n"
        "def plus(a, b):\n"
        "    return a + b\n"
        "\n"
        "def test_plus():\n"
        "    assert plus(2, 3) == 5\n"
        "\n"
        "def test_minus():\n"
        "    assert plus(2, -3) == -1",
        "Tests ganz einfach schreiben, nur mit assert.\n"
        "Im Terminal pytest eingeben: Es findet alle Dateien "
        "test_*.py und startet jede Funktion test_... Schlägt ein "
        "assert fehl, zeigt pytest genau, welche Werte nicht "
        "passten.\n"
        "Installieren: pip install pytest",
        nullptr
    },
// INHALT-BIBLIOTHEKEN-ENDE
};

static Lernkarte themen_karte(int i) { return THEMEN[i]; }
static Lernkarte quiz_karte(int i)   { return QUIZ[i]; }

static Lernstapel themen_stapel = { "THEMEN", ANZAHL_VON(THEMEN), themen_karte,
                                    nullptr, 0, nullptr, 0, nullptr };
static Lernstapel quiz_stapel   = { "QUIZ", ANZAHL_VON(QUIZ), quiz_karte,
                                    nullptr, 0, "Tippen für die Lösung", 0, nullptr };
static Lernstapel bib_stapel    = { "BIBLIOTHEKEN", ANZAHL_VON(BIBLIOTHEKEN), nullptr,
                                    nullptr, 0, "Tippen für die Lösung", 0, BIBLIOTHEKEN };


static void back_to_python(lv_event_t *event) { show_python(); }

static void befehle_clicked(lv_event_t *event) { show_karten(befehle_stapel, back_to_python); }


// ------------------------------------------------------------
// Suchliste: Befehle, Themen und Quiz
// ------------------------------------------------------------

static int  bef_anzahl() { return ANZAHL_VON(BEFEHLE); }
static void bef_text(int i, const char **a, const char **b) { *a = BEFEHLE[i].vorne; *b = BEFEHLE[i].hinten; }
static void bef_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(befehle_stapel, i, z); }

static int  thema_anzahl() { return ANZAHL_VON(THEMEN); }
static void thema_text(int i, const char **a, const char **b) { *a = THEMEN[i].titel; *b = "Thema"; }
static void thema_oeffnen(int i, lv_event_cb_t z)
{
    themen_stapel.current = i;
    show_lernkarten(themen_stapel, z);
}

// Beim Quiz steht in der Liste die erste Zeile des Codes.
// Die Liste benutzt den Text sofort, ein Puffer reicht also.
static int  quiz_anzahl() { return ANZAHL_VON(QUIZ); }
static void quiz_text(int i, const char **a, const char **b)
{
    static char zeile[48];
    const char *code = QUIZ[i].code;
    int n = 0;
    while (code[n] != '\0' && code[n] != '\n' && n < (int)sizeof(zeile) - 1)
    {
        zeile[n] = code[n];
        n++;
    }
    zeile[n] = '\0';
    *a = zeile;
    *b = "Quiz";
}
static void quiz_oeffnen(int i, lv_event_cb_t z)
{
    quiz_stapel.current = i;
    show_lernkarten(quiz_stapel, z);
}

static int  bib_anzahl() { return ANZAHL_VON(BIBLIOTHEKEN); }
static void bib_text(int i, const char **a, const char **b) { *a = BIBLIOTHEKEN[i].titel; *b = "Bibliothek"; }
static void bib_oeffnen(int i, lv_event_cb_t z)
{
    bib_stapel.current = i;
    show_lernkarten(bib_stapel, z);
}

static const ListenQuelle PYTHON_QUELLEN[] =
{
    { bef_anzahl,   bef_text,   bef_oeffnen },
    { thema_anzahl, thema_text, thema_oeffnen },
    { quiz_anzahl,  quiz_text,  quiz_oeffnen },
    { bib_anzahl,   bib_text,   bib_oeffnen },
};

static Liste python_liste = { "PYTHON", PYTHON_QUELLEN, ANZAHL_VON(PYTHON_QUELLEN),
                              back_to_python, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(python_liste); }
static void themen_clicked(lv_event_t *event)  { show_lernkarten(themen_stapel, back_to_python); }
static void quiz_clicked(lv_event_t *event)    { show_lernkarten(quiz_stapel, back_to_python); }
static void bib_clicked(lv_event_t *event)     { show_lernkarten(bib_stapel, back_to_python); }


void show_python()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("PYTHON");

    char text[4][32];
    snprintf(text[0], sizeof(text[0]), "BEFEHLE (%d)", ANZAHL_VON(BEFEHLE));
    snprintf(text[1], sizeof(text[1]), "THEMEN (%d)", ANZAHL_VON(THEMEN));
    snprintf(text[2], sizeof(text[2]), "QUIZ (%d)", ANZAHL_VON(QUIZ));
    snprintf(text[3], sizeof(text[3]), "BIBLIOTHEKEN (%d)", ANZAHL_VON(BIBLIOTHEKEN));

    const MenuEintrag eintraege[] =
    {
        { text[0], befehle_clicked },
        { text[1], themen_clicked },
        { text[2], quiz_clicked },
        { text[3], bib_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void python_fortschritt_zuruecksetzen()
{
    stapel_zuruecksetzen(befehle_stapel);
    themen_stapel.current = 0;
    quiz_stapel.current   = 0;
    bib_stapel.current    = 0;
}

void python_gewusst_loeschen()
{
    stapel_gewusst_loeschen(befehle_stapel);
}

int python_anzahl_gewusst()
{
    return stapel_anzahl_gewusst(befehle_stapel);
}

int anzahl_python()
{
    return ANZAHL_VON(BEFEHLE) + ANZAHL_VON(THEMEN) + ANZAHL_VON(QUIZ) +
           ANZAHL_VON(BIBLIOTHEKEN);
}
