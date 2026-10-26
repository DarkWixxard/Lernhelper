// ============================================================
// BASH
//
// Untermenü mit drei Bereichen, aufgebaut wie Python:
//
//   +--------------------------------+
//   | <            BASH         [Q]  |
//   |   +------------------------+   |
//   |   |     BEFEHLE (120)      |   |
//   |   +------------------------+   |
//   |   |     SKRIPTE (40)       |   |
//   |   +------------------------+   |
//   |   |       QUIZ (30)        |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// BEFEHLE: Karteikarten, vorne der Befehl, hinten was er tut
// SKRIPTE: Lernkarten mit Beispiel und Erklärung
// QUIZ:    Was gibt das aus? Antippen zeigt die Lösung.
//
// Code steht in der Code-Schrift (lerncode). Eine Code-Zeile darf
// höchstens 32 Zeichen lang sein, sonst wird sie auf dem CYD
// umgebrochen. Neue Befehle immer HINTEN anfügen: Gespeichert
// wird pro Karte nur ein Bit "gewusst", in der Reihenfolge der Liste.
//
// Alle Skripte und Quiz-Ausgaben wurden mit echter Bash (5.2)
// ausgeführt und geprüft.
// ============================================================

#include <stdio.h>
#include "screens.h"


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------

// { "Befehl", "was er tut" }
static const Karte BEFEHLE[] =
{
// INHALT-BEFEHLE-ANFANG
    { "pwd",
      "zeigt den Ordner, in dem du gerade bist (print working "
      "directory)" },
    { "cd projekte",
      "wechselt in den Ordner „projekte“" },
    { "cd ..",
      "geht eine Ordner-Ebene nach oben" },
    { "cd",
      "ohne Ziel: zurück in deinen Home-Ordner (wie cd ~)" },
    { "cd -",
      "springt zurück in den Ordner, in dem du vorher warst" },
    { "ls",
      "listet die Dateien und Ordner im aktuellen Ordner" },
    { "ls -la",
      "alle Dateien mit Details (Rechte, Größe, Datum), auch "
      "versteckte, die mit . beginnen" },
    { "ls -lh",
      "Liste mit gut lesbaren Größen wie 4.0K, 12M, 1.5G" },
    { "mkdir test",
      "legt den Ordner „test“ an" },
    { "mkdir -p a/b/c",
      "legt auch alle fehlenden Zwischenordner an, kein Fehler, "
      "wenn es sie schon gibt" },
    { "rmdir test",
      "löscht einen Ordner, aber nur, wenn er leer ist" },
    { "touch notiz.txt",
      "legt eine leere Datei an (gibt es sie schon: Änderungszeit "
      "wird auf jetzt gesetzt)" },
    { "cp a.txt b.txt",
      "kopiert a.txt nach b.txt" },
    { "cp -r ordner kopie",
      "kopiert einen Ordner mit allem Inhalt (r = rekursiv)" },
    { "mv alt.txt neu.txt",
      "benennt eine Datei um" },
    { "mv bild.jpg fotos/",
      "verschiebt bild.jpg in den Ordner fotos" },
    { "rm datei.txt",
      "löscht eine Datei sofort und endgültig, es gibt keinen "
      "Papierkorb" },
    { "rm -r ordner",
      "löscht einen Ordner mit allem Inhalt. Vorsicht!" },
    { "rm -i *.txt",
      "fragt vor jedem Löschen nach (i = interaktiv)" },
    { "ln -s /pfad/ziel link",
      "legt eine Verknüpfung (symbolischer Link) „link“ an, die auf "
      "das Ziel zeigt" },
    { "find . -name \"*.txt\"",
      "sucht ab hier (auch in Unterordnern) alle Dateien, die auf "
      ".txt enden" },
    { "find . -type d",
      "findet nur Ordner (d = directory, f = Datei)" },
    { "find . -mtime -1",
      "findet Dateien, die in den letzten 24 Stunden geändert "
      "wurden" },
    { "tree",
      "zeigt Ordner und Dateien als Baum (evtl. erst mit sudo apt "
      "install tree installieren)" },
    { "file bild.png",
      "verrät, was in einer Datei steckt, z. B. PNG-Bild oder Text" },
    { "cat datei.txt",
      "gibt den ganzen Inhalt der Datei aus" },
    { "cat a.txt b.txt > c.txt",
      "hängt zwei Dateien aneinander und speichert das Ergebnis in "
      "c.txt" },
    { "less datei.txt",
      "zeigt eine lange Datei seitenweise. Pfeiltasten blättern, / "
      "sucht, q beendet" },
    { "head -n 5 datei.txt",
      "zeigt die ersten 5 Zeilen" },
    { "tail -n 5 datei.txt",
      "zeigt die letzten 5 Zeilen" },
    { "tail -f log.txt",
      "zeigt neue Zeilen live, sobald sie dazukommen. Strg+C "
      "beendet" },
    { "wc -l datei.txt",
      "zählt die Zeilen (wc = word count, -w zählt Wörter, -c "
      "Bytes)" },
    { "nano datei.txt",
      "einfacher Texteditor im Terminal. Strg+O speichert, Strg+X "
      "beendet" },
    { "grep \"fehler\" log.txt",
      "zeigt alle Zeilen, in denen „fehler“ vorkommt" },
    { "grep -i \"fehler\" log.txt",
      "sucht ohne auf Groß- und Kleinschreibung zu achten" },
    { "grep -n \"x\" datei.txt",
      "zeigt vor jedem Treffer die Zeilennummer" },
    { "grep -r \"TODO\" .",
      "sucht in allen Dateien im Ordner und in allen Unterordnern" },
    { "grep -v \"#\" datei.txt",
      "zeigt nur die Zeilen OHNE # (v = umkehren)" },
    { "grep -c \"x\" datei.txt",
      "zählt, wie viele Zeilen einen Treffer haben" },
    { "sort namen.txt",
      "gibt die Zeilen alphabetisch sortiert aus" },
    { "sort -n zahlen.txt",
      "sortiert nach Zahlenwert: 9 kommt vor 10" },
    { "sort -r namen.txt",
      "sortiert rückwärts (Z bis A)" },
    { "uniq",
      "entfernt doppelte Zeilen, aber nur direkt hintereinander. "
      "Darum meist erst sort" },
    { "sort | uniq -c",
      "zählt, wie oft jede Zeile vorkommt" },
    { "cut -d, -f2 daten.csv",
      "schneidet Spalte 2 aus, Trennzeichen ist das Komma" },
    { "cut -d: -f1 /etc/passwd",
      "zeigt alle Benutzernamen (Spalte 1, getrennt durch :)" },
    { "tr a-z A-Z",
      "wandelt Klein- in Großbuchstaben um (liest von der Eingabe, "
      "z. B. hinter einer Pipe)" },
    { "tr -d '\\r'",
      "löscht Zeichen, hier die Windows-Zeilenenden \\r" },
    { "sed 's/a/b/g'",
      "ersetzt in jeder Zeile jedes a durch b (ohne g nur das "
      "erste)" },
    { "sed -i 's/alt/neu/g' f.txt",
      "ersetzt direkt in der Datei f.txt (i = in place)" },
    { "sed -n '3p' datei.txt",
      "gibt nur Zeile 3 aus" },
    { "awk '{print $1}'",
      "gibt von jeder Zeile das erste Wort (Spalte 1) aus" },
    { "awk -F, '{print $2}'",
      "gibt Spalte 2 aus, Trennzeichen ist das Komma" },
    { "diff a.txt b.txt",
      "zeigt die Unterschiede zwischen zwei Dateien. < = nur in a, "
      "> = nur in b" },
    { "chmod +x skript.sh",
      "macht eine Datei ausführbar" },
    { "chmod 755 skript.sh",
      "Rechte rwxr-xr-x: Besitzer darf alles, die anderen lesen und "
      "ausführen (r=4, w=2, x=1)" },
    { "chmod 644 datei.txt",
      "Rechte rw-r--r--: Besitzer liest und schreibt, die anderen "
      "lesen nur" },
    { "chown pi:pi datei.txt",
      "macht pi zum Besitzer und pi zur Gruppe der Datei (meist mit "
      "sudo)" },
    { "sudo befehl",
      "führt den Befehl als Administrator (root) aus" },
    { "sudo !!",
      "wiederholt den letzten Befehl mit sudo" },
    { "umask",
      "zeigt die Rechte-Maske. 022 heißt: neue Dateien bekommen "
      "644, neue Ordner 755" },
    { "id",
      "zeigt deine Benutzer-Nummer und deine Gruppen" },
    { "passwd",
      "ändert dein Passwort" },
    { "ps aux",
      "listet alle laufenden Prozesse mit Nummer (PID), Benutzer, "
      "CPU und Speicher" },
    { "ps aux | grep python",
      "sucht in der Prozessliste nach python" },
    { "top",
      "Prozesse live, sortiert nach CPU-Last. q beendet" },
    { "htop",
      "wie top, aber bunter und mit Pfeiltasten bedienbar (evtl. "
      "installieren)" },
    { "kill 1234",
      "bittet den Prozess mit der PID 1234, sich zu beenden (Signal "
      "TERM)" },
    { "kill -9 1234",
      "beendet den Prozess sofort und hart (Signal KILL). Nur wenn "
      "kill allein nicht hilft" },
    { "pkill python3",
      "beendet Prozesse nach ihrem Namen" },
    { "sleep 60 &",
      "& startet den Befehl im Hintergrund, du kannst gleich "
      "weiterarbeiten" },
    { "jobs",
      "zeigt die Hintergrund-Jobs dieses Terminals" },
    { "fg %1",
      "holt Job 1 in den Vordergrund" },
    { "bg %1",
      "lässt den angehaltenen Job 1 im Hintergrund weiterlaufen" },
    { "nohup ./lang.sh &",
      "läuft weiter, auch wenn du dich abmeldest. Ausgabe landet in "
      "nohup.out" },
    { "sleep 5",
      "wartet 5 Sekunden" },
    { "df -h",
      "zeigt, wie voll die Laufwerke sind (h = gut lesbar)" },
    { "du -sh ordner",
      "zeigt, wie viel Platz ein Ordner belegt (s = nur die Summe)" },
    { "free -h",
      "zeigt freien und belegten Arbeitsspeicher (RAM)" },
    { "uname -a",
      "zeigt Infos zum System: Kernel-Version, Rechnername, "
      "Prozessor-Typ" },
    { "uptime",
      "wie lange läuft der Rechner schon, und wie hoch ist die "
      "Last?" },
    { "whoami",
      "zeigt deinen Benutzernamen" },
    { "date",
      "zeigt Datum und Uhrzeit" },
    { "date +%Y-%m-%d",
      "Datum in eigenem Format, z. B. 2026-10-26 (%H:%M = "
      "Stunde:Minute)" },
    { "history",
      "zeigt die zuletzt eingegebenen Befehle mit Nummer" },
    { "!!",
      "wiederholt den letzten Befehl" },
    { "which python3",
      "zeigt, wo das Programm liegt, z. B. /usr/bin/python3" },
    { "type cd",
      "verrät, ob etwas ein Programm, ein Alias oder in die Bash "
      "eingebaut ist" },
    { "man ls",
      "öffnet das Handbuch zu ls. / sucht, q beendet" },
    { "ls --help",
      "zeigt eine Kurzhilfe mit allen Optionen" },
    { "alias ll='ls -la'",
      "legt die Abkürzung ll an. Gilt nur im aktuellen Terminal, "
      "dauerhaft in ~/.bashrc" },
    { "clear",
      "leert den Bildschirm (wie Strg+L)" },
    { "sudo reboot",
      "startet den Rechner neu" },
    { "sudo shutdown -h now",
      "fährt den Rechner sofort herunter" },
    { "lsusb",
      "listet die angeschlossenen USB-Geräte" },
    { "ping -c 4 google.de",
      "schickt 4 Test-Pakete und zeigt, ob und wie schnell "
      "Antworten kommen" },
    { "ip a",
      "zeigt die Netzwerk-Schnittstellen und ihre IP-Adressen" },
    { "hostname -I",
      "zeigt kurz alle IP-Adressen des Rechners" },
    { "ss -tulpn",
      "zeigt offene Ports und welches Programm dort lauscht (t=TCP, "
      "u=UDP, l=lauschend, p=Programm, n=Nummern)" },
    { "curl https://example.com",
      "lädt eine Webseite und gibt sie im Terminal aus" },
    { "curl -O url",
      "lädt eine Datei herunter und speichert sie unter ihrem Namen" },
    { "wget url",
      "lädt eine Datei herunter" },
    { "ssh pi@192.168.1.20",
      "meldet dich als Benutzer pi auf einem anderen Rechner an" },
    { "scp a.txt pi@192.168.1.20:~",
      "kopiert a.txt über ssh in den Home-Ordner von pi" },
    { "sudo apt update",
      "holt die neuesten Paketlisten (installiert noch nichts)" },
    { "sudo apt upgrade",
      "aktualisiert alle installierten Pakete" },
    { "sudo apt install htop",
      "installiert das Paket htop" },
    { "sudo apt remove htop",
      "entfernt das Paket htop" },
    { "apt search editor",
      "sucht Pakete, die zum Wort passen" },
    { "tar -czf a.tar.gz ordner",
      "packt den Ordner in ein Archiv (c = erstellen, z = mit gzip "
      "packen, f = Dateiname folgt)" },
    { "tar -xzf a.tar.gz",
      "packt das Archiv im aktuellen Ordner aus (x = extrahieren)" },
    { "tar -tzf a.tar.gz",
      "zeigt den Inhalt des Archivs, ohne auszupacken (t = Liste)" },
    { "zip -r a.zip ordner",
      "packt den Ordner in eine ZIP-Datei" },
    { "unzip a.zip",
      "packt eine ZIP-Datei aus" },
    { "ls > liste.txt",
      "schreibt die Ausgabe in eine Datei. Die Datei wird "
      "überschrieben!" },
    { "echo Hi >> log.txt",
      "hängt die Ausgabe hinten an die Datei an" },
    { "sort < namen.txt",
      "der Befehl liest seine Eingabe aus der Datei" },
    { "ls | wc -l",
      "Pipe: die Ausgabe von ls wird die Eingabe von wc" },
    { "befehl 2> fehler.txt",
      "schreibt nur die Fehlermeldungen (Kanal 2 = stderr) in die "
      "Datei" },
    { "befehl &> alles.txt",
      "schreibt normale Ausgabe und Fehler in die Datei" },
    { "befehl > /dev/null",
      "wirft die Ausgabe weg. /dev/null ist der „Mülleimer“" },
    { "befehl > out.txt 2>&1",
      "leitet zuerst die Ausgabe in die Datei, dann die Fehler "
      "dorthin, wo die Ausgabe hingeht" },
    { "ls | tee liste.txt",
      "zeigt die Ausgabe an UND speichert sie in der Datei" },
    { "echo $HOME",
      "dein Home-Ordner, z. B. /home/pi" },
    { "echo $PATH",
      "Ordner, in denen die Bash nach Programmen sucht, getrennt "
      "durch :" },
    { "echo $USER",
      "dein Benutzername" },
    { "echo $?",
      "Exit-Code des letzten Befehls: 0 = alles ok, sonst Fehler" },
    { "$#",
      "im Skript: Anzahl der übergebenen Parameter" },
    { "$1",
      "im Skript: der erste Parameter ($2 der zweite usw.)" },
    { "$@",
      "im Skript: alle Parameter. Als \"$@\" bleibt jeder Parameter "
      "einzeln erhalten" },
    { "$0",
      "im Skript: Name des Skripts" },
    { "echo $$",
      "Prozessnummer (PID) der laufenden Shell" },
    { "export NAME=wert",
      "setzt eine Umgebungsvariable, die auch gestartete Programme "
      "sehen" },
    { "~",
      "steht für deinen Home-Ordner: cd ~/fotos" },
    { "ls *.txt",
      "* passt auf beliebig viele Zeichen: alle Dateien, die auf "
      ".txt enden" },
    { "ls bild?.jpg",
      "? passt auf genau ein Zeichen: bild1.jpg, bildA.jpg" },
    { "ls [abc]*",
      "[abc] passt auf eines der Zeichen: Dateien, die mit a, b "
      "oder c beginnen" },
    { "echo {1..5}",
      "ergibt 1 2 3 4 5" },
    { "mkdir tag{1..3}",
      "legt tag1, tag2 und tag3 an" },
    { "make && ./prog",
      "&&: der zweite Befehl läuft nur, wenn der erste geklappt hat" },
    { "cd x || echo Fehler",
      "||: der zweite Befehl läuft nur, wenn der erste fehlschlägt" },
    { "cd /tmp; ls",
      "; trennt Befehle, sie laufen nacheinander, egal ob einer "
      "fehlschlägt" },
    { "Strg+C",
      "bricht den laufenden Befehl ab" },
    { "Strg+D",
      "beendet die Eingabe; in einer leeren Zeile schließt es das "
      "Terminal" },
    { "Strg+R",
      "sucht rückwärts in den alten Befehlen. Weiter tippen grenzt "
      "ein, Enter führt aus" },
    { "Tab",
      "vervollständigt Befehle und Dateinamen. 2x Tab zeigt alle "
      "Möglichkeiten" },
    { "Pfeil ↑",
      "holt den vorigen Befehl zurück" },
    { "Strg+L",
      "leert den Bildschirm" },
    { "Strg+A / Strg+E",
      "springt an den Anfang / das Ende der Zeile" },
    { "Strg+Z",
      "hält den laufenden Befehl an. Mit fg oder bg geht es weiter" },
// INHALT-BEFEHLE-ENDE
};

