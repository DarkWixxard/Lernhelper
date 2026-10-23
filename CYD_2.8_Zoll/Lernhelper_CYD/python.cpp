// ============================================================
// PYTHON
//
// Untermenü mit vier Bereichen:
//
//   +--------------------------------+
//   | <           PYTHON        [Q]  |
//   |   +------------------------+   |
//   |   |     BEFEHLE (150)      |   |
//   |   +------------------------+   |
//   |   |     THEMEN (60)        |   |
//   |   +------------------------+   |
//   |   |       QUIZ (44)        |   |
//   |   +------------------------+   |
//   |   |  BIBLIOTHEKEN (35)     |   |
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
// Alle Quiz-Ausgaben wurden mit echtem Python geprüft.
//
// Die Lupe oben rechts öffnet eine Suchliste über alle drei Bereiche.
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
        "print(math.sqrt(16))",
        "Mathe-Funktionen wie Wurzel, Sinus und die Zahl pi.",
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