// Titel, Bild (keins), Code, Text, Lösung
static const Thema SKRIPTE[] =
{
// INHALT-SKRIPTE-ANFANG
    {
        "Erstes Skript", nullptr,
        "#!/bin/bash\n"
        "# Datei: hallo.sh\n"
        "echo \"Hallo Welt\"\n"
        "\n"
        "# Im Terminal:\n"
        "# chmod +x hallo.sh\n"
        "# ./hallo.sh",
        "Die erste Zeile (Shebang) sagt, welches Programm das Skript "
        "ausführt. chmod +x macht die Datei ausführbar, ./ heißt „im "
        "aktuellen Ordner“. Ohne chmod geht es auch so: bash hallo.sh",
        nullptr
    },
    {
        "echo und Variablen", nullptr,
        "#!/bin/bash\n"
        "name=\"Ana\"\n"
        "alter=16\n"
        "echo \"$name ist $alter.\"\n"
        "echo \"Das ist ${name}s Rad.\"",
        "Bei der Zuweisung KEINE Leerzeichen um das = (name = \"Ana\" "
        "ist ein Fehler). $name liest den Wert. ${name} braucht man, "
        "wenn direkt Buchstaben folgen.\n"
        "Ausgabe:\n"
        "Ana ist 16.\n"
        "Das ist Anas Rad.",
        nullptr
    },
    {
        "Anführungszeichen", nullptr,
        "#!/bin/bash\n"
        "x=\"Welt\"\n"
        "echo \"Hallo $x\"\n"
        "echo 'Hallo $x'\n"
        "echo \"Preis: 5 \\$\"",
        "In \"doppelten\" Anführungszeichen setzt die Bash Variablen "
        "ein. In 'einfachen' bleibt alles genau so stehen. \\$ "
        "schützt ein einzelnes Zeichen.\n"
        "Ausgabe:\n"
        "Hallo Welt\n"
        "Hallo $x\n"
        "Preis: 5 $",
        nullptr
    },
    {
        "Eingabe mit read", nullptr,
        "#!/bin/bash\n"
        "read -p \"Wie heißt du? \" name\n"
        "read -p \"Alter? \" alter\n"
        "echo \"Hallo $name ($alter)\"",
        "read wartet auf eine Eingabe und speichert sie in der "
        "Variablen. -p zeigt vorher einen Text an. read -s versteckt "
        "die Eingabe (für Passwörter).",
        nullptr
    },
    {
        "Parameter", nullptr,
        "#!/bin/bash\n"
        "# Aufruf: ./gruss.sh Ana Ben\n"
        "echo \"Skript: $0\"\n"
        "echo \"Anzahl: $#\"\n"
        "echo \"Erster: $1\"\n"
        "echo \"Alle:   $@\"",
        "Was du hinter den Skriptnamen schreibst, landet in $1, $2 "
        "usw. $# ist die Anzahl, $@ sind alle Parameter, $0 ist der "
        "Name des Skripts.\n"
        "Hier: Anzahl 2, Erster Ana, Alle Ana Ben.",
        nullptr
    },
    {
        "Rechnen", nullptr,
        "#!/bin/bash\n"
        "a=7\n"
        "b=2\n"
        "echo $((a + b))   # 9\n"
        "echo $((a / b))   # 3\n"
        "echo $((a % b))   # 1\n"
        "echo $((a ** b))  # 49\n"
        "((a++))\n"
        "echo $a           # 8",
        "In $(( )) rechnet die Bash, das $ vor Variablen darf dort "
        "fehlen. Es gibt nur ganze Zahlen: / schneidet die "
        "Kommastellen ab, % ist der Rest. Kommazahlen kann bc: echo "
        "\"scale=2; 7/2\" | bc ergibt 3.50",
        nullptr
    },
    {
        "Befehlsersetzung", nullptr,
        "#!/bin/bash\n"
        "heute=$(date +%d.%m.%Y)\n"
        "anzahl=$(ls | wc -l)\n"
        "echo \"Heute ist der $heute\"\n"
        "echo \"Hier sind $anzahl Dateien\"",
        "$( ) führt den Befehl darin aus und setzt seine Ausgabe an "
        "dieser Stelle ein. So kannst du Ergebnisse von Befehlen in "
        "Variablen speichern. Alte Schreibweise: `befehl` mit "
        "Backticks.",
        nullptr
    },
    {
        "if mit [ ]", nullptr,
        "#!/bin/bash\n"
        "zahl=$1\n"
        "if [ \"$zahl\" -gt 10 ]; then\n"
        "  echo \"größer als 10\"\n"
        "elif [ \"$zahl\" -eq 10 ]; then\n"
        "  echo \"genau 10\"\n"
        "else\n"
        "  echo \"kleiner als 10\"\n"
        "fi",
        "[ ist ein eigener Befehl, darum brauchst du Leerzeichen nach "
        "[ und vor ]. then steht in einer neuen Zeile oder nach einem "
        ";. elif heißt „sonst wenn“, fi beendet das if.",
        nullptr
    },
    {
        "[[ ]] statt [ ]", nullptr,
        "#!/bin/bash\n"
        "name=\"Ana Lena\"\n"
        "if [[ $name == A* ]]; then\n"
        "  echo \"beginnt mit A\"\n"
        "fi\n"
        "if [[ -n $name && $name == *a ]]\n"
        "then\n"
        "  echo \"endet mit a\"\n"
        "fi",
        "[[ ]] gibt es nur in der Bash. Dort gehen Muster wie A* "
        "(beginnt mit A), && und || direkt in der Klammer, und "
        "Leerzeichen in Variablen stören nicht. Wichtig: das Muster "
        "rechts nicht in Anführungszeichen setzen.",
        nullptr
    },
    {
        "Zahlen vergleichen", nullptr,
        "a=3\n"
        "b=5\n"
        "[ $a -eq $b ]  # gleich\n"
        "[ $a -ne $b ]  # ungleich\n"
        "[ $a -lt $b ]  # kleiner\n"
        "[ $a -le $b ]  # kleiner gleich\n"
        "[ $a -gt $b ]  # größer\n"
        "[ $a -ge $b ]  # größer gleich\n"
        "(( a < b ))    # geht auch",
        "Für Zahlen nimmt man in [ ] die Kürzel: eq = equal, lt = "
        "less than, gt = greater than. Achtung: In [ ] ist > eine "
        "Umleitung in eine Datei! In (( )) darfst du dagegen <, >, == "
        "wie in Mathe schreiben.",
        nullptr
    },
    {
        "Texte vergleichen", nullptr,
        "#!/bin/bash\n"
        "read -p \"Passwort? \" pw\n"
        "if [ -z \"$pw\" ]; then\n"
        "  echo \"Nichts eingegeben\"\n"
        "elif [ \"$pw\" = \"geheim\" ]; then\n"
        "  echo \"Richtig\"\n"
        "else\n"
        "  echo \"Falsch\"\n"
        "fi",
        "= prüft, ob zwei Texte gleich sind (in der Bash geht auch "
        "==), != ob sie verschieden sind. -z: Text ist leer, -n: Text "
        "ist nicht leer. Variablen in \"\" setzen, sonst gibt es bei "
        "leerer Eingabe einen Fehler.",
        nullptr
    },
    {
        "Dateien prüfen", nullptr,
        "#!/bin/bash\n"
        "f=\"notizen.txt\"\n"
        "if [ -f \"$f\" ]; then\n"
        "  echo \"$f ist eine Datei\"\n"
        "elif [ -d \"$f\" ]; then\n"
        "  echo \"$f ist ein Ordner\"\n"
        "else\n"
        "  echo \"$f gibt es nicht\"\n"
        "fi\n"
        "[ -x run.sh ] && echo \"ok\"",
        "-e: existiert, -f: normale Datei, -d: Ordner, -r/-w/-x: "
        "lesbar/schreibbar/ausführbar, -s: nicht leer. Ein ! dreht "
        "den Test um: [ ! -d backup ] heißt „es gibt keinen Ordner "
        "backup“.",
        nullptr
    },
    {
        "case", nullptr,
        "#!/bin/bash\n"
        "case $1 in\n"
        "  start)\n"
        "    echo \"Starte ...\" ;;\n"
        "  stop|ende)\n"
        "    echo \"Stoppe ...\" ;;\n"
        "  *)\n"
        "    echo \"start oder stop?\" ;;\n"
        "esac",
        "case vergleicht einen Wert mit mehreren Mustern. | heißt "
        "„oder“, * passt auf alles andere. Jeder Zweig endet mit ;; "
        "und esac (case rückwärts) beendet den Block.",
        nullptr
    },
    {
        "for mit Liste", nullptr,
        "#!/bin/bash\n"
        "for obst in Apfel Birne Kiwi; do\n"
        "  echo \"Ich mag $obst\"\n"
        "done",
        "Die Schleife läuft einmal für jedes Wort der Liste. Die "
        "Variable obst hat jedes Mal den nächsten Wert. Zwischen do "
        "und done steht, was wiederholt wird.",
        nullptr
    },
    {
        "for mit Zahlen", nullptr,
        "#!/bin/bash\n"
        "for i in {1..5}; do\n"
        "  echo \"Runde $i\"\n"
        "done\n"
        "for ((i=0; i<10; i+=2)); do\n"
        "  echo -n \"$i \"\n"
        "done\n"
        "echo",
        "{1..5} ergibt 1 2 3 4 5, {0..10..2} zählt in "
        "Zweierschritten. Die zweite Form kennt man aus C: Start; "
        "Bedingung; Schritt. echo -n macht keinen Zeilenumbruch, die "
        "zweite Schleife gibt 0 2 4 6 8 aus.",
        nullptr
    },
    {
        "for über Dateien", nullptr,
        "#!/bin/bash\n"
        "for f in *.txt; do\n"
        "  [ -e \"$f\" ] || continue\n"
        "  n=$(wc -l < \"$f\")\n"
        "  echo \"$f hat $n Zeilen\"\n"
        "done",
        "*.txt wird durch alle passenden Dateinamen ersetzt. Gibt es "
        "keine, bleibt „*.txt“ stehen, darum der Test mit -e. Schreib "
        "\"$f\" immer in Anführungszeichen, Dateinamen können "
        "Leerzeichen enthalten.",
        nullptr
    },
    {
        "while", nullptr,
        "#!/bin/bash\n"
        "zahl=1\n"
        "while [ $zahl -le 100 ]; do\n"
        "  echo $zahl\n"
        "  zahl=$((zahl * 2))\n"
        "done",
        "while wiederholt, solange die Bedingung wahr ist. Hier: 1, "
        "2, 4, 8, 16, 32, 64. while true; do ... done läuft endlos, "
        "bis du Strg+C drückst.",
        nullptr
    },
    {
        "until", nullptr,
        "#!/bin/bash\n"
        "ip=192.168.1.20\n"
        "until ping -c1 \"$ip\" &>/dev/null\n"
        "do\n"
        "  echo \"warte auf $ip ...\"\n"
        "  sleep 2\n"
        "done\n"
        "echo \"$ip ist erreichbar\"",
        "until ist das Gegenteil von while: Die Schleife läuft, BIS "
        "die Bedingung wahr ist. Als Bedingung geht jeder Befehl: "
        "Exit-Code 0 zählt als wahr. Hier wartet das Skript, bis ein "
        "Rechner im Netz antwortet.",
        nullptr
    },
    {
        "break und continue", nullptr,
        "#!/bin/bash\n"
        "for i in {1..10}; do\n"
        "  if (( i % 2 == 0 )); then\n"
        "    continue\n"
        "  fi\n"
        "  if (( i > 7 )); then\n"
        "    break\n"
        "  fi\n"
        "  echo $i\n"
        "done",
        "continue springt sofort zur nächsten Runde, break verlässt "
        "die Schleife ganz. Hier werden gerade Zahlen übersprungen, "
        "bei 9 ist Schluss. Ausgabe: 1 3 5 7 (untereinander).",
        nullptr
    },
    {
        "Funktionen", nullptr,
        "#!/bin/bash\n"
        "gruss() {\n"
        "  echo \"Hallo $1!\"\n"
        "}\n"
        "\n"
        "gruss Ana\n"
        "gruss Ben",
        "Eine Funktion ist ein Befehl, den du selbst baust. Sie muss "
        "vor dem Aufruf stehen. Aufgerufen wird sie wie ein Befehl, "
        "ohne Klammern. In der Funktion sind $1, $2 ... ihre eigenen "
        "Parameter.",
        nullptr
    },
    {
        "Rückgabewert", nullptr,
        "#!/bin/bash\n"
        "ist_gerade() {\n"
        "  (( $1 % 2 == 0 ))\n"
        "}\n"
        "doppelt() {\n"
        "  echo $(( $1 * 2 ))\n"
        "}\n"
        "ist_gerade 4 && echo \"gerade\"\n"
        "x=$(doppelt 21)\n"
        "echo \"x = $x\"",
        "return gibt nur einen Exit-Code (0 bis 255, 0 = Erfolg) "
        "zurück. Ohne return zählt der Code des letzten Befehls. "
        "Echte Ergebnisse gibt man mit echo aus und fängt sie mit $( "
        ") auf. Ausgabe hier: gerade, x = 42.",
        nullptr
    },
    {
        "Lokale Variablen", nullptr,
        "#!/bin/bash\n"
        "summe=0\n"
        "addiere() {\n"
        "  local schritt=5\n"
        "  summe=$((summe + schritt))\n"
        "}\n"
        "addiere\n"
        "addiere\n"
        "echo \"$summe\"            # 10\n"
        "echo \"${schritt:-leer}\"  # leer",
        "Variablen in Funktionen gelten sonst im ganzen Skript. local "
        "macht eine Variable nur in der Funktion sichtbar. So "
        "überschreibt eine Funktion nicht aus Versehen Variablen von "
        "außen.",
        nullptr
    },
    {
        "Arrays", nullptr,
        "#!/bin/bash\n"
        "farben=(rot gelb grün)\n"
        "echo ${farben[0]}      # rot\n"
        "echo ${#farben[@]}     # 3\n"
        "farben+=(blau)\n"
        "for f in \"${farben[@]}\"; do\n"
        "  echo \"- $f\"\n"
        "done",
        "Ein Array speichert mehrere Werte. Gezählt wird ab 0. "
        "${farben[@]} sind alle Werte, ${#farben[@]} ist die Anzahl. "
        "+= hängt hinten an.",
        nullptr
    },
    {
        "Texte bearbeiten", nullptr,
        "#!/bin/bash\n"
        "s=\"Banane\"\n"
        "echo ${#s}         # 6\n"
        "echo ${s:0:3}      # Ban\n"
        "echo ${s:3}        # ane\n"
        "echo ${s/an/AN}    # BANane\n"
        "echo ${s//an/AN}   # BANANe\n"
        "echo ${s^^}        # BANANE",
        "${#s} ist die Länge. ${s:start:länge} schneidet einen Teil "
        "heraus (gezählt ab 0). ${s/a/b} ersetzt das erste a durch b, "
        "${s//a/b} alle. ^^ macht große Buchstaben, ,, macht kleine.",
        nullptr
    },
    {
        "Dateinamen zerlegen", nullptr,
        "#!/bin/bash\n"
        "f=\"/home/pi/urlaub.jpg\"\n"
        "echo ${f##*/}    # urlaub.jpg\n"
        "echo ${f%/*}     # /home/pi\n"
        "name=${f##*/}\n"
        "echo ${name%.*}  # urlaub\n"
        "echo ${name##*.} # jpg",
        "# schneidet vorne ab, % hinten. Doppelt (## oder %%) "
        "schneidet so viel wie möglich, einfach so wenig wie möglich. "
        "Die Befehle basename und dirname können das auch.",
        nullptr
    },
    {
        "Exit-Code", nullptr,
        "#!/bin/bash\n"
        "ls /tmp > /dev/null\n"
        "echo \"Code: $?\"    # 0\n"
        "ls /gibtsnicht 2> /dev/null\n"
        "echo \"Code: $?\"    # 2\n"
        "if ! mkdir -p backup; then\n"
        "  echo \"Fehler!\" >&2\n"
        "  exit 1\n"
        "fi\n"
        "exit 0",
        "Jeder Befehl liefert einen Exit-Code: 0 = Erfolg, alles "
        "andere = Fehler. $? enthält den Code des letzten Befehls. "
        "exit beendet das Skript mit einem Code, den der Aufrufer "
        "prüfen kann.",
        nullptr
    },
    {
        "set -e und Co.", nullptr,
        "#!/bin/bash\n"
        "set -euo pipefail\n"
        "\n"
        "ordner=$1\n"
        "cd \"$ordner\"\n"
        "rm -f ./*.tmp\n"
        "echo \"aufgeräumt\"",
        "-e: Skript bricht beim ersten Fehler ab. Ohne -e würde hier "
        "rm im falschen Ordner löschen, wenn cd schiefgeht! -u: "
        "Fehler bei Variablen, die nicht gesetzt sind. pipefail: eine "
        "Pipe gilt als Fehler, wenn ein Teil davon fehlschlägt.",
        nullptr
    },
    {
        "Standardwerte", nullptr,
        "#!/bin/bash\n"
        "name=${1:-Gast}\n"
        "port=${PORT:-8080}\n"
        "echo \"Hallo $name, Port $port\"",
        "${1:-Gast}: der Wert von $1, aber „Gast“, wenn $1 leer ist. "
        "${x:=wert} speichert den Standardwert zusätzlich in x. "
        "${x:?Text} bricht mit dem Text als Fehler ab, wenn x leer "
        "ist. Ohne Parameter: Hallo Gast, Port 8080",
        nullptr
    },
    {
        "Here-Doc", nullptr,
        "#!/bin/bash\n"
        "name=\"Ana\"\n"
        "cat << EOF\n"
        "Hallo $name,\n"
        "du hast $(ls | wc -l) Dateien.\n"
        "EOF\n"
        "\n"
        "cat << 'EOF' > info.txt\n"
        "Hier bleibt $name stehen.\n"
        "EOF",
        "Ein Here-Doc gibt mehrere Zeilen Text an einen Befehl "
        "weiter, bis zur Zeile mit dem Endwort (hier EOF). Variablen "
        "werden eingesetzt. Steht das erste EOF in 'einfachen' "
        "Anführungszeichen, bleibt der Text genau so.",
        nullptr
    },
    {
        "Zeilenweise lesen", nullptr,
        "#!/bin/bash\n"
        "nr=0\n"
        "while IFS= read -r zeile; do\n"
        "  nr=$((nr + 1))\n"
        "  echo \"$nr: $zeile\"\n"
        "done < namen.txt",
        "read liest bei jeder Runde eine Zeile, die Datei kommt mit < "
        "hinter done herein. IFS= behält Leerzeichen am Zeilenanfang, "
        "-r lässt \\ in Ruhe. Am Dateiende liefert read einen Fehler "
        "und die Schleife endet.",
        nullptr
    },
    {
        "CSV-Datei lesen", nullptr,
        "#!/bin/bash\n"
        "# daten.csv: Ana,16,Bonn\n"
        "while IFS=, read -r name alt ort\n"
        "do\n"
        "  echo \"$name ($alt) aus $ort\"\n"
        "done < daten.csv",
        "IFS ist das Trennzeichen. Mit IFS=, zerlegt read jede Zeile "
        "an den Kommas und verteilt die Teile auf die Variablen. "
        "Ausgabe: Ana (16) aus Bonn",
        nullptr
    },
    {
        "Backup mit Datum", nullptr,
        "#!/bin/bash\n"
        "ziel=~/backup\n"
        "datum=$(date +%Y-%m-%d_%H%M)\n"
        "datei=\"$ziel/proj_$datum.tgz\"\n"
        "mkdir -p \"$ziel\"\n"
        "tar -czf \"$datei\" -C ~ projekte\n"
        "echo \"Gesichert: $datei\"\n"
        "# alte Backups (> 7 Tage) weg:\n"
        "find \"$ziel\" -name \"*.tgz\" \\\n"
        "  -mtime +7 -delete",
        "Das Datum im Namen macht jedes Backup einzigartig. -C ~ "
        "wechselt vorher in den Home-Ordner, so steht im Archiv nur "
        "projekte/. Ein \\ am Zeilenende verlängert die Zeile. Mit "
        "cron läuft das Skript z. B. jede Nacht.",
        nullptr
    },
    {
        "Log auswerten", nullptr,
        "#!/bin/bash\n"
        "log=${1:-zugriff.log}\n"
        "echo \"Zeilen: $(wc -l < \"$log\")\"\n"
        "n=$(grep -c \" 404 \" \"$log\")\n"
        "echo \"Nicht gefunden: $n\"\n"
        "echo \"Häufigste IPs:\"\n"
        "awk '{print $1}' \"$log\" |\n"
        "  sort | uniq -c | sort -rn |\n"
        "  head -n 3",
        "Typische Pipe zum Zählen: Spalte 1 (die IP) ausschneiden, "
        "sortieren, mit uniq -c zählen, nach Anzahl rückwärts "
        "sortieren, die ersten 3 zeigen. Endet eine Zeile mit |, geht "
        "der Befehl in der nächsten Zeile weiter.",
        nullptr
    },
    {
        "cron", nullptr,
        "# crontab -e öffnet die Liste\n"
        "# m  h  Tag Mon WoT Befehl\n"
        "30 2 * * * ~/backup.sh\n"
        "*/5 * * * * ~/temp.sh >> ~/t.log\n"
        "0 8 * * 1-5 ~/morgens.sh\n"
        "@reboot ~/start.sh",
        "cron startet Befehle zu festen Zeiten. Die 5 Felder: Minute, "
        "Stunde, Tag, Monat, Wochentag (0 und 7 = Sonntag). * heißt "
        "„jeder“, */5 „alle 5“. Oben: täglich 2:30, alle 5 Minuten, "
        "Mo-Fr um 8:00, nach jedem Start. crontab -l zeigt die Liste.",
        nullptr
    },
    {
        ".bashrc", nullptr,
        "# ~/.bashrc wird bei jedem\n"
        "# neuen Terminal gelesen:\n"
        "alias ll='ls -la'\n"
        "alias ..='cd ..'\n"
        "export EDITOR=nano\n"
        "\n"
        "# Änderung sofort laden:\n"
        "# source ~/.bashrc",
        "In ~/.bashrc stehen Einstellungen für jedes neue Terminal: "
        "Abkürzungen (alias), Variablen, eigene Funktionen. Nach "
        "einer Änderung neues Terminal öffnen oder source ~/.bashrc "
        "eingeben.",
        nullptr
    },
    {
        "Umgebungsvariablen", nullptr,
        "#!/bin/bash\n"
        "x=1\n"
        "export y=2\n"
        "bash -c 'echo \"x=$x y=$y\"'",
        "Normale Variablen gelten nur in der aktuellen Shell. export "
        "gibt eine Variable an alle Programme weiter, die von hier "
        "gestartet werden. Ausgabe: x= y=2. env zeigt alle "
        "Umgebungsvariablen.",
        nullptr
    },
    {
        "PATH erweitern", nullptr,
        "mkdir -p ~/bin\n"
        "mv tool.sh ~/bin/tool\n"
        "chmod +x ~/bin/tool\n"
        "# in ~/.bashrc eintragen:\n"
        "export PATH=\"$HOME/bin:$PATH\"\n"
        "# danach geht überall:\n"
        "tool",
        "Die Bash sucht Befehle nur in den Ordnern aus $PATH. Fügst "
        "du ~/bin vorne hinzu, kannst du deine Skripte ohne ./ und "
        "von jedem Ordner aus starten. Wichtig: :$PATH am Ende nicht "
        "vergessen, sonst fehlen alle anderen Befehle!",
        nullptr
    },
    {
        "Debuggen", nullptr,
        "#!/bin/bash\n"
        "# Aufruf: bash -x test.sh\n"
        "a=5\n"
        "b=$((a * 2))\n"
        "echo \"b ist $b\"",
        "bash -x zeigt jeden Befehl mit + davor an, bevor er läuft, "
        "mit eingesetzten Werten:\n"
        "+ a=5\n"
        "+ b=10\n"
        "+ echo 'b ist 10'\n"
        "b ist 10\n"
        "Nur einen Teil prüfen: set -x davor, set +x danach. Das "
        "Programm shellcheck findet viele Fehler schon vorher.",
        nullptr
    },
    {
        "Fehler nach stderr", nullptr,
        "#!/bin/bash\n"
        "fehler() {\n"
        "  echo \"FEHLER: $*\" >&2\n"
        "  exit 1\n"
        "}\n"
        "[ -f \"$1\" ] || fehler \"$1 fehlt\"\n"
        "echo \"$1 gefunden\"",
        ">&2 schreibt auf Kanal 2 (stderr) statt auf Kanal 1 "
        "(stdout). Leitest du die Ausgabe in eine Datei um (> "
        "out.txt), siehst du Fehler trotzdem im Terminal. Mit 2> "
        "fehler.log landen sie in einer eigenen Datei.",
        nullptr
    },
    {
        "trap", nullptr,
        "#!/bin/bash\n"
        "tmp=$(mktemp)\n"
        "trap 'rm -f \"$tmp\"' EXIT\n"
        "trap 'echo Abbruch; exit 1' INT\n"
        "\n"
        "echo \"Daten\" > \"$tmp\"\n"
        "sleep 1    # Strg+C testen\n"
        "echo \"fertig\"",
        "trap legt fest, was bei einem Signal passiert. EXIT läuft "
        "immer beim Ende, ideal zum Aufräumen. INT kommt bei Strg+C. "
        "mktemp legt eine leere temporäre Datei an und gibt ihren "
        "Namen aus.",
        nullptr
    },
    {
        "Pi: Temperatur", nullptr,
        "#!/bin/bash\n"
        "t=$(vcgencmd measure_temp)\n"
        "t=${t#temp=}      # 48.3'C\n"
        "t=${t%\\'C}        # 48.3\n"
        "echo \"CPU: $t °C\"\n"
        "if (( ${t%.*} >= 70 )); then\n"
        "  echo \"Zu heiß!\" >&2\n"
        "fi",
        "vcgencmd measure_temp gibt auf dem Raspberry Pi z. B. "
        "temp=48.3'C aus. Die Bash rechnet nur mit ganzen Zahlen, "
        "darum vergleicht ${t%.*} nur die 48. Ab etwa 80 °C bremst "
        "sich der Pi selbst. Ohne vcgencmd: cat "
        "/sys/class/thermal/thermal_zone0/temp (in tausendstel Grad).",
        nullptr
    },
    {
        "Zahlenraten", nullptr,
        "#!/bin/bash\n"
        "zahl=$((RANDOM % 10 + 1))\n"
        "while read -p \"Tipp? \" t; do\n"
        "  if (( t < zahl )); then\n"
        "    echo \"größer\"\n"
        "  elif (( t > zahl )); then\n"
        "    echo \"kleiner\"\n"
        "  else\n"
        "    echo \"Richtig!\"; break\n"
        "  fi\n"
        "done",
        "$RANDOM liefert jedes Mal eine Zufallszahl von 0 bis 32767. "
        "% 10 + 1 macht daraus 1 bis 10. Die Schleife liest Tipps, "
        "bis die Zahl stimmt (break) oder die Eingabe endet (Strg+D).",
        nullptr
    },
    {
        "Sicherheitsregeln", nullptr,
        "# Gefährlich:\n"
        "rm -rf $ordner/*\n"
        "# ordner leer? → rm -rf /*\n"
        "# Besser:\n"
        "rm -rf \"${ordner:?leer}\"/*\n"
        "# Erst testen:\n"
        "echo rm -rf \"$ordner\"/*",
        "Ist eine Variable leer, wird aus $ordner/* plötzlich /* und "
        "alles ist weg. Darum: Variablen immer in \"\", ${var:?} "
        "bricht bei leerer Variable ab, gefährliche Befehle erst mit "
        "echo testen, sudo nur wenn nötig, set -euo pipefail nutzen "
        "und Skripte aus dem Internet erst lesen, dann starten.",
        nullptr
    },
// INHALT-SKRIPTE-ENDE
};

static const Thema QUIZ[] =
{
// INHALT-QUIZ-ANFANG
    {
        "Was gibt das aus?", nullptr,
        "x=5\n"
        "echo \"x ist $x\"",
        nullptr,
        "Ausgabe:\n"
        "x ist 5\n"
        "\n"
        "In \"doppelten\" Anführungszeichen wird $x durch den Wert "
        "ersetzt."
    },
    {
        "Was gibt das aus?", nullptr,
        "name=\"Ana\"\n"
        "echo 'Hallo $name'\n"
        "echo \"Hallo $name\"",
        nullptr,
        "Ausgabe:\n"
        "Hallo $name\n"
        "Hallo Ana\n"
        "\n"
        "In 'einfachen' Anführungszeichen wird nichts ersetzt, in "
        "\"doppelten\" schon."
    },
    {
        "Was gibt das aus?", nullptr,
        "echo $((7 / 2)) $((7 % 2))",
        nullptr,
        "Ausgabe:\n"
        "3 1\n"
        "\n"
        "Die Bash rechnet nur mit ganzen Zahlen: 7 / 2 = 3 (Rest wird "
        "abgeschnitten), 7 % 2 ist der Rest 1."
    },
    {
        "Was gibt das aus?", nullptr,
        "a=3\n"
        "b=4\n"
        "echo $a+$b\n"
        "echo $((a + b))",
        nullptr,
        "Ausgabe:\n"
        "3+4\n"
        "7\n"
        "\n"
        "Ohne $(( )) ist + nur ein Zeichen im Text. Erst $(( )) "
        "rechnet."
    },
    {
        "Was gibt das aus?", nullptr,
        "echo $((2 + 3 * 4))\n"
        "echo $(((2 + 3) * 4))",
        nullptr,
        "Ausgabe:\n"
        "14\n"
        "20\n"
        "\n"
        "Auch in der Bash gilt Punkt vor Strich. Klammern werden "
        "zuerst gerechnet."
    },
    {
        "Was gibt das aus?", nullptr,
        "for i in {1..3}; do\n"
        "  echo \"Runde $i\"\n"
        "done",
        nullptr,
        "Ausgabe:\n"
        "Runde 1\n"
        "Runde 2\n"
        "Runde 3\n"
        "\n"
        "{1..3} ergibt 1 2 3, die Schleife läuft dreimal."
    },
    {
        "Was gibt das aus?", nullptr,
        "x=10\n"
        "if [ $x -gt 5 ]; then\n"
        "  echo \"groß\"\n"
        "else\n"
        "  echo \"klein\"\n"
        "fi",
        nullptr,
        "Ausgabe:\n"
        "groß\n"
        "\n"
        "-gt heißt „greater than“, also größer als. 10 > 5 ist wahr."
    },
    {
        "Was gibt das aus?", nullptr,
        "if [[ \"10\" < \"9\" ]]; then\n"
        "  echo \"ja\"\n"
        "else\n"
        "  echo \"nein\"\n"
        "fi",
        nullptr,
        "Ausgabe:\n"
        "ja\n"
        "\n"
        "< vergleicht in [[ ]] Texte, nicht Zahlen. Wie im Wörterbuch "
        "kommt „1“ vor „9“, also ist „10“ kleiner. Für Zahlen: -lt."
    },
    {
        "Was gibt das aus?", nullptr,
        "s=\"Hallo\"\n"
        "echo ${#s}",
        nullptr,
        "Ausgabe:\n"
        "5\n"
        "\n"
        "${#s} ist die Länge des Textes: 5 Zeichen."
    },
    {
        "Was gibt das aus?", nullptr,
        "s=\"Raspberry\"\n"
        "echo ${s:0:4}\n"
        "echo ${s:5}",
        nullptr,
        "Ausgabe:\n"
        "Rasp\n"
        "erry\n"
        "\n"
        "${s:0:4}: ab Stelle 0 vier Zeichen. ${s:5}: ab Stelle 5 bis "
        "zum Ende. Gezählt wird ab 0."
    },
    {
        "Was gibt das aus?", nullptr,
        "f=\"bild.jpg\"\n"
        "echo ${f/jpg/png}\n"
        "echo $f",
        nullptr,
        "Ausgabe:\n"
        "bild.png\n"
        "bild.jpg\n"
        "\n"
        "${f/jpg/png} gibt eine geänderte Kopie aus. Die Variable f "
        "selbst bleibt gleich."
    },
    {
        "Was gibt das aus?", nullptr,
        "f=\"foto.tar.gz\"\n"
        "echo ${f%.gz}\n"
        "echo ${f#*.}",
        nullptr,
        "Ausgabe:\n"
        "foto.tar\n"
        "tar.gz\n"
        "\n"
        "% schneidet hinten ab, # vorne. #*. entfernt alles bis zum "
        "ersten Punkt."
    },
    {
        "Was gibt das aus?", nullptr,
        "false\n"
        "echo $?\n"
        "true\n"
        "echo $?",
        nullptr,
        "Ausgabe:\n"
        "1\n"
        "0\n"
        "\n"
        "$? ist der Exit-Code des letzten Befehls. false liefert 1 "
        "(Fehler), true liefert 0 (Erfolg)."
    },
    {
        "Was gibt das aus?", nullptr,
        "true && echo A\n"
        "false && echo B\n"
        "false || echo C\n"
        "true || echo D",
        nullptr,
        "Ausgabe:\n"
        "A\n"
        "C\n"
        "\n"
        "&&: weiter nur bei Erfolg. ||: weiter nur bei Fehler. Darum "
        "kommen nur A und C."
    },
    {
        "Was gibt das aus?", nullptr,
        "z=(4 8 15)\n"
        "echo ${z[1]}\n"
        "echo ${#z[@]}\n"
        "z+=(16)\n"
        "echo ${z[@]}",
        nullptr,
        "Ausgabe:\n"
        "8\n"
        "3\n"
        "4 8 15 16\n"
        "\n"
        "Arrays zählen ab 0, also ist z[1] die 8. ${#z[@]} ist die "
        "Anzahl. += hängt hinten an."
    },
    {
        "Was gibt das aus?", nullptr,
        "f() {\n"
        "  echo \"in f: $1\"\n"
        "  return 3\n"
        "}\n"
        "f Hallo\n"
        "echo $?",
        nullptr,
        "Ausgabe:\n"
        "in f: Hallo\n"
        "3\n"
        "\n"
        "In der Funktion ist $1 ihr eigener Parameter. return setzt "
        "den Exit-Code, den $? danach zeigt."
    },
    {
        "Was gibt das aus?", nullptr,
        "x=1\n"
        "f() {\n"
        "  local x=2\n"
        "  echo $x\n"
        "}\n"
        "f\n"
        "echo $x",
        nullptr,
        "Ausgabe:\n"
        "2\n"
        "1\n"
        "\n"
        "local x gilt nur in der Funktion. Außen bleibt x=1."
    },
    {
        "Was gibt das aus?", nullptr,
        "x=1\n"
        "f() {\n"
        "  x=2\n"
        "}\n"
        "f\n"
        "echo $x",
        nullptr,
        "Ausgabe:\n"
        "2\n"
        "\n"
        "Ohne local ändert die Funktion die Variable im ganzen "
        "Skript."
    },
    {
        "Was gibt das aus?", nullptr,
        "set -- a b c\n"
        "echo $#\n"
        "echo $2",
        nullptr,
        "Ausgabe:\n"
        "3\n"
        "b\n"
        "\n"
        "set -- setzt die Parameter $1 $2 $3 auf a b c. $# ist die "
        "Anzahl."
    },
    {
        "Was gibt das aus?", nullptr,
        "name=\"\"\n"
        "echo \"Hallo ${name:-Gast}\"\n"
        "name=\"Ben\"\n"
        "echo \"Hallo ${name:-Gast}\"",
        nullptr,
        "Ausgabe:\n"
        "Hallo Gast\n"
        "Hallo Ben\n"
        "\n"
        "${name:-Gast} nimmt „Gast“ nur, wenn name leer oder nicht "
        "gesetzt ist."
    },
    {
        "Was gibt das aus?", nullptr,
        "i=3\n"
        "while [ $i -gt 0 ]; do\n"
        "  echo $i\n"
        "  i=$((i - 1))\n"
        "done\n"
        "echo \"Start!\"",
        nullptr,
        "Ausgabe:\n"
        "3\n"
        "2\n"
        "1\n"
        "Start!\n"
        "\n"
        "Die Schleife läuft, solange i größer als 0 ist: 3, 2, 1. "
        "Dann geht es nach done weiter."
    },
    {
        "Was gibt das aus?", nullptr,
        "n=1\n"
        "until [ $n -gt 8 ]; do\n"
        "  n=$((n * 2))\n"
        "done\n"
        "echo $n",
        nullptr,
        "Ausgabe:\n"
        "16\n"
        "\n"
        "n wird 2, 4, 8, 16. Erst bei 16 ist n > 8 und until hört "
        "auf."
    },
    {
        "Was gibt das aus?", nullptr,
        "for i in 1 2 3 4 5; do\n"
        "  [ $i -eq 2 ] && continue\n"
        "  [ $i -eq 4 ] && break\n"
        "  echo $i\n"
        "done",
        nullptr,
        "Ausgabe:\n"
        "1\n"
        "3\n"
        "\n"
        "Bei 2 springt continue zur nächsten Runde, bei 4 beendet "
        "break die Schleife."
    },
    {
        "Was gibt das aus?", nullptr,
        "tier=\"Katze\"\n"
        "case $tier in\n"
        "  Hund)  echo \"Wuff\" ;;\n"
        "  Katze) echo \"Miau\" ;;\n"
        "  *)     echo \"?\" ;;\n"
        "esac",
        nullptr,
        "Ausgabe:\n"
        "Miau\n"
        "\n"
        "case sucht das erste passende Muster: Katze."
    },
    {
        "Was gibt das aus?", nullptr,
        "x=\"a   b\"\n"
        "echo $x\n"
        "echo \"$x\"",
        nullptr,
        "Ausgabe:\n"
        "a b\n"
        "a   b\n"
        "\n"
        "Ohne Anführungszeichen zerlegt die Bash den Text in Wörter, "
        "die Leerzeichen dazwischen werden zu einem. Mit \"$x\" "
        "bleibt alles erhalten."
    },
    {
        "Was gibt das aus?", nullptr,
        "echo {1..5}\n"
        "echo {a,b}{1,2}",
        nullptr,
        "Ausgabe:\n"
        "1 2 3 4 5\n"
        "a1 a2 b1 b2\n"
        "\n"
        "Klammern erzeugen Listen: {1..5} zählt, {a,b}{1,2} "
        "kombiniert jedes mit jedem."
    },
    {
        "Was gibt das aus?", nullptr,
        "a=\"Bash\"\n"
        "a+=\"-Kurs\"\n"
        "echo $a",
        nullptr,
        "Ausgabe:\n"
        "Bash-Kurs\n"
        "\n"
        "+= hängt bei Texten hinten an."
    },
    {
        "Was gibt das aus?", nullptr,
        "printf \"10\\n9\\n100\\n\" | sort",
        nullptr,
        "Ausgabe:\n"
        "10\n"
        "100\n"
        "9\n"
        "\n"
        "sort sortiert ohne -n wie Text, Zeichen für Zeichen: „1“ "
        "kommt vor „9“. Mit sort -n käme 9 10 100."
    },
    {
        "Was gibt das aus?", nullptr,
        "echo \"Ana,16,Bonn\" | cut -d, -f2",
        nullptr,
        "Ausgabe:\n"
        "16\n"
        "\n"
        "cut -d, trennt an den Kommas, -f2 nimmt das 2. Feld."
    },
    {
        "Was gibt das aus?", nullptr,
        "echo \"Hallo\" | sed 's/l/L/g'\n"
        "echo \"Hallo\" | sed 's/l/L/'",
        nullptr,
        "Ausgabe:\n"
        "HaLLo\n"
        "HaLlo\n"
        "\n"
        "Mit g ersetzt sed jedes l. Ohne g nur das erste l in jeder "
        "Zeile."
    },
    {
        "Was gibt das aus?", nullptr,
        "echo \"Ana 16 Bonn\" |\n"
        "  awk '{print $3, $1}'",
        nullptr,
        "Ausgabe:\n"
        "Bonn Ana\n"
        "\n"
        "awk zerlegt jede Zeile an Leerzeichen. $1 ist das erste "
        "Wort, $3 das dritte. Das Komma setzt ein Leerzeichen "
        "dazwischen."
    },
    {
        "Was gibt das aus?", nullptr,
        "echo \"eins zwei drei\" | wc -w\n"
        "echo \"hallo\" | tr a-z A-Z",
        nullptr,
        "Ausgabe:\n"
        "3\n"
        "HALLO\n"
        "\n"
        "wc -w zählt die Wörter. tr ersetzt jeden Kleinbuchstaben "
        "durch den passenden Großbuchstaben."
    },
    {
        "Was gibt das aus?", nullptr,
        "x=5\n"
        "echo $((x++))\n"
        "echo $x\n"
        "echo $((++x))",
        nullptr,
        "Ausgabe:\n"
        "5\n"
        "6\n"
        "7\n"
        "\n"
        "x++ gibt erst den alten Wert (5) zurück und erhöht dann. ++x "
        "erhöht erst (auf 7) und gibt dann den neuen Wert zurück."
    },
// INHALT-QUIZ-ENDE
};


// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

static uint16_t befehle_reihenfolge[ANZAHL_VON(BEFEHLE)];
static uint8_t  befehle_gewusst[(ANZAHL_VON(BEFEHLE) + 7) / 8];

// Titel, Karten, Anzahl, Reihenfolge, Gewusst, Name im Flash,
// umkehrbar, Vorderseite als Code, dann Startwerte
static Stapel befehle_stapel = { "BEFEHLE", BEFEHLE, ANZAHL_VON(BEFEHLE),
                                 befehle_reihenfolge, befehle_gewusst, "g_bash",
                                 false, true, 0, false, false, false };

static Lernstapel skripte_stapel = { "SKRIPTE", ANZAHL_VON(SKRIPTE), nullptr,
                                     nullptr, 0, "Tippen für die Lösung", 0, SKRIPTE };
static Lernstapel quiz_stapel    = { "QUIZ", ANZAHL_VON(QUIZ), nullptr,
                                     nullptr, 0, "Tippen für die Lösung", 0, QUIZ };

static void back_to_bash(lv_event_t *event) { show_bash(); }

static void befehle_clicked(lv_event_t *event) { show_karten(befehle_stapel, back_to_bash); }
static void skripte_clicked(lv_event_t *event) { show_lernkarten(skripte_stapel, back_to_bash); }
static void quiz_clicked(lv_event_t *event)    { show_lernkarten(quiz_stapel, back_to_bash); }


// ------------------------------------------------------------
// Suchliste: Befehle, Skripte und Quiz
// ------------------------------------------------------------

static int  bef_anzahl() { return ANZAHL_VON(BEFEHLE); }
static void bef_text(int i, const char **a, const char **b) { *a = BEFEHLE[i].vorne; *b = BEFEHLE[i].hinten; }
static void bef_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(befehle_stapel, i, z); }

static int  skript_anzahl() { return ANZAHL_VON(SKRIPTE); }
static void skript_text(int i, const char **a, const char **b) { *a = SKRIPTE[i].titel; *b = "Skript"; }
static void skript_oeffnen(int i, lv_event_cb_t z)
{
    skripte_stapel.current = i;
    show_lernkarten(skripte_stapel, z);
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

static const ListenQuelle BASH_QUELLEN[] =
{
    { bef_anzahl,    bef_text,    bef_oeffnen },
    { skript_anzahl, skript_text, skript_oeffnen },
    { quiz_anzahl,   quiz_text,   quiz_oeffnen },
};

static Liste bash_liste = { "BASH", BASH_QUELLEN, ANZAHL_VON(BASH_QUELLEN),
                            back_to_bash, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(bash_liste); }


void show_bash()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("BASH");

    char text[3][32];
    snprintf(text[0], sizeof(text[0]), "BEFEHLE (%d)", ANZAHL_VON(BEFEHLE));
    snprintf(text[1], sizeof(text[1]), "SKRIPTE (%d)", ANZAHL_VON(SKRIPTE));
    snprintf(text[2], sizeof(text[2]), "QUIZ (%d)", ANZAHL_VON(QUIZ));

    const MenuEintrag eintraege[] =
    {
        { text[0], befehle_clicked },
        { text[1], skripte_clicked },
        { text[2], quiz_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void bash_fortschritt_zuruecksetzen()
{
    stapel_zuruecksetzen(befehle_stapel);
    skripte_stapel.current = 0;
    quiz_stapel.current    = 0;
}

void bash_gewusst_loeschen()
{
    stapel_gewusst_loeschen(befehle_stapel);
}

int bash_anzahl_gewusst()
{
    return stapel_anzahl_gewusst(befehle_stapel);
}

int anzahl_bash()
{
    return ANZAHL_VON(BEFEHLE) + ANZAHL_VON(SKRIPTE) + ANZAHL_VON(QUIZ);
}
