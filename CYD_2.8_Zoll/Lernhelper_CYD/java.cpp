// ============================================================
// JAVA
//
// Untermenü mit vier Einträgen, aufgebaut wie Python und Bash:
//
//   +--------------------------------+
//   | <            JAVA         [Q]  |
//   |   +------------------------+   |
//   |   |     BEFEHLE (127)      |   |
//   |   +------------------------+   |
//   |   |     THEMEN (33)        |   |
//   |   +------------------------+   |
//   |   |       QUIZ (32)        |   |
//   |   +------------------------+   |
//   |   |    MINECRAFT FORGE     |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// BEFEHLE: Karteikarten, vorne der Code, hinten was er tut
// THEMEN:  Lernkarten mit Beispielcode
// QUIZ:    Was gibt das aus? Antippen zeigt die Lösung.
// MINECRAFT FORGE: eigenes Untermenü zum Modding (Minecraft
//          1.20.1 mit Forge 47), dazu Begriffe und eine Seite
//          zu Minecraft 26.3 mit Forge 66 (und was NeoForge anders macht).
//
// Die Inhalte sind dieselben wie in der SD-Karten-Version
// (SD_Version/SD-Karte/08_java). Eine Code-Zeile sollte höchstens
// 32 Zeichen lang sein, sonst wird sie auf dem CYD umgebrochen.
// Neue Karten immer HINTEN anfügen: Gespeichert wird pro Karte
// nur ein Bit "gewusst", in der Reihenfolge der Liste.
// ============================================================

#include <stdio.h>
#include "screens.h"


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------
// Karte: { "vorne", "hinten" }
// Thema: Titel, Bild (keins), Code, Text, Lösung

// BEFEHLE (127)
// INHALT-BEFEHLE-ANFANG
static const Karte BEFEHLE[] =
{
    { "System.out.println(\"Hi\");",
      "gibt Text aus und springt danach in eine neue Zeile" },
    { "System.out.print(\"Hi\");",
      "gibt Text aus, ohne neue Zeile" },
    { "System.out.printf(\"%d\", x);",
      "formatierte Ausgabe: %d ganze Zahl, %.2f Kommazahl mit 2 "
      "Stellen, %s Text, %n neue Zeile" },
    { "// Kommentar",
      "einzeiliger Kommentar, Java ignoriert den Rest der Zeile" },
    { "/* ... */",
      "Kommentar über mehrere Zeilen" },
    { "/** ... */",
      "Javadoc-Kommentar: erklärt Klassen und Methoden, daraus "
      "wird die Dokumentation erzeugt" },
    { "int x = 5;",
      "ganze Zahl (32 Bit, ca. ±2,1 Milliarden)" },
    { "long n = 5L;",
      "große ganze Zahl (64 Bit), Zahlen mit L am Ende" },
    { "double d = 2.5;",
      "Kommazahl (64 Bit), der Standard für Kommazahlen" },
    { "float f = 2.5f;",
      "Kommazahl (32 Bit), braucht ein f am Ende" },
    { "boolean ok = true;",
      "Wahrheitswert: true oder false" },
    { "char c = 'A';",
      "ein einzelnes Zeichen, in einfachen Anführungszeichen" },
    { "byte b = 10;",
      "sehr kleine ganze Zahl (8 Bit, -128 bis 127)" },
    { "short s = 1000;",
      "kleine ganze Zahl (16 Bit)" },
    { "String s = \"Hallo\";",
      "Text (kein einfacher Datentyp, sondern ein Objekt), in "
      "doppelten Anführungszeichen" },
    { "var x = 5;",
      "der Compiler erkennt den Typ selbst (hier int), geht nur "
      "bei lokalen Variablen (ab Java 10)" },
    { "final int MAX = 10;",
      "Konstante: der Wert kann nicht mehr geändert werden" },
    { "(int) 3.9",
      "Typumwandlung (Cast): schneidet die Kommastellen ab, ergibt 3" },
    { "Integer.parseInt(\"42\")",
      "wandelt Text in eine ganze Zahl um" },
    { "Double.parseDouble(\"2.5\")",
      "wandelt Text in eine Kommazahl um" },
    { "String.valueOf(42)",
      "wandelt eine Zahl in Text um" },
    { "x++;",
      "erhöht x um 1 (wie x = x + 1)" },
    { "x += 3;",
      "erhöht x um 3 (wie x = x + 3)" },
    { "a % b",
      "Rest der Division, z. B. 7 % 3 ist 1" },
    { "7 / 2",
      "ganzzahlige Division bei zwei int: Ergebnis 3, nicht 3.5" },
    { "a == b",
      "Vergleich auf gleich. Bei Objekten (z. B. String) "
      "vergleicht == nur, ob es dasselbe Objekt ist!" },
    { "a != b",
      "Vergleich auf ungleich" },
    { "a && b",
      "UND: wahr, wenn beide wahr sind" },
    { "a || b",
      "ODER: wahr, wenn mindestens eins wahr ist" },
    { "!a",
      "NICHT: dreht true und false um" },
    { "x > 0 ? \"pos\" : \"neg\"",
      "Kurzform von if/else (ternärer Operator): Bedingung ? Wert "
      "wenn wahr : Wert wenn falsch" },
    { "if (x > 0) { ... }",
      "führt den Block nur aus, wenn die Bedingung wahr ist" },
    { "else if (x == 0) { ... }",
      "weitere Bedingung, wenn die vorherige falsch war" },
    { "else { ... }",
      "wird ausgeführt, wenn keine Bedingung davor wahr war" },
    { "switch (tag) { ... }",
      "wählt je nach Wert einen Fall (case). Ohne break läuft es "
      "in den nächsten Fall weiter" },
    { "case 1 -> \"Mo\";",
      "neuer switch-Ausdruck (ab Java 14): kein break nötig" },
    { "for (int i = 0; i < 5; i++)",
      "Zählschleife: Start; Bedingung; Schritt. Läuft hier mit i = "
      "0 bis 4" },
    { "for (String s : liste)",
      "for-each-Schleife: geht jedes Element der Liste oder des "
      "Arrays durch" },
    { "while (x < 10) { ... }",
      "wiederholt, solange die Bedingung wahr ist (prüft vorher)" },
    { "do { ... } while (x < 10);",
      "wiederholt, prüft aber erst danach: läuft mindestens einmal" },
    { "break;",
      "beendet die Schleife (oder den switch-Fall) sofort" },
    { "continue;",
      "springt zum nächsten Schleifendurchlauf" },
    { "return x;",
      "beendet die Methode und gibt x zurück" },
    { "int[] a = new int[5];",
      "Array mit 5 Plätzen für int, alle mit 0 gefüllt" },
    { "int[] a = {1, 2, 3};",
      "Array mit festen Werten anlegen" },
    { "a.length",
      "Anzahl der Elemente eines Arrays (ohne Klammern!)" },
    { "a[0]",
      "erstes Element eines Arrays (Zählung beginnt bei 0)" },
    { "s.length()",
      "Anzahl der Zeichen eines Strings (mit Klammern!)" },
    { "s.charAt(0)",
      "erstes Zeichen eines Strings" },
    { "s.equals(\"Hi\")",
      "vergleicht den Inhalt zweier Strings (richtig, statt ==)" },
    { "s.equalsIgnoreCase(\"hi\")",
      "vergleicht Strings ohne Groß/klein" },
    { "s.substring(0, 3)",
      "Teil des Strings von Stelle 0 bis vor Stelle 3" },
    { "s.indexOf(\"a\")",
      "Stelle, an der \"a\" zuerst vorkommt, -1 wenn nicht" },
    { "s.contains(\"ab\")",
      "true, wenn \"ab\" im String vorkommt" },
    { "s.toUpperCase()",
      "alles in Großbuchstaben (toLowerCase: klein)" },
    { "s.trim()",
      "entfernt Leerzeichen am Anfang und Ende" },
    { "s.split(\",\")",
      "zerlegt den String am Komma in ein String-Array" },
    { "s.replace(\"a\", \"b\")",
      "ersetzt jedes \"a\" durch \"b\" (neuer String)" },
    { "s.isEmpty()",
      "true, wenn der String leer ist (\"\")" },
    { "String.join(\"-\", liste)",
      "fügt Texte mit \"-\" dazwischen zusammen" },
    { "new StringBuilder()",
      "baut Text schnell Stück für Stück zusammen: sb.append(\"x\"), "
      "am Ende sb.toString()" },
    { "Math.max(a, b)",
      "größere der beiden Zahlen (Math.min: kleinere)" },
    { "Math.abs(x)",
      "Betrag (ohne Minus)" },
    { "Math.pow(2, 3)",
      "Potenz: 2 hoch 3 = 8.0 (immer double)" },
    { "Math.sqrt(16)",
      "Wurzel: 4.0" },
    { "Math.round(2.5)",
      "rundet kaufmännisch: 3" },
    { "Math.random()",
      "Zufallszahl von 0.0 bis unter 1.0" },
    { "new Random().nextInt(6)",
      "Zufallszahl 0 bis 5 (import java.util.Random)" },
    { "new Scanner(System.in)",
      "liest Eingaben von der Tastatur (import java.util.Scanner), "
      "z. B. sc.nextLine(), sc.nextInt()" },
    { "import java.util.*;",
      "holt alle Klassen aus dem Paket java.util (ArrayList, "
      "HashMap, Scanner ...)" },
    { "package de.ich.app;",
      "sagt, in welchem Paket (Ordner) die Klasse liegt. Steht "
      "ganz oben in der Datei" },
    { "public class Main { }",
      "eine Klasse. Der Name muss gleich dem Dateinamen sein "
      "(Main.java)" },
    { "public static void main(String[] args)",
      "Startpunkt jedes Java-Programms" },
    { "new Hund(\"Bello\")",
      "erzeugt ein neues Objekt der Klasse Hund (ruft den "
      "Konstruktor auf)" },
    { "this.name = name;",
      "this ist das eigene Objekt: Feld name bekommt den Wert des "
      "Parameters name" },
    { "public",
      "von überall sichtbar" },
    { "private",
      "nur innerhalb der eigenen Klasse sichtbar" },
    { "protected",
      "sichtbar in der Klasse, im gleichen Paket und in Unterklassen" },
    { "static",
      "gehört zur Klasse, nicht zu einem Objekt. Aufruf über den "
      "Klassennamen, z. B. Math.max()" },
    { "void",
      "die Methode gibt nichts zurück" },
    { "class Hund extends Tier",
      "Vererbung: Hund übernimmt alles von Tier und kann es erweitern" },
    { "super(name);",
      "ruft den Konstruktor der Oberklasse auf (muss die erste "
      "Zeile sein)" },
    { "@Override",
      "zeigt an, dass eine Methode der Oberklasse überschrieben "
      "wird. Der Compiler prüft, ob es sie wirklich gibt" },
    { "interface Fliegbar { }",
      "Schnittstelle: legt fest, welche Methoden eine Klasse haben muss" },
    { "class Vogel implements Fliegbar",
      "die Klasse erfüllt das Interface und muss dessen Methoden "
      "schreiben" },
    { "abstract class Tier",
      "abstrakte Klasse: davon kann man kein Objekt erzeugen, nur "
      "Unterklassen" },
    { "enum Farbe { ROT, GRUEN }",
      "Aufzählung fester Werte" },
    { "record Punkt(int x, int y) {}",
      "kurze Klasse nur für Daten (ab Java 16): Konstruktor, "
      "Getter, equals und toString kommen automatisch" },
    { "x instanceof Hund",
      "true, wenn x ein Hund ist (oder eine Unterklasse davon)" },
    { "new ArrayList<>()",
      "Liste, die mitwächst (import java.util.ArrayList)" },
    { "liste.add(\"x\")",
      "fügt am Ende der Liste ein Element an" },
    { "liste.get(0)",
      "holt das erste Element der Liste" },
    { "liste.size()",
      "Anzahl der Elemente in der Liste" },
    { "liste.remove(0)",
      "entfernt das Element an Stelle 0" },
    { "liste.contains(\"x\")",
      "true, wenn \"x\" in der Liste ist" },
    { "List.of(1, 2, 3)",
      "feste Liste, die man nicht mehr ändern kann" },
    { "new HashMap<>()",
      "Zuordnung Schlüssel → Wert (import java.util.HashMap)" },
    { "map.put(\"a\", 1)",
      "speichert den Wert 1 unter dem Schlüssel \"a\"" },
    { "map.get(\"a\")",
      "holt den Wert zum Schlüssel \"a\" (null, wenn es ihn nicht gibt)" },
    { "map.getOrDefault(\"a\", 0)",
      "Wert zum Schlüssel, oder 0, wenn es ihn nicht gibt" },
    { "map.containsKey(\"a\")",
      "true, wenn es den Schlüssel gibt" },
    { "new HashSet<>()",
      "Menge: jedes Element nur einmal, ohne Reihenfolge" },
    { "Collections.sort(liste)",
      "sortiert die Liste" },
    { "Arrays.toString(a)",
      "macht aus einem Array lesbaren Text, z. B. \"[1, 2, 3]\"" },
    { "Arrays.sort(a)",
      "sortiert ein Array" },
    { "x -> x * 2",
      "Lambda: eine kurze Funktion ohne Namen (x rein, x * 2 raus)" },
    { "liste.forEach(System.out::println)",
      "gibt jedes Element aus. :: ist eine Methodenreferenz" },
    { "liste.stream()",
      "Stream: Daten verarbeiten mit filter, map, sorted, collect ..." },
    { ".filter(x -> x > 0)",
      "lässt im Stream nur Elemente durch, für die die Bedingung "
      "wahr ist" },
    { ".map(x -> x * 2)",
      "wandelt im Stream jedes Element um" },
    { ".collect(Collectors.toList())",
      "sammelt das Ergebnis eines Streams in einer Liste (ab Java "
      "16 auch kurz .toList())" },
    { "try { ... } catch (Exception e)",
      "fängt Fehler (Exceptions) ab, damit das Programm nicht abstürzt" },
    { "finally { ... }",
      "wird nach try/catch immer ausgeführt, auch nach einem Fehler" },
    { "throw new IllegalArgumentException()",
      "löst selbst einen Fehler aus" },
    { "throws IOException",
      "steht an der Methode: sie kann diesen Fehler werfen, der "
      "Aufrufer muss sich darum kümmern" },
    { "e.printStackTrace();",
      "gibt den Fehler mit allen Zeilennummern aus" },
    { "null",
      "\"kein Objekt\". Ein Methodenaufruf auf null ergibt eine "
      "NullPointerException" },
    { "Optional.ofNullable(x)",
      "Hülle für einen Wert, der fehlen kann: isPresent(), orElse(...)" },
    { "Thread.sleep(1000);",
      "wartet 1000 ms = 1 Sekunde (wirft InterruptedException)" },
    { "new Thread(() -> {...}).start();",
      "startet Code in einem eigenen Thread (läuft parallel)" },
    { "Files.readAllLines(Path.of(\"a.txt\"))",
      "liest eine Textdatei als Liste von Zeilen (java.nio.file)" },
    { "Files.writeString(Path.of(\"a.txt\"), s)",
      "schreibt Text in eine Datei (ab Java 11)" },
    { "javac Main.java",
      "kompiliert den Quelltext zu Main.class (Bytecode)" },
    { "java Main",
      "startet das Programm in der JVM (Java Virtual Machine)" },
    { "java Main.java",
      "startet eine einzelne Datei direkt, ohne javac (ab Java 11)" },
    { "java -jar app.jar",
      "startet ein Programm, das als .jar-Datei verpackt ist" },
    { "java -version",
      "zeigt, welche Java-Version installiert ist" },
};
// INHALT-BEFEHLE-ENDE

// THEMEN (33)
// INHALT-THEMEN-ANFANG
static const Thema THEMEN[] =
{
    {
        "Was ist Java?", nullptr,
        nullptr,
        "Java ist eine Programmiersprache, die 1995 erschienen ist. "
        "Der Quelltext (.java) wird von javac in Bytecode (.class) "
        "übersetzt. Den führt die JVM (Java Virtual Machine) aus, "
        "deshalb läuft dasselbe Programm auf Windows, Linux und macOS.\n"
        "Java ist streng typisiert: Jede Variable hat einen festen "
        "Typ. Alles steckt in Klassen.\n"
        "Benutzt für: Android-Apps, Server, Minecraft (Java "
        "Edition), Werkzeuge wie IntelliJ.",
        nullptr
    },
    {
        "JDK, JRE, JVM", nullptr,
        nullptr,
        "JVM: führt Bytecode aus.\n"
        "JRE: JVM plus Standard-Bibliothek, nur zum Ausführen.\n"
        "JDK: JRE plus Werkzeuge zum Entwickeln (javac, jar, "
        "javadoc). Zum Programmieren braucht man das JDK.\n"
        "LTS-Versionen (lange unterstützt): 8, 11, 17, 21, 25. "
        "Minecraft 1.20.1 braucht Java 17, ab 1.20.5 Java 21.\n"
        "Gute Entwicklungsumgebungen: IntelliJ IDEA (Community ist "
        "kostenlos), Eclipse, VS Code mit Java-Erweiterung.",
        nullptr
    },
    {
        "Hallo Welt", nullptr,
        "public class Main {\n"
        "  public static void\n"
        "      main(String[] args) {\n"
        "    System.out.println(\n"
        "        \"Hallo Welt!\");\n"
        "  }\n"
        "}",
        "Die Datei muss Main.java heißen, genau wie die Klasse. main "
        "ist der Startpunkt. Jede Anweisung endet mit einem Semikolon ;\n"
        "Blöcke stehen in geschweiften Klammern { }.\n"
        "Starten: javac Main.java, dann java Main.",
        nullptr
    },
    {
        "Variablen und Typen", nullptr,
        "int alter = 16;\n"
        "double preis = 2.99;\n"
        "boolean fertig = false;\n"
        "char note = 'A';\n"
        "String name = \"Ana\";",
        "Einfache Typen (klein geschrieben): byte, short, int, long, "
        "float, double, boolean, char. Sie speichern den Wert direkt.\n"
        "String und alles andere sind Objekte (Klassen, groß "
        "geschrieben).\n"
        "Namen schreibt man in camelCase: meinAlter, anzahlPunkte.",
        nullptr
    },
    {
        "Rechnen", nullptr,
        "int a = 7, b = 2;\n"
        "System.out.println(a / b);\n"
        "System.out.println(a % b);\n"
        "System.out.println(\n"
        "    (double) a / b);",
        "Zwei int geteilt ergibt wieder int: die Kommastellen fallen "
        "weg.\n"
        "% ist der Rest.\n"
        "Wird eine Zahl vorher in double umgewandelt, rechnet Java "
        "mit Kommastellen.",
        "Ausgabe:\n"
        "3\n"
        "1\n"
        "3.5"
    },
    {
        "Eingabe", nullptr,
        "import java.util.Scanner;\n"
        "\n"
        "Scanner sc =\n"
        "    new Scanner(System.in);\n"
        "System.out.print(\"Name? \");\n"
        "String n = sc.nextLine();\n"
        "System.out.print(\"Alter? \");\n"
        "int a = sc.nextInt();",
        "Scanner liest von der Tastatur. nextLine() liest eine ganze "
        "Zeile, nextInt() eine Zahl.\n"
        "Achtung: Nach nextInt() bleibt der Zeilenumbruch übrig. Ein "
        "folgendes nextLine() liefert dann einen leeren Text. "
        "Dagegen hilft ein extra sc.nextLine().",
        nullptr
    },
    {
        "if und else", nullptr,
        "int p = 75;\n"
        "if (p >= 90) {\n"
        "  System.out.println(\"1\");\n"
        "} else if (p >= 50) {\n"
        "  System.out.println(\"ok\");\n"
        "} else {\n"
        "  System.out.println(\"5\");\n"
        "}",
        "Die Bedingung steht in runden Klammern und muss true oder "
        "false ergeben. Java prüft von oben nach unten, der erste "
        "passende Block wird ausgeführt.",
        "Ausgabe:\n"
        "ok"
    },
    {
        "switch", nullptr,
        "int tag = 3;\n"
        "String n = switch (tag) {\n"
        "  case 1 -> \"Montag\";\n"
        "  case 2 -> \"Dienstag\";\n"
        "  case 3 -> \"Mittwoch\";\n"
        "  default -> \"?\";\n"
        "};",
        "Der neue switch (ab Java 14) mit -> gibt direkt einen Wert "
        "zurück und braucht kein break.\n"
        "Beim alten switch mit case 1: muss jeder Fall mit break; "
        "enden, sonst läuft Java in den nächsten Fall weiter.\n"
        "default: alle anderen Werte.",
        nullptr
    },
    {
        "for-Schleife", nullptr,
        "for (int i = 1; i <= 3;\n"
        "     i++) {\n"
        "  System.out.println(i);\n"
        "}",
        "Drei Teile in der Klammer: Start (int i = 1), Bedingung (i "
        "<= 3), Schritt (i++).\n"
        "Die Schleife läuft, solange die Bedingung wahr ist.",
        "Ausgabe:\n"
        "1\n"
        "2\n"
        "3"
    },
    {
        "while-Schleife", nullptr,
        "int n = 1;\n"
        "while (n < 100) {\n"
        "  n = n * 2;\n"
        "}\n"
        "System.out.println(n);",
        "while wiederholt, solange die Bedingung wahr ist. Wie oft, "
        "steht vorher nicht fest.\n"
        "Vorsicht vor Endlosschleifen: Irgendwann muss die Bedingung "
        "falsch werden.",
        "Ausgabe:\n"
        "128"
    },
    {
        "Arrays", nullptr,
        "int[] z = {4, 8, 15};\n"
        "z[0] = 5;\n"
        "for (int x : z) {\n"
        "  System.out.println(x);\n"
        "}\n"
        "System.out.println(z.length);",
        "Ein Array hat eine feste Länge. Die Zählung beginnt bei 0.\n"
        "z[3] gäbe hier eine ArrayIndexOutOfBoundsException.\n"
        "Für Listen, die wachsen sollen, nimmt man ArrayList.",
        "Ausgabe:\n"
        "5\n"
        "8\n"
        "15\n"
        "3"
    },
    {
        "Strings", nullptr,
        "String s = \"Minecraft\";\n"
        "s.length();       // 9\n"
        "s.toUpperCase();\n"
        "s.substring(0, 4); // Mine\n"
        "s.contains(\"craft\");\n"
        "s.equals(\"minecraft\");",
        "Strings können nicht verändert werden: Jede Methode gibt "
        "einen neuen String zurück. s selbst bleibt gleich.\n"
        "Texte immer mit equals vergleichen, nicht mit ==.\n"
        "Mit + hängt man Texte zusammen: \"Level \" + 5.",
        "equals(\"minecraft\") ist false,\n"
        "weil M groß ist.\n"
        "equalsIgnoreCase wäre true."
    },
    {
        "Methoden", nullptr,
        "static int quadrat(int x) {\n"
        "  return x * x;\n"
        "}\n"
        "\n"
        "int q = quadrat(5);\n"
        "// q ist 25",
        "Eine Methode hat einen Rückgabetyp (int, void, String ...), "
        "einen Namen und Parameter in Klammern.\n"
        "return gibt das Ergebnis zurück.\n"
        "static: Man braucht kein Objekt, um sie aufzurufen.\n"
        "Mehrere Methoden mit gleichem Namen, aber anderen "
        "Parametern, sind erlaubt (Überladen).",
        nullptr
    },
    {
        "Klassen und Objekte", nullptr,
        "class Hund {\n"
        "  String name;\n"
        "  int alter;\n"
        "\n"
        "  void bellen() {\n"
        "    System.out.println(\n"
        "        name + \": Wuff\");\n"
        "  }\n"
        "}",
        "Eine Klasse ist der Bauplan, ein Objekt ist ein Ding nach "
        "diesem Bauplan.\n"
        "Felder (name, alter) speichern Daten, Methoden (bellen) "
        "sind Fähigkeiten.\n"
        "Hund h = new Hund(); erzeugt ein Objekt, h.name = \"Bello\"; "
        "setzt ein Feld, h.bellen(); ruft eine Methode auf.",
        nullptr
    },
    {
        "Konstruktor", nullptr,
        "class Hund {\n"
        "  private String name;\n"
        "\n"
        "  Hund(String name) {\n"
        "    this.name = name;\n"
        "  }\n"
        "\n"
        "  String getName() {\n"
        "    return name;\n"
        "  }\n"
        "}",
        "Der Konstruktor heißt wie die Klasse und hat keinen "
        "Rückgabetyp. Er läuft bei new Hund(\"Bello\").\n"
        "this.name ist das Feld, name allein der Parameter.\n"
        "Felder macht man meist private und gibt Zugriff über Getter "
        "und Setter (Kapselung).",
        nullptr
    },
    {
        "Vererbung", nullptr,
        "class Tier {\n"
        "  void laut() {\n"
        "    System.out.println(\"...\");\n"
        "  }\n"
        "}\n"
        "class Katze extends Tier {\n"
        "  @Override\n"
        "  void laut() {\n"
        "    System.out.println(\"Miau\");\n"
        "  }\n"
        "}",
        "Katze erbt alles von Tier und überschreibt laut().\n"
        "Java kennt nur eine Oberklasse pro Klasse. Ganz oben steht "
        "immer Object.\n"
        "Tier t = new Katze(); t.laut(); gibt \"Miau\" aus: "
        "Polymorphie. Welche Methode läuft, entscheidet das echte Objekt.",
        nullptr
    },
    {
        "Interfaces", nullptr,
        "interface Form {\n"
        "  double flaeche();\n"
        "}\n"
        "class Kreis implements Form {\n"
        "  double r = 2;\n"
        "  public double flaeche() {\n"
        "    return Math.PI * r * r;\n"
        "  }\n"
        "}",
        "Ein Interface ist ein Versprechen: Wer es implementiert, "
        "hat diese Methoden.\n"
        "Eine Klasse kann viele Interfaces implementieren, aber nur "
        "eine Klasse erben.\n"
        "Methoden im Interface sind automatisch public, deshalb muss "
        "auch die Umsetzung public sein.",
        nullptr
    },
    {
        "Sichtbarkeit", nullptr,
        nullptr,
        "public: überall sichtbar.\n"
        "protected: Paket und Unterklassen.\n"
        "(nichts): nur im selben Paket.\n"
        "private: nur in der eigenen Klasse.\n"
        "Faustregel: Felder private, Methoden so wenig sichtbar wie "
        "möglich. So kann man das Innere einer Klasse später ändern, "
        "ohne anderen Code kaputt zu machen.",
        nullptr
    },
    {
        "static und final", nullptr,
        "class Zaehler {\n"
        "  static int anzahl = 0;\n"
        "  static final int MAX = 10;\n"
        "\n"
        "  Zaehler() {\n"
        "    anzahl++;\n"
        "  }\n"
        "}",
        "static: gehört zur Klasse, alle Objekte teilen sich den "
        "Wert. Zugriff mit Zaehler.anzahl.\n"
        "final: kann nicht geändert werden. Konstanten schreibt man "
        "GROSS.\n"
        "static final zusammen ist eine echte Konstante. In Forge "
        "sieht man das ständig: public static final String MODID.",
        nullptr
    },
    {
        "ArrayList", nullptr,
        "import java.util.*;\n"
        "\n"
        "List<String> l =\n"
        "    new ArrayList<>();\n"
        "l.add(\"Erde\");\n"
        "l.add(\"Stein\");\n"
        "l.remove(\"Erde\");\n"
        "System.out.println(\n"
        "    l.size() + \" \" + l);",
        "ArrayList wächst automatisch. In spitzen Klammern steht, "
        "was hinein darf (Generics).\n"
        "Für Zahlen nimmt man die Hüllklassen: List<Integer>, nicht "
        "List<int>.",
        "Ausgabe:\n"
        "1 [Stein]"
    },
    {
        "HashMap", nullptr,
        "Map<String, Integer> m =\n"
        "    new HashMap<>();\n"
        "m.put(\"Diamant\", 3);\n"
        "m.put(\"Eisen\", 20);\n"
        "m.put(\"Diamant\", 4);\n"
        "System.out.println(\n"
        "    m.get(\"Diamant\"));",
        "Eine Map ordnet jedem Schlüssel einen Wert zu. Jeder "
        "Schlüssel kommt nur einmal vor: Ein neues put überschreibt "
        "den alten Wert.\n"
        "Durchlaufen: for (var e : m.entrySet()) mit e.getKey() und "
        "e.getValue().",
        "Ausgabe:\n"
        "4"
    },
    {
        "Generics", nullptr,
        "class Kiste<T> {\n"
        "  private T inhalt;\n"
        "  void rein(T x) {\n"
        "    inhalt = x;\n"
        "  }\n"
        "  T raus() {\n"
        "    return inhalt;\n"
        "  }\n"
        "}",
        "T ist ein Platzhalter für einen Typ. Kiste<String> nimmt "
        "nur Strings, Kiste<Integer> nur Zahlen.\n"
        "Der Compiler prüft das, Fehler fallen also schon beim "
        "Kompilieren auf.\n"
        "Forge benutzt das überall: DeferredRegister<Item>, "
        "RegistryObject<Block>.",
        nullptr
    },
    {
        "Exceptions", nullptr,
        "try {\n"
        "  int x =\n"
        "      Integer.parseInt(\"abc\");\n"
        "} catch (\n"
        "    NumberFormatException e) {\n"
        "  System.out.println(\n"
        "      \"keine Zahl\");\n"
        "} finally {\n"
        "  System.out.println(\"fertig\");\n"
        "}",
        "Ein Fehler im try-Block springt in den passenden "
        "catch-Block. finally läuft immer.\n"
        "Checked Exceptions (z. B. IOException) muss man fangen oder "
        "mit throws weitergeben, sonst kompiliert es nicht.\n"
        "Unchecked (RuntimeException, z. B. NullPointerException) "
        "muss man nicht.",
        "Ausgabe:\n"
        "keine Zahl\n"
        "fertig"
    },
    {
        "null", nullptr,
        "String s = null;\n"
        "if (s != null) {\n"
        "  System.out.println(\n"
        "      s.length());\n"
        "}",
        "null heißt: Die Variable zeigt auf kein Objekt.\n"
        "s.length() ohne die Prüfung gäbe eine NullPointerException, "
        "den häufigsten Fehler in Java.\n"
        "Einfache Typen (int, double ...) können nie null sein.",
        nullptr
    },
    {
        "enum", nullptr,
        "enum Erz {\n"
        "  KOHLE(1), EISEN(2),\n"
        "  DIAMANT(3);\n"
        "\n"
        "  final int stufe;\n"
        "  Erz(int s) { stufe = s; }\n"
        "}\n"
        "\n"
        "Erz e = Erz.DIAMANT;\n"
        "e.stufe; // 3",
        "Ein enum ist eine feste Liste von Werten. Sie können Felder "
        "und Methoden haben.\n"
        "Erz.values() gibt alle Werte, e.name() den Namen als Text.\n"
        "Vergleichen geht hier mit ==.",
        nullptr
    },
    {
        "record", nullptr,
        "record Pos(int x, int y) {}\n"
        "\n"
        "Pos p = new Pos(3, 4);\n"
        "System.out.println(p.x());\n"
        "System.out.println(p);",
        "Ein record (ab Java 16) ist eine kurze Klasse für "
        "unveränderliche Daten. Konstruktor, Getter x() und y(), "
        "equals, hashCode und toString entstehen automatisch.",
        "Ausgabe:\n"
        "3\n"
        "Pos[x=3, y=4]"
    },
    {
        "Lambdas", nullptr,
        "List<Integer> z =\n"
        "    List.of(5, 2, 8);\n"
        "z.forEach(x ->\n"
        "    System.out.println(x * 2));\n"
        "\n"
        "Runnable r = () ->\n"
        "    System.out.println(\"Hi\");\n"
        "r.run();",
        "Eine Lambda ist eine Funktion ohne Namen: Parameter -> "
        "Ergebnis.\n"
        "Sie geht überall, wo ein Interface mit genau einer Methode "
        "erwartet wird (Runnable, Supplier, Consumer ...).\n"
        "In Forge: ITEMS.register(\"x\", () -> new Item(...)). Das () "
        "-> ... ist ein Supplier.",
        nullptr
    },
    {
        "Streams", nullptr,
        "List<Integer> z =\n"
        "    List.of(1, 2, 3, 4, 5);\n"
        "int s = z.stream()\n"
        "    .filter(x -> x % 2 == 1)\n"
        "    .mapToInt(x -> x * x)\n"
        "    .sum();\n"
        "System.out.println(s);",
        "Ein Stream verarbeitet Daten Schritt für Schritt: filter "
        "(aussieben), map (umwandeln), sorted, dann am Ende ein "
        "Ergebnis (sum, count, toList ...).\n"
        "Die ursprüngliche Liste bleibt unverändert.",
        "Ausgabe:\n"
        "35\n"
        "(1 + 9 + 25)"
    },
    {
        "Pakete und import", nullptr,
        "package de.ana.spiel;\n"
        "\n"
        "import java.util.List;\n"
        "import java.util.ArrayList;\n"
        "\n"
        "public class Spiel { }",
        "package sagt, in welchem Ordner die Datei liegt: "
        "src/main/java/de/ana/spiel/Spiel.java.\n"
        "Paketnamen schreibt man klein, meist als umgedrehte Domain.\n"
        "import holt Klassen aus anderen Paketen. java.lang (String, "
        "Math, System) ist immer schon da.",
        nullptr
    },
    {
        "Gradle und Maven", nullptr,
        nullptr,
        "Größere Java-Projekte baut man nicht von Hand mit javac, "
        "sondern mit einem Build-Werkzeug:\n"
        "Gradle (build.gradle) oder Maven (pom.xml).\n"
        "Sie laden Bibliotheken (Abhängigkeiten) herunter, "
        "kompilieren, testen und packen alles in eine .jar.\n"
        "Ordner: src/main/java (Code), src/main/resources (Bilder, "
        "JSON ...), src/test/java (Tests).\n"
        "./gradlew build baut das Projekt. gradlew ist ein Skript im "
        "Projekt, das die richtige Gradle-Version selbst holt.\n"
        "Forge-Mods werden mit Gradle gebaut.",
        nullptr
    },
    {
        "Annotationen", nullptr,
        "@Override\n"
        "public String toString() {\n"
        "  return \"Hund\";\n"
        "}\n"
        "\n"
        "@Deprecated\n"
        "void alt() { }",
        "Annotationen beginnen mit @ und geben dem Compiler oder "
        "einem Framework zusätzliche Infos.\n"
        "@Override: prüft, dass wirklich eine Methode überschrieben "
        "wird.\n"
        "@Deprecated: veraltet, bitte nicht mehr benutzen.\n"
        "Forge nutzt eigene: @Mod, @SubscribeEvent, "
        "@Mod.EventBusSubscriber.",
        nullptr
    },
    {
        "Threads", nullptr,
        "Thread t = new Thread(() -> {\n"
        "  System.out.println(\"neben\");\n"
        "});\n"
        "t.start();\n"
        "t.join();",
        "Ein Thread führt Code parallel aus. join() wartet, bis er "
        "fertig ist.\n"
        "Greifen zwei Threads gleichzeitig auf dieselben Daten zu, "
        "kann es Fehler geben. Dagegen helfen synchronized oder "
        "Klassen aus java.util.concurrent.\n"
        "In Minecraft laufen Server und Client in eigenen Threads. "
        "Spielwelt nur im richtigen Thread ändern!",
        nullptr
    },
    {
        "Dateien", nullptr,
        "import java.nio.file.*;\n"
        "\n"
        "Path p = Path.of(\"a.txt\");\n"
        "Files.writeString(p, \"Hi\");\n"
        "String s =\n"
        "    Files.readString(p);",
        "Files und Path (java.nio.file) lesen und schreiben Dateien "
        "in einer Zeile.\n"
        "Beide können IOException werfen: try/catch oder throws.\n"
        "Für große Dateien liest man Zeile für Zeile mit "
        "Files.newBufferedReader.",
        nullptr
    },
};
// INHALT-THEMEN-ENDE

// QUIZ (32)
// INHALT-QUIZ-ANFANG
static const Thema QUIZ[] =
{
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(3 + 4 * 2);",
        nullptr,
        "Ausgabe:\n"
        "11\n"
        "\n"
        "Punkt vor Strich: erst 4 * 2 = 8."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(7 / 2);",
        nullptr,
        "Ausgabe:\n"
        "3\n"
        "\n"
        "7 und 2 sind int: ganzzahlige\n"
        "Division, Rest fällt weg."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(7 / 2.0);",
        nullptr,
        "Ausgabe:\n"
        "3.5\n"
        "\n"
        "2.0 ist double, also wird mit\n"
        "Kommastellen gerechnet."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(17 % 5);",
        nullptr,
        "Ausgabe:\n"
        "2\n"
        "\n"
        "17 = 3 * 5 + 2, der Rest ist 2."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(\"1\" + 2 + 3);",
        nullptr,
        "Ausgabe:\n"
        "123\n"
        "\n"
        "Von links nach rechts: \"1\" + 2\n"
        "ist Text \"12\", dann \"123\"."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(1 + 2 + \"3\");",
        nullptr,
        "Ausgabe:\n"
        "33\n"
        "\n"
        "Erst 1 + 2 = 3 (Zahlen),\n"
        "dann 3 + \"3\" = \"33\" (Text)."
    },
    {
        "Was gibt das aus?", nullptr,
        "int x = 5;\n"
        "x++;\n"
        "x *= 2;\n"
        "System.out.println(x);",
        nullptr,
        "Ausgabe:\n"
        "12\n"
        "\n"
        "5 + 1 = 6, dann 6 * 2 = 12."
    },
    {
        "Was gibt das aus?", nullptr,
        "int i = 5;\n"
        "int j = i++;\n"
        "System.out.println(i + \" \" + j);",
        nullptr,
        "Ausgabe:\n"
        "6 5\n"
        "\n"
        "i++ gibt erst den alten Wert (5)\n"
        "an j, dann wird i erhöht.\n"
        "Mit ++i bekäme j schon 6."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println((int) 9.99);",
        nullptr,
        "Ausgabe:\n"
        "9\n"
        "\n"
        "Der Cast schneidet ab,\n"
        "er rundet nicht."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(\n"
        "    10 > 3 && 2 > 5);",
        nullptr,
        "Ausgabe:\n"
        "false\n"
        "\n"
        "&& braucht beide Seiten wahr,\n"
        "2 > 5 ist falsch."
    },
    {
        "Was gibt das aus?", nullptr,
        "for (int i = 0; i < 3; i++)\n"
        "  System.out.print(i);",
        nullptr,
        "Ausgabe:\n"
        "012\n"
        "\n"
        "print ohne ln: alles in\n"
        "einer Zeile."
    },
    {
        "Was gibt das aus?", nullptr,
        "int s = 0;\n"
        "for (int i = 1; i <= 4; i++)\n"
        "  s += i;\n"
        "System.out.println(s);",
        nullptr,
        "Ausgabe:\n"
        "10\n"
        "\n"
        "1 + 2 + 3 + 4 = 10"
    },
    {
        "Was gibt das aus?", nullptr,
        "int n = 10;\n"
        "while (n > 0) n -= 3;\n"
        "System.out.println(n);",
        nullptr,
        "Ausgabe:\n"
        "-2\n"
        "\n"
        "10, 7, 4, 1, -2: erst bei -2\n"
        "ist n > 0 falsch."
    },
    {
        "Was gibt das aus?", nullptr,
        "int[] a = {3, 6, 9};\n"
        "System.out.println(a[1]);",
        nullptr,
        "Ausgabe:\n"
        "6\n"
        "\n"
        "Die Zählung beginnt bei 0."
    },
    {
        "Was passiert?", nullptr,
        "int[] a = {3, 6, 9};\n"
        "System.out.println(a[3]);",
        nullptr,
        "Fehler beim Ausführen:\n"
        "ArrayIndexOutOfBoundsException\n"
        "\n"
        "Erlaubt sind nur 0 bis 2."
    },
    {
        "Was gibt das aus?", nullptr,
        "String s = \"Java\";\n"
        "s.toUpperCase();\n"
        "System.out.println(s);",
        nullptr,
        "Ausgabe:\n"
        "Java\n"
        "\n"
        "Strings ändern sich nicht.\n"
        "Richtig wäre:\n"
        "s = s.toUpperCase();"
    },
    {
        "Was gibt das aus?", nullptr,
        "String a = \"Hallo\";\n"
        "String b = new String(\"Hallo\");\n"
        "System.out.println(a == b);\n"
        "System.out.println(a.equals(b));",
        nullptr,
        "Ausgabe:\n"
        "false\n"
        "true\n"
        "\n"
        "== prüft, ob es dasselbe Objekt\n"
        "ist. equals vergleicht den Text."
    },
    {
        "Was gibt das aus?", nullptr,
        "String s = \"Minecraft\";\n"
        "System.out.println(\n"
        "    s.substring(4));",
        nullptr,
        "Ausgabe:\n"
        "craft\n"
        "\n"
        "Ab Stelle 4 bis zum Ende\n"
        "(M=0, i=1, n=2, e=3, c=4)."
    },
    {
        "Was gibt das aus?", nullptr,
        "String[] t =\n"
        "    \"a,b,,c\".split(\",\");\n"
        "System.out.println(t.length);",
        nullptr,
        "Ausgabe:\n"
        "4\n"
        "\n"
        "\"a\", \"b\", \"\" und \"c\"."
    },
    {
        "Was gibt das aus?", nullptr,
        "int x = 4;\n"
        "String s = x % 2 == 0\n"
        "    ? \"gerade\" : \"ungerade\";\n"
        "System.out.println(s);",
        nullptr,
        "Ausgabe:\n"
        "gerade"
    },
    {
        "Was gibt das aus?", nullptr,
        "switch (2) {\n"
        "  case 1: System.out.print(\"A\");\n"
        "  case 2: System.out.print(\"B\");\n"
        "  case 3: System.out.print(\"C\");\n"
        "}",
        nullptr,
        "Ausgabe:\n"
        "BC\n"
        "\n"
        "Ohne break läuft der alte\n"
        "switch in den nächsten Fall\n"
        "weiter (fall-through)."
    },
    {
        "Was gibt das aus?", nullptr,
        "List<Integer> l =\n"
        "    new ArrayList<>(\n"
        "        List.of(1, 2, 3));\n"
        "l.remove(1);\n"
        "System.out.println(l);",
        nullptr,
        "Ausgabe:\n"
        "[1, 3]\n"
        "\n"
        "remove(1) mit int entfernt die\n"
        "STELLE 1, nicht die Zahl 1.\n"
        "Die Zahl: remove(Integer.valueOf(1))"
    },
    {
        "Was gibt das aus?", nullptr,
        "Map<String, Integer> m =\n"
        "    new HashMap<>();\n"
        "m.put(\"a\", 1);\n"
        "m.put(\"a\", 2);\n"
        "System.out.println(m.size());",
        nullptr,
        "Ausgabe:\n"
        "1\n"
        "\n"
        "Gleicher Schlüssel: der Wert\n"
        "wird überschrieben."
    },
    {
        "Was gibt das aus?", nullptr,
        "static void f(int x) { x = 9; }\n"
        "\n"
        "int a = 1;\n"
        "f(a);\n"
        "System.out.println(a);",
        nullptr,
        "Ausgabe:\n"
        "1\n"
        "\n"
        "Java übergibt eine Kopie des\n"
        "Wertes. f ändert nur seine\n"
        "eigene Kopie."
    },
    {
        "Was gibt das aus?", nullptr,
        "static void f(int[] a) {\n"
        "  a[0] = 9;\n"
        "}\n"
        "\n"
        "int[] z = {1, 2};\n"
        "f(z);\n"
        "System.out.println(z[0]);",
        nullptr,
        "Ausgabe:\n"
        "9\n"
        "\n"
        "Kopiert wird nur der Verweis.\n"
        "Beide zeigen auf dasselbe\n"
        "Array."
    },
    {
        "Was gibt das aus?", nullptr,
        "class A { String n() {\n"
        "  return \"A\"; } }\n"
        "class B extends A { String n() {\n"
        "  return \"B\"; } }\n"
        "\n"
        "A x = new B();\n"
        "System.out.println(x.n());",
        nullptr,
        "Ausgabe:\n"
        "B\n"
        "\n"
        "Das echte Objekt ist ein B,\n"
        "also läuft die Methode von B\n"
        "(Polymorphie)."
    },
    {
        "Was gibt das aus?", nullptr,
        "try {\n"
        "  System.out.print(\"1\");\n"
        "  int x = 5 / 0;\n"
        "  System.out.print(\"2\");\n"
        "} catch (\n"
        "    ArithmeticException e) {\n"
        "  System.out.print(\"3\");\n"
        "} finally {\n"
        "  System.out.print(\"4\");\n"
        "}",
        nullptr,
        "Ausgabe:\n"
        "134\n"
        "\n"
        "5 / 0 wirft einen Fehler,\n"
        "\"2\" wird übersprungen.\n"
        "finally läuft immer."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(\n"
        "  List.of(3, 1, 2).stream()\n"
        "    .sorted()\n"
        "    .map(x -> x * 10)\n"
        "    .toList());",
        nullptr,
        "Ausgabe:\n"
        "[10, 20, 30]"
    },
    {
        "Was gibt das aus?", nullptr,
        "int m = Math.min(8, 5);\n"
        "System.out.println(\n"
        "    Math.max(3, m));",
        nullptr,
        "Ausgabe:\n"
        "5\n"
        "\n"
        "min(8, 5) = 5, dann\n"
        "max(3, 5) = 5."
    },
    {
        "Was gibt das aus?", nullptr,
        "System.out.println(\n"
        "    0.1 + 0.2 == 0.3);",
        nullptr,
        "Ausgabe:\n"
        "false\n"
        "\n"
        "Kommazahlen sind im Computer\n"
        "nicht ganz genau:\n"
        "0.1 + 0.2 = 0.30000000000000004"
    },
    {
        "Was gibt das aus?", nullptr,
        "int m = Integer.MAX_VALUE;\n"
        "System.out.println(m + 1);",
        nullptr,
        "Ausgabe:\n"
        "-2147483648\n"
        "\n"
        "Überlauf: int springt vom\n"
        "größten Wert auf den kleinsten."
    },
    {
        "Was gibt das aus?", nullptr,
        "String s = null;\n"
        "System.out.println(s + \"!\");",
        nullptr,
        "Ausgabe:\n"
        "null!\n"
        "\n"
        "Beim Zusammenhängen wird null\n"
        "zu Text. s.length() dagegen\n"
        "gäbe eine NullPointerException."
    },
};
// INHALT-QUIZ-ENDE

// EINRICHTEN (13)
// INHALT-FORGE_EINRICHTEN-ANFANG
static const Thema FORGE_EINRICHTEN[] =
{
    {
        "Was ist Forge?", nullptr,
        nullptr,
        "Forge ist ein Mod-Loader: ein Zusatz für Minecraft Java "
        "Edition, der Mods lädt. Eine Mod ist eine .jar-Datei, die "
        "neue Items, Blöcke, Mobs oder Regeln ins Spiel bringt.\n"
        "Forge bietet dafür eine Schnittstelle (API): Registrieren, "
        "Events, Netzwerk, Konfiguration.\n"
        "Andere Loader: NeoForge (Abspaltung von Forge, seit 1.20.2, "
        "heute bei vielen neuen Mods für 1.21 der Standard) und "
        "Fabric (leicht, schnell aktualisiert). Mods laufen nur mit "
        "dem Loader, für den sie gebaut sind.",
        nullptr
    },
    {
        "Welche Version?", nullptr,
        nullptr,
        "Minecraft, Forge und Java müssen zusammenpassen:\n"
        "1.20.1: Forge 47.x, Java 17 (sehr viele Mods und Anleitungen)\n"
        "1.21.x: Forge 51 und neuer oder NeoForge, Java 21\n"
        "26.x (ab 2026, z. B. 26.3): meist NeoForge, Java 25. Was "
        "sich dafür ändert, steht unter MINECRAFT 26.3.\n"
        "Die Karten hier gelten für 1.20.1. Fang mit EINER Version "
        "an und such Anleitungen genau dafür. Die API ändert sich "
        "oft zwischen Versionen, Code von 1.12 oder 1.16 läuft heute "
        "nicht mehr.",
        nullptr
    },
    {
        "Was du brauchst", nullptr,
        nullptr,
        "1. JDK 17 (z. B. Eclipse Temurin 17). Nicht nur ein JRE!\n"
        "2. IntelliJ IDEA Community (kostenlos) mit der Erweiterung "
        "\"Minecraft Development\".\n"
        "3. Das MDK (Mod Development Kit) von "
        "files.minecraftforge.net: bei 1.20.1 die gewünschte "
        "Forge-Version, dann \"Mdk\" herunterladen.\n"
        "4. Etwas Geduld: Beim ersten Start lädt Gradle Minecraft "
        "und viele Bibliotheken herunter (einige 100 MB).",
        nullptr
    },
    {
        "MDK einrichten", nullptr,
        nullptr,
        "1. MDK-Zip in einen eigenen Ordner entpacken, z. B. "
        "C:\\Mods\\rubin\n"
        "2. In IntelliJ: File → Open → die Datei build.gradle wählen "
        "→ \"Open as Project\".\n"
        "3. Warten, bis Gradle fertig ist (unten rechts der "
        "Fortschritt).\n"
        "4. Im Gradle-Fenster (rechts): Tasks → forgegradle runs → "
        "genIntellijRuns ausführen.\n"
        "5. Oben bei den Startkonfigurationen \"runClient\" wählen und "
        "starten.\n"
        "Es öffnet sich Minecraft mit deiner Mod. Die Beispiel-Mod "
        "(examplemod) ist schon drin.",
        nullptr
    },
    {
        "Ordner im Projekt", nullptr,
        "build.gradle\n"
        "gradle.properties\n"
        "src/main/java/de/ana/rubin/\n"
        "  Rubin.java\n"
        "src/main/resources/\n"
        "  META-INF/mods.toml\n"
        "  assets/rubin/\n"
        "    textures/ models/ lang/\n"
        "  data/rubin/\n"
        "    recipes/ loot_tables/\n"
        "run/  (Spielordner zum Test)",
        "java: der Code.\n"
        "assets: alles für den Client (Bilder, Modelle, Texte, "
        "Sounds), wie ein Resource Pack.\n"
        "data: Spielregeln (Rezepte, Loot, Tags), wie ein Data Pack.\n"
        "Der Ordner unter assets und data heißt genau wie die Mod-ID.",
        nullptr
    },
    {
        "gradle.properties", nullptr,
        "minecraft_version=1.20.1\n"
        "forge_version=47.4.0\n"
        "mod_id=rubin\n"
        "mod_name=Rubin Mod\n"
        "mod_version=1.0.0\n"
        "mod_group_id=de.ana.rubin\n"
        "mod_authors=Ana\n"
        "mapping_channel=official",
        "In dieser Datei stehen die wichtigsten Angaben. Gradle "
        "setzt sie automatisch in mods.toml und den Dateinamen ein.\n"
        "Nach einer Änderung im Gradle-Fenster auf \"Reload\" "
        "(Pfeilkreis) klicken.\n"
        "Die Forge-Version im MDK nicht von Hand auf eine andere "
        "Minecraft-Version ändern, lieber das passende MDK holen.",
        nullptr
    },
    {
        "Die Mod-ID", nullptr,
        nullptr,
        "Die Mod-ID ist der eindeutige Name deiner Mod, z. B. rubin.\n"
        "Regeln: nur Kleinbuchstaben, Ziffern und _, 2 bis 64 "
        "Zeichen, mit einem Buchstaben beginnen.\n"
        "Sie muss überall gleich sein:\n"
        "- gradle.properties (mod_id)\n"
        "- @Mod(\"rubin\") bzw. MODID in der Hauptklasse\n"
        "- Ordner assets/rubin und data/rubin\n"
        "Wenn du die Beispiel-Mod umbenennst, alle \"examplemod\" "
        "ersetzen. Ein Tippfehler führt zu fehlenden Texturen oder "
        "dazu, dass die Mod gar nicht lädt.",
        nullptr
    },
    {
        "Gradle-Aufgaben", nullptr,
        "gradlew runClient\n"
        "gradlew runServer\n"
        "gradlew runData\n"
        "gradlew build",
        "runClient: Minecraft mit deiner Mod starten.\n"
        "runServer: einen Test-Server starten (vorher im Ordner run "
        "die eula.txt auf true setzen).\n"
        "runData: Datengeneratoren laufen lassen (erzeugt JSON-Dateien).\n"
        "build: fertige Mod bauen. Sie liegt dann in "
        "build/libs/rubin-1.0.0.jar.\n"
        "Unter Windows: gradlew.bat, in IntelliJ einfach im "
        "Gradle-Fenster doppelklicken.",
        nullptr
    },
    {
        "Im Spiel testen", nullptr,
        nullptr,
        "Nach runClient eine Welt im Kreativmodus mit Cheats erstellen.\n"
        "- Mods-Knopf im Hauptmenü: Ist deine Mod in der Liste?\n"
        "- Items holen: /give @p rubin:rubin\n"
        "- F3 zeigt Koordinaten und den Block, auf den du schaust.\n"
        "- F3 + T lädt Texturen und Modelle neu, ohne Neustart.\n"
        "Code-Änderungen brauchen meist einen Neustart. Startest du "
        "im Debug-Modus (Käfer-Symbol), kann IntelliJ kleine "
        "Änderungen in Methoden auch ohne Neustart übernehmen (Build "
        "→ Build Project).",
        nullptr
    },
    {
        "Mod verteilen", nullptr,
        nullptr,
        "1. gradlew build ausführen.\n"
        "2. Die Datei build/libs/rubin-1.0.0.jar nehmen. (Nicht die "
        "mit -sources oder -slim.)\n"
        "3. Beim Spieler: Forge-Installer für dieselbe "
        "Minecraft-Version installieren, im Launcher das "
        "Forge-Profil starten.\n"
        "4. Die .jar in den Ordner .minecraft/mods legen.\n"
        "Auf einem Server kommt die Mod in dessen mods-Ordner. Mods "
        "mit neuen Items oder Blöcken müssen auf Server UND Client "
        "installiert sein.",
        nullptr
    },
    {
        "Mappings", nullptr,
        nullptr,
        "Minecraft ist verschleiert (obfuscated): Im Original heißen "
        "Klassen und Methoden z. B. \"a\" oder \"b\".\n"
        "Mappings übersetzen das in lesbare Namen. Mit "
        "mapping_channel=official benutzt du die offiziellen Namen "
        "von Mojang (\"Mojmap\"), z. B. Level, BlockPos, ItemStack.\n"
        "Parchment ist eine Ergänzung, die auch lesbare Namen für "
        "Parameter liefert.\n"
        "Wichtig: Anleitungen für Fabric benutzen oft andere Namen "
        "(Yarn), z. B. World statt Level.",
        nullptr
    },
    {
        "Minecraft-Code lesen", nullptr,
        nullptr,
        "In IntelliJ kann man in jede Minecraft-Klasse "
        "hineinschauen: Strg + Klick auf einen Namen (z. B. Item "
        "oder Blocks).\n"
        "So lernt man am meisten: Wie macht Minecraft selbst den "
        "Kaktus, die Fackel, den Ofen? Einfach nachsehen und nachbauen.\n"
        "Strg + N sucht eine Klasse, Strg + Shift + F sucht Text in "
        "allen Dateien, Strg + H zeigt alle Unterklassen.",
        nullptr
    },
    {
        "Fehler finden", nullptr,
        nullptr,
        "Stürzt das Spiel ab, steht der Grund im Fenster \"Run\" in "
        "IntelliJ oder in run/logs/latest.log. Ganz unten bei "
        "\"Caused by\" steht meist die wahre Ursache.\n"
        "Absturzberichte liegen in run/crash-reports.\n"
        "Typische Fehler:\n"
        "- Textur lila-schwarz: Pfad oder Name im Modell falsch.\n"
        "- Text wie item.rubin.rubin: Eintrag in der lang-Datei fehlt.\n"
        "- Mod lädt nicht: Mod-ID passt nicht überall zusammen.\n"
        "Eigene Ausgaben ins Log: LOGGER.info(\"Hallo\");",
        nullptr
    },
};
// INHALT-FORGE_EINRICHTEN-ENDE

// GRUNDLAGEN (13)
// INHALT-FORGE_GRUNDLAGEN-ANFANG
static const Thema FORGE_GRUNDLAGEN[] =
{
    {
        "Die Hauptklasse", nullptr,
        "@Mod(Rubin.MODID)\n"
        "public class Rubin {\n"
        "  public static final String\n"
        "      MODID = \"rubin\";\n"
        "\n"
        "  public Rubin() {\n"
        "    IEventBus bus =\n"
        "      FMLJavaModLoadingContext\n"
        "        .get().getModEventBus();\n"
        "    ModItems.ITEMS\n"
        "        .register(bus);\n"
        "    MinecraftForge.EVENT_BUS\n"
        "        .register(this);\n"
        "  }\n"
        "}",
        "@Mod sagt Forge: Das ist meine Mod. Der Konstruktor läuft "
        "beim Laden des Spiels genau einmal.\n"
        "Hier meldet man seine Register (ITEMS, BLOCKS ...) am "
        "Mod-Bus an.\n"
        "EVENT_BUS.register(this) meldet die "
        "@SubscribeEvent-Methoden dieser Klasse für Spiel-Events an.",
        nullptr
    },
    {
        "mods.toml", nullptr,
        "modLoader=\"javafml\"\n"
        "loaderVersion=\"[47,)\"\n"
        "license=\"MIT\"\n"
        "\n"
        "[[mods]]\n"
        "modId=\"rubin\"\n"
        "version=\"1.0.0\"\n"
        "displayName=\"Rubin Mod\"\n"
        "description=\"Rubine!\"",
        "Liegt in src/main/resources/META-INF/mods.toml. Forge liest "
        "daraus Name, Version und Beschreibung (für die Mod-Liste) "
        "und welche anderen Mods oder Forge-Versionen gebraucht "
        "werden ([[dependencies.rubin]]).\n"
        "Im MDK stehen dort Platzhalter wie ${mod_id}, die Gradle "
        "aus gradle.properties füllt.",
        nullptr
    },
    {
        "Zwei Event-Busse", nullptr,
        nullptr,
        "Forge meldet Ereignisse über zwei \"Busse\":\n"
        "MOD-BUS: Ereignisse beim Laden der Mod: Registrieren, "
        "Setup, Kreativ-Tabs, Tastenbelegungen, Renderer. Den holt "
        "man mit FMLJavaModLoadingContext.get().getModEventBus().\n"
        "FORGE-BUS (MinecraftForge.EVENT_BUS): Ereignisse im "
        "laufenden Spiel: Block abgebaut, Spieler betritt Welt, "
        "Schaden, Tick, Befehle.\n"
        "Häufiger Anfängerfehler: Ein Event am falschen Bus "
        "anmelden. Dann passiert einfach nichts.",
        nullptr
    },
    {
        "Registries", nullptr,
        nullptr,
        "Alles, was Minecraft kennt (Items, Blöcke, Mobs, Sounds, "
        "Effekte, Verzauberungen ...), steht in einer Registry: "
        "einer großen Liste mit Namen wie minecraft:diamond.\n"
        "Eigene Dinge muss man dort eintragen, sonst kennt das Spiel "
        "sie nicht.\n"
        "Das darf nur zu einem bestimmten Zeitpunkt beim Laden "
        "passieren. Forge regelt das mit DeferredRegister: Man sagt, "
        "WAS registriert werden soll, Forge macht es zur richtigen Zeit.",
        nullptr
    },
    {
        "DeferredRegister", nullptr,
        "public class ModItems {\n"
        "  public static final\n"
        "    DeferredRegister<Item>\n"
        "      ITEMS = DeferredRegister\n"
        "        .create(ForgeRegistries\n"
        "          .ITEMS, Rubin.MODID);\n"
        "\n"
        "  public static final\n"
        "    RegistryObject<Item> RUBIN\n"
        "      = ITEMS.register(\"rubin\",\n"
        "        () -> new Item(new\n"
        "          Item.Properties()));\n"
        "}",
        "Ein DeferredRegister pro Art (ITEMS, BLOCKS ...).\n"
        "register(\"rubin\", ...) ergibt den Namen rubin:rubin.\n"
        "Das () -> new Item(...) ist ein Supplier: Forge erzeugt das "
        "Item erst, wenn es so weit ist.\n"
        "Nicht vergessen: ModItems.ITEMS.register(bus) im "
        "Konstruktor der Hauptklasse.",
        nullptr
    },
    {
        "RegistryObject", nullptr,
        "// im Code später:\n"
        "Item i = ModItems.RUBIN.get();\n"
        "ItemStack s =\n"
        "    new ItemStack(i, 3);",
        "RegistryObject ist ein Platzhalter für das registrierte "
        "Ding. Mit .get() holt man das echte Item.\n"
        ".get() darf man erst NACH dem Registrieren aufrufen, also "
        "nicht in einem static-Feld oder im Konstruktor der "
        "Hauptklasse. Sonst: \"Registry Object not present\".\n"
        "In Events, Item-Methoden und Rezepten ist es immer schon da.",
        nullptr
    },
    {
        "ResourceLocation", nullptr,
        "ResourceLocation id =\n"
        "  new ResourceLocation(\n"
        "    \"rubin\", \"rubin\");\n"
        "// rubin:rubin",
        "Eine ResourceLocation ist ein Name aus zwei Teilen: "
        "Namensraum (Mod-ID) und Pfad, geschrieben namensraum:pfad.\n"
        "Ohne Namensraum gilt minecraft: also stone = minecraft:stone.\n"
        "Erlaubt sind nur Kleinbuchstaben, Ziffern, _ - . und im "
        "Pfad auch /.\n"
        "Ab 1.21: ResourceLocation.fromNamespaceAndPath(\"rubin\", "
        "\"rubin\").",
        nullptr
    },
    {
        "Client und Server", nullptr,
        nullptr,
        "Minecraft besteht immer aus einem Server (Spiellogik, Welt) "
        "und einem Client (Bild, Ton, Eingaben). Im Einzelspieler "
        "läuft der Server unsichtbar mit.\n"
        "Spiellogik (Items geben, Blöcke setzen) gehört auf den Server:\n"
        "if (!level.isClientSide()) { ... }\n"
        "Client-Klassen (Minecraft, Rendering, Tasten) gibt es auf "
        "einem echten Server nicht. Wer sie in normalem Code "
        "benutzt, lässt den Server abstürzen. Client-Code kommt in "
        "eigene Klassen.",
        nullptr
    },
    {
        "Setup-Events", nullptr,
        "// im Konstruktor:\n"
        "bus.addListener(this::setup);\n"
        "\n"
        "private void setup(\n"
        "    FMLCommonSetupEvent e) {\n"
        "  e.enqueueWork(() -> {\n"
        "    // nach dem Registrieren\n"
        "  });\n"
        "}",
        "FMLCommonSetupEvent: läuft auf Client und Server, nachdem "
        "alles registriert ist.\n"
        "FMLClientSetupEvent: nur auf dem Client (z. B. für "
        "Render-Einstellungen).\n"
        "Code, der Vanilla-Listen ändert, gehört in enqueueWork, "
        "weil Forge die Mods parallel lädt.",
        nullptr
    },
    {
        "Logger", nullptr,
        "private static final\n"
        "  Logger LOGGER =\n"
        "    LogUtils.getLogger();\n"
        "\n"
        "LOGGER.info(\"Rubin geladen\");\n"
        "LOGGER.warn(\"Achtung: {}\", x);",
        "Der Logger schreibt in die Konsole und in logs/latest.log. "
        "Besser als System.out.println, weil man sieht, von welcher "
        "Mod und wann die Meldung kommt.\n"
        "{} wird durch den Wert dahinter ersetzt.\n"
        "Logger kommt aus org.slf4j, LogUtils aus com.mojang.logging.",
        nullptr
    },
    {
        "Ticks", nullptr,
        nullptr,
        "Minecraft rechnet in Ticks: 20 Ticks pro Sekunde, also alle "
        "50 ms einer.\n"
        "In jedem Tick bewegen sich Mobs, wachsen Pflanzen, laufen Öfen.\n"
        "Zeiten gibt man deshalb in Ticks an: 200 Ticks = 10 "
        "Sekunden, 1200 Ticks = 1 Minute, ein Minecraft-Tag hat "
        "24000 Ticks.\n"
        "Wer in jedem Tick zu viel rechnet, macht das Spiel langsam "
        "(Lag).",
        nullptr
    },
    {
        "Texte (Component)", nullptr,
        "Component a =\n"
        "  Component.literal(\"Hallo\");\n"
        "Component b =\n"
        "  Component.translatable(\n"
        "    \"msg.rubin.hallo\");\n"
        "player.sendSystemMessage(a);",
        "Texte im Spiel sind Components.\n"
        "literal: fester Text, immer gleich.\n"
        "translatable: Schlüssel, den Minecraft in der lang-Datei "
        "der eingestellten Sprache nachschlägt (de_de.json, "
        "en_us.json). Besser für alles, was Spieler sehen.\n"
        "Farbe: Component.literal(\"Rot\").withStyle(ChatFormatting.RED)",
        nullptr
    },
    {
        "Wichtige Klassen", nullptr,
        nullptr,
        "Level: eine Welt (Oberwelt, Nether, End). Früher World.\n"
        "BlockPos: eine Position x, y, z.\n"
        "BlockState: ein Block mit seinen Eigenschaften (z. B. "
        "Treppe nach Norden).\n"
        "Block / Item: die Art (gibt es je einmal).\n"
        "ItemStack: ein Stapel im Inventar (Item + Anzahl + Daten).\n"
        "Entity / LivingEntity / Player: alles, was sich bewegt.\n"
        "Direction: NORTH, SOUTH, EAST, WEST, UP, DOWN.",
        nullptr
    },
};
// INHALT-FORGE_GRUNDLAGEN-ENDE

// ITEMS (13)
// INHALT-FORGE_ITEMS-ANFANG
static const Thema FORGE_ITEMS[] =
{
    {
        "Erstes Item", nullptr,
        "// ModItems.java\n"
        "public static final\n"
        "  RegistryObject<Item> RUBIN\n"
        "    = ITEMS.register(\"rubin\",\n"
        "      () -> new Item(new\n"
        "        Item.Properties()));",
        "Damit gibt es das Item rubin:rubin. Damit es gut aussieht, "
        "braucht es noch drei Dateien (siehe RESSOURCEN):\n"
        "- Textur: assets/rubin/textures/item/rubin.png\n"
        "- Modell: assets/rubin/models/item/rubin.json\n"
        "- Name: assets/rubin/lang/de_de.json\n"
        "Ohne Textur erscheint es lila-schwarz, ohne Namen als "
        "item.rubin.rubin.",
        nullptr
    },
    {
        "Item.Properties", nullptr,
        "new Item.Properties()\n"
        "  .stacksTo(16)\n"
        "  .durability(250)\n"
        "  .fireResistant()\n"
        "  .rarity(Rarity.RARE)",
        "stacksTo: höchstens 16 pro Stapel (Standard 64).\n"
        "durability: Haltbarkeit, das Item stapelt dann nicht mehr.\n"
        "fireResistant: verbrennt nicht in Lava (wie Netherit).\n"
        "rarity: Farbe des Namens (UNCOMMON gelb, RARE türkis, EPIC "
        "lila).\n"
        "Mehrere Eigenschaften hängt man mit Punkten aneinander.",
        nullptr
    },
    {
        "Essen", nullptr,
        "() -> new Item(new\n"
        "  Item.Properties().food(\n"
        "    new FoodProperties\n"
        "      .Builder()\n"
        "      .nutrition(6)\n"
        "      .saturationMod(0.6f)\n"
        "      .effect(() -> new\n"
        "        MobEffectInstance(\n"
        "          MobEffects\n"
        "            .REGENERATION,\n"
        "          100, 0), 1.0f)\n"
        "      .build()))",
        "nutrition: Hungerpunkte (6 = 3 Keulen).\n"
        "saturationMod: wie lange man satt bleibt.\n"
        "effect: Effekt nach dem Essen, hier Regeneration für 100 "
        "Ticks (5 s), Stufe 0 = I, mit 100 % Wahrscheinlichkeit.\n"
        "alwaysEat(): auch essbar, wenn man satt ist.",
        nullptr
    },
    {
        "Eigene Item-Klasse", nullptr,
        "public class Zauberstab\n"
        "    extends Item {\n"
        "  public Zauberstab(\n"
        "      Properties p) {\n"
        "    super(p);\n"
        "  }\n"
        "  // Methoden überschreiben\n"
        "}\n"
        "\n"
        "// registrieren:\n"
        "() -> new Zauberstab(\n"
        "  new Item.Properties()\n"
        "    .stacksTo(1))",
        "Für eigenes Verhalten erbt man von Item und überschreibt "
        "Methoden: use (Rechtsklick in die Luft), useOn (Rechtsklick "
        "auf Block), hurtEnemy (beim Schlagen), inventoryTick (jeden "
        "Tick im Inventar), appendHoverText (Tooltip).",
        nullptr
    },
    {
        "Rechtsklick: use", nullptr,
        "@Override\n"
        "public InteractionResultHolder\n"
        "    <ItemStack> use(Level lv,\n"
        "    Player p,\n"
        "    InteractionHand h) {\n"
        "  if (!lv.isClientSide()) {\n"
        "    p.sendSystemMessage(\n"
        "      Component.literal(\n"
        "        \"Zack!\"));\n"
        "    p.getCooldowns()\n"
        "      .addCooldown(this, 40);\n"
        "  }\n"
        "  return InteractionResultHolder\n"
        "    .sidedSuccess(\n"
        "      p.getItemInHand(h),\n"
        "      lv.isClientSide());\n"
        "}",
        "use läuft auf Client UND Server. Die Spiellogik nur auf dem "
        "Server (!isClientSide).\n"
        "addCooldown: 40 Ticks (2 s) Pause, das Item wird grau.\n"
        "sidedSuccess: Erfolg, die Hand schwingt.",
        nullptr
    },
    {
        "Rechtsklick auf Block", nullptr,
        "@Override\n"
        "public InteractionResult useOn(\n"
        "    UseOnContext c) {\n"
        "  Level lv = c.getLevel();\n"
        "  BlockPos pos =\n"
        "    c.getClickedPos();\n"
        "  Player p = c.getPlayer();\n"
        "  if (!lv.isClientSide()\n"
        "      && p != null) {\n"
        "    lv.setBlock(pos, Blocks\n"
        "      .GOLD_BLOCK\n"
        "      .defaultBlockState(), 3);\n"
        "    c.getItemInHand()\n"
        "      .hurtAndBreak(1, p,\n"
        "        x -> x\n"
        "          .broadcastBreakEvent(\n"
        "            c.getHand()));\n"
        "  }\n"
        "  return InteractionResult\n"
        "    .sidedSuccess(\n"
        "      lv.isClientSide());\n"
        "}",
        "Verwandelt den angeklickten Block in Gold.\n"
        "setBlock(..., 3): 3 heißt Nachbarn benachrichtigen und an "
        "Clients senden.\n"
        "hurtAndBreak: kostet 1 Haltbarkeit, bei 0 zerbricht das "
        "Item mit Animation.\n"
        "p != null: Auch ein Werfer kann Items benutzen, dann gibt "
        "es keinen Spieler.",
        nullptr
    },
    {
        "Tooltip", nullptr,
        "@Override\n"
        "public void appendHoverText(\n"
        "    ItemStack s,\n"
        "    @Nullable Level lv,\n"
        "    List<Component> t,\n"
        "    TooltipFlag f) {\n"
        "  t.add(Component.translatable(\n"
        "    \"tooltip.rubin.stab\")\n"
        "    .withStyle(\n"
        "      ChatFormatting.GRAY));\n"
        "  super.appendHoverText(\n"
        "    s, lv, t, f);\n"
        "}",
        "Der Tooltip erscheint, wenn man mit der Maus über das Item "
        "fährt.\n"
        "Den Text in der lang-Datei eintragen:\n"
        "\"tooltip.rubin.stab\": \"Verwandelt Blöcke\"\n"
        "Screen.hasShiftDown() prüft, ob Shift gedrückt ist: so "
        "macht man \"Shift für mehr Infos\".",
        nullptr
    },
    {
        "Werkzeuge und Schwert", nullptr,
        "() -> new SwordItem(\n"
        "  Tiers.IRON, 3, -2.4f,\n"
        "  new Item.Properties())\n"
        "\n"
        "() -> new PickaxeItem(\n"
        "  Tiers.IRON, 1, -2.8f,\n"
        "  new Item.Properties())",
        "Tier: Material mit Haltbarkeit, Abbautempo und Stufe (WOOD, "
        "STONE, IRON, GOLD, DIAMOND, NETHERITE).\n"
        "Die Zahl: Schaden zusätzlich zum Material.\n"
        "-2.4f: Angriffstempo (4 + -2.4 = 1.6 Schläge pro Sekunde).\n"
        "Es gibt auch AxeItem, ShovelItem, HoeItem.\n"
        "Modelle für Werkzeuge: parent \"minecraft:item/handheld\", "
        "dann hält man sie wie ein Schwert.",
        nullptr
    },
    {
        "Eigenes Material (Tier)", nullptr,
        "public static final Tier RUBIN\n"
        "  = new ForgeTier(\n"
        "    3,     // Abbaustufe\n"
        "    1200,  // Haltbarkeit\n"
        "    8f,    // Abbautempo\n"
        "    3f,    // Extra-Schaden\n"
        "    15,    // Verzauberbarkeit\n"
        "    BlockTags\n"
        "      .NEEDS_DIAMOND_TOOL,\n"
        "    () -> Ingredient.of(\n"
        "      ModItems.RUBIN.get()));",
        "Abbaustufe: 0 Holz, 1 Stein, 2 Eisen, 3 Diamant, 4 Netherit.\n"
        "Das Tag sagt, welche Blöcke dieses Werkzeug mindestens "
        "abbauen kann.\n"
        "Ingredient: womit man das Werkzeug am Amboss repariert.",
        nullptr
    },
    {
        "Rüstung", nullptr,
        "() -> new ArmorItem(\n"
        "  ArmorMaterials.IRON,\n"
        "  ArmorItem.Type.HELMET,\n"
        "  new Item.Properties())",
        "Type: HELMET, CHESTPLATE, LEGGINGS, BOOTS.\n"
        "Für eigenes Material schreibt man ein enum, das "
        "ArmorMaterial implementiert (Haltbarkeit, Schutz je Teil, "
        "Verzauberbarkeit, Sound, Reparatur-Item, Name). Vorbild: "
        "ArmorMaterials in Minecraft selbst.\n"
        "Die Rüstung am Körper braucht eigene Texturen: "
        "assets/rubin/textures/models/armor/rubin_layer_1.png und "
        "_layer_2.png.",
        nullptr
    },
    {
        "Kreativ-Tab", nullptr,
        "public static final\n"
        "  DeferredRegister<\n"
        "    CreativeModeTab> TABS =\n"
        "  DeferredRegister.create(\n"
        "    Registries\n"
        "      .CREATIVE_MODE_TAB,\n"
        "    Rubin.MODID);\n"
        "\n"
        "public static final\n"
        "  RegistryObject<\n"
        "    CreativeModeTab> TAB =\n"
        "  TABS.register(\"rubin\", () ->\n"
        "    CreativeModeTab.builder()\n"
        "      .title(Component\n"
        "        .translatable(\n"
        "          \"itemGroup.rubin\"))\n"
        "      .icon(() -> new ItemStack(\n"
        "        ModItems.RUBIN.get()))\n"
        "      .displayItems((p, o) -> {\n"
        "        o.accept(\n"
        "          ModItems.RUBIN.get());\n"
        "      }).build());",
        "Ein eigener Tab im Kreativ-Inventar. Mit o.accept(...) "
        "kommen die Items hinein.\n"
        "TABS.register(bus) im Konstruktor nicht vergessen, und "
        "\"itemGroup.rubin\" in die lang-Datei.",
        nullptr
    },
    {
        "In Vanilla-Tab einfügen", nullptr,
        "// im Konstruktor:\n"
        "bus.addListener(\n"
        "  this::tabs);\n"
        "\n"
        "private void tabs(\n"
        "    BuildCreativeModeTabContentsEvent e) {\n"
        "  if (e.getTabKey() ==\n"
        "      CreativeModeTabs\n"
        "        .INGREDIENTS) {\n"
        "    e.accept(ModItems.RUBIN);\n"
        "  }\n"
        "}",
        "So erscheint der Rubin zusätzlich im normalen Tab \"Zutaten\".\n"
        "Weitere Tabs: BUILDING_BLOCKS, NATURAL_BLOCKS, "
        "TOOLS_AND_UTILITIES, COMBAT, FOOD_AND_DRINKS, REDSTONE_BLOCKS.\n"
        "Das Event läuft auf dem Mod-Bus.",
        nullptr
    },
    {
        "Daten im ItemStack", nullptr,
        "CompoundTag t =\n"
        "  stack.getOrCreateTag();\n"
        "int n = t.getInt(\"ladung\");\n"
        "t.putInt(\"ladung\", n + 1);",
        "Jeder ItemStack kann eigene Daten tragen (NBT). So weiß z. "
        "B. ein Zauberstab, wie oft er schon benutzt wurde.\n"
        "getInt gibt 0, wenn es den Eintrag noch nicht gibt.\n"
        "Ab 1.20.5 wurde NBT bei Items durch \"Data Components\" "
        "ersetzt. Dieser Code gilt für 1.20.1.",
        nullptr
    },
};
// INHALT-FORGE_ITEMS-ENDE

// BLÖCKE (10)
// INHALT-FORGE_BLOECKE-ANFANG
static const Thema FORGE_BLOECKE[] =
{
    {
        "Block registrieren", nullptr,
        "public static final\n"
        "  DeferredRegister<Block>\n"
        "    BLOCKS = DeferredRegister\n"
        "      .create(ForgeRegistries\n"
        "        .BLOCKS, Rubin.MODID);\n"
        "\n"
        "public static final\n"
        "  RegistryObject<Block>\n"
        "    RUBINBLOCK =\n"
        "  BLOCKS.register(\"rubinblock\",\n"
        "    () -> new Block(\n"
        "      BlockBehaviour\n"
        "        .Properties.of()\n"
        "        .strength(5f, 6f)\n"
        "        .requiresCorrectToolForDrops()\n"
        "        .sound(\n"
        "          SoundType.METAL)));",
        "Ein Block allein kann nicht im Inventar liegen. Dafür "
        "braucht er zusätzlich ein BlockItem (nächste Karte).\n"
        "BLOCKS.register(bus) im Konstruktor nicht vergessen.",
        nullptr
    },
    {
        "BlockItem", nullptr,
        "public static final\n"
        "  RegistryObject<Item>\n"
        "    RUBINBLOCK_ITEM =\n"
        "  ModItems.ITEMS.register(\n"
        "    \"rubinblock\", () ->\n"
        "    new BlockItem(\n"
        "      RUBINBLOCK.get(),\n"
        "      new Item.Properties()));",
        "Das BlockItem ist die Item-Form des Blocks: Man hält es in "
        "der Hand und setzt damit den Block.\n"
        "Es heißt wie der Block. Viele schreiben eine kleine "
        "Hilfsmethode, die Block und BlockItem zusammen registriert.",
        nullptr
    },
    {
        "Block-Eigenschaften", nullptr,
        "BlockBehaviour.Properties.of()\n"
        "  .mapColor(MapColor.COLOR_RED)\n"
        "  .strength(3f, 3f)\n"
        "  .requiresCorrectToolForDrops()\n"
        "  .lightLevel(s -> 15)\n"
        "  .noOcclusion()\n"
        "  .friction(0.98f)",
        "strength(Härte, Explosionsfestigkeit): Stein 1.5/6, "
        "Eisenblock 5/6, Obsidian 50/1200.\n"
        "requiresCorrectToolForDrops: ohne passendes Werkzeug kein Drop.\n"
        "lightLevel: leuchtet (0 bis 15).\n"
        "noOcclusion: für durchsichtige Blöcke wie Glas.\n"
        "friction: rutschig wie Eis (0.98).\n"
        "Vorlage von einem Vanilla-Block: Properties.copy(Blocks.STONE).",
        nullptr
    },
    {
        "Abbaubar machen", nullptr,
        nullptr,
        "Damit ein Block mit der Spitzhacke schnell abgebaut wird "
        "und etwas droppt, braucht er drei Dinge:\n"
        "1. requiresCorrectToolForDrops() in den Properties.\n"
        "2. Tag \"mineable/pickaxe\": "
        "data/minecraft/tags/blocks/mineable/pickaxe.json\n"
        "3. Eine Loot Table: "
        "data/rubin/loot_tables/blocks/rubinblock.json\n"
        "Optional die Werkzeugstufe: Tag needs_iron_tool oder "
        "needs_diamond_tool.\n"
        "Fehlt die Loot Table, droppt der Block nichts.\n"
        "Beispiele dazu stehen unter RESSOURCEN.",
        nullptr
    },
    {
        "Erz", nullptr,
        "() -> new DropExperienceBlock(\n"
        "  BlockBehaviour.Properties\n"
        "    .copy(Blocks.IRON_ORE)\n"
        "    .strength(3f, 3f),\n"
        "  UniformInt.of(3, 7))",
        "DropExperienceBlock gibt beim Abbauen Erfahrung, hier 3 bis "
        "7 Punkte.\n"
        "Für Tiefenschiefer-Erz eine zweite Variante mit "
        "Properties.copy(Blocks.DEEPSLATE_IRON_ORE).\n"
        "Die Loot Table lässt das Erz dann z. B. einen Roh-Rubin "
        "droppen, mit Glück-Verzauberung mehr (siehe RESSOURCEN).\n"
        "Damit es in der Welt vorkommt: siehe Karte \"Erz in der Welt\".",
        nullptr
    },
    {
        "Eigene Block-Klasse", nullptr,
        "public class Klingel\n"
        "    extends Block {\n"
        "  public Klingel(\n"
        "      Properties p) {\n"
        "    super(p);\n"
        "  }\n"
        "\n"
        "  @Override\n"
        "  public InteractionResult use(\n"
        "      BlockState s, Level lv,\n"
        "      BlockPos pos, Player p,\n"
        "      InteractionHand h,\n"
        "      BlockHitResult hit) {\n"
        "    lv.playSound(p, pos,\n"
        "      SoundEvents\n"
        "        .NOTE_BLOCK_BELL.get(),\n"
        "      SoundSource.BLOCKS,\n"
        "      1f, 1f);\n"
        "    return InteractionResult\n"
        "      .sidedSuccess(\n"
        "        lv.isClientSide());\n"
        "  }\n"
        "}",
        "use: Rechtsklick auf den Block.\n"
        "Weitere: stepOn (jemand läuft darauf), onPlace, onRemove, "
        "randomTick (zufällig, wie Pflanzenwachstum, mit "
        ".randomTicks() in den Properties), neighborChanged (Nachbar "
        "ändert sich, z. B. Redstone).",
        nullptr
    },
    {
        "Zustände (BlockState)", nullptr,
        "public static final\n"
        "  BooleanProperty AN =\n"
        "    BlockStateProperties.LIT;\n"
        "\n"
        "// im Konstruktor nach super:\n"
        "registerDefaultState(\n"
        "  stateDefinition.any()\n"
        "    .setValue(AN, false));\n"
        "\n"
        "@Override\n"
        "protected void\n"
        "  createBlockStateDefinition(\n"
        "    StateDefinition.Builder\n"
        "      <Block, BlockState> b) {\n"
        "  b.add(AN);\n"
        "}\n"
        "\n"
        "// umschalten, z. B. in use:\n"
        "lv.setBlock(pos,\n"
        "  s.cycle(AN), 3);",
        "Ein Block kann Eigenschaften haben: an/aus, Richtung, "
        "Alter, Füllstand.\n"
        "Jede Kombination ist ein eigener BlockState.\n"
        "Im blockstates-JSON bekommt jeder Zustand ein Modell: "
        "\"lit=false\" und \"lit=true\".\n"
        "Leuchten nur wenn an: .lightLevel(s -> s.getValue(AN) ? 15 : 0)",
        nullptr
    },
    {
        "Block mit Richtung", nullptr,
        "public class Ofen extends\n"
        "    HorizontalDirectionalBlock {\n"
        "  // Konstruktor wie oben\n"
        "\n"
        "  @Override\n"
        "  public BlockState\n"
        "    getStateForPlacement(\n"
        "      BlockPlaceContext c) {\n"
        "    return defaultBlockState()\n"
        "      .setValue(FACING, c\n"
        "      .getHorizontalDirection()\n"
        "      .getOpposite());\n"
        "  }\n"
        "  // FACING in\n"
        "  // createBlockStateDefinition\n"
        "  // hinzufügen\n"
        "}",
        "Der Block schaut beim Setzen zum Spieler, wie ein Ofen.\n"
        "Im blockstates-JSON vier Varianten mit Drehung:\n"
        "\"facing=east\": {\"model\": \"...\", \"y\": 90}\n"
        "\"facing=south\": y 180, \"facing=west\": y 270.",
        nullptr
    },
    {
        "BlockEntity", nullptr,
        nullptr,
        "Ein normaler Block speichert nur seinen Zustand. Braucht er "
        "mehr Daten (Inventar, Energie, Zähler), braucht er ein "
        "BlockEntity, wie Truhe, Ofen oder Schild.\n"
        "Zutaten:\n"
        "- Klasse, die von BlockEntity erbt, mit "
        "saveAdditional(CompoundTag) und load(CompoundTag) zum "
        "Speichern.\n"
        "- Registrieren: BlockEntityType.Builder.of(MeinBE::new, "
        "MEINBLOCK.get()).build(null) in einem DeferredRegister für "
        "BLOCK_ENTITY_TYPES.\n"
        "- Der Block erbt von BaseEntityBlock und erzeugt es in "
        "newBlockEntity.\n"
        "- Für Arbeit in jedem Tick: getTicker im Block.\n"
        "Nach Änderungen setChanged() aufrufen, sonst wird nicht "
        "gespeichert.",
        nullptr
    },
    {
        "Erz in der Welt", nullptr,
        nullptr,
        "In 1.20.1 kommt ein Erz über drei JSON-Dateien in die Welt "
        "(kein Java-Code nötig):\n"
        "1. configured_feature: WAS (welches Erz, wie groß die Ader, "
        "welche Steine es ersetzt).\n"
        "   data/rubin/worldgen/configured_feature/rubin_erz.json\n"
        "2. placed_feature: WIE OFT und WO (Adern pro Chunk, Höhe).\n"
        "   data/rubin/worldgen/placed_feature/rubin_erz.json\n"
        "3. biome_modifier: IN WELCHEN Biomen (Forge-eigen, Typ "
        "\"forge:add_features\").\n"
        "   data/rubin/forge/biome_modifier/rubin_erz.json\n"
        "Vorlagen: die Vanilla-Dateien für ore_iron (aus der "
        "Minecraft-.jar unter data/minecraft/worldgen). Testen nur "
        "in NEUEN Chunks.",
        nullptr
    },
};
// INHALT-FORGE_BLOECKE-ENDE

// RESSOURCEN (14)
// INHALT-FORGE_RESSOURCEN-ANFANG
static const Thema FORGE_RESSOURCEN[] =
{
    {
        "Wo liegt was?", nullptr,
        "assets/rubin/\n"
        "  textures/item/rubin.png\n"
        "  textures/block/rubinblock.png\n"
        "  models/item/rubin.json\n"
        "  models/block/rubinblock.json\n"
        "  blockstates/rubinblock.json\n"
        "  lang/de_de.json\n"
        "  lang/en_us.json\n"
        "  sounds.json\n"
        "data/rubin/\n"
        "  recipes/rubinblock.json\n"
        "  loot_tables/blocks/...json\n"
        "data/minecraft/tags/blocks/\n"
        "  mineable/pickaxe.json",
        "Alles liegt unter src/main/resources.\n"
        "Alle Datei- und Ordnernamen nur klein, ohne Leerzeichen und "
        "Umlaute!\n"
        "Ab 1.21 heißen einige Ordner in der Einzahl: recipe, "
        "loot_table, tags/block.",
        nullptr
    },
    {
        "Texturen", nullptr,
        nullptr,
        "Texturen sind PNG-Bilder, normalerweise 16 × 16 Pixel.\n"
        "Items: assets/rubin/textures/item/rubin.png\n"
        "Blöcke: assets/rubin/textures/block/rubinblock.png\n"
        "Durchsichtige Stellen sind erlaubt (PNG mit Alpha).\n"
        "Gute kostenlose Programme: Blockbench (auch für "
        "3D-Modelle), Aseprite (kostet etwas), Paint.NET, GIMP.\n"
        "Tipp: Vanilla-Texturen als Vorlage nehmen. Sie stecken in "
        "der Minecraft-.jar unter assets/minecraft/textures.",
        nullptr
    },
    {
        "Item-Modell", nullptr,
        "{\n"
        "  \"parent\": \"item/generated\",\n"
        "  \"textures\": {\n"
        "    \"layer0\": \"rubin:item/rubin\"\n"
        "  }\n"
        "}",
        "Datei: assets/rubin/models/item/rubin.json (Name = Item-Name).\n"
        "Der parent \"item/generated\" (kurz für "
        "minecraft:item/generated) macht aus dem flachen Bild ein Item.\n"
        "Für Werkzeuge und Schwerter \"item/handheld\", dann hält man "
        "es schräg in der Hand.\n"
        "Pfad der Textur ohne \"textures/\" und ohne \".png\".",
        nullptr
    },
    {
        "Block-Modell", nullptr,
        "{\n"
        "  \"parent\": \"block/cube_all\",\n"
        "  \"textures\": {\n"
        "    \"all\":\n"
        "      \"rubin:block/rubinblock\"\n"
        "  }\n"
        "}",
        "Datei: assets/rubin/models/block/rubinblock.json\n"
        "cube_all: auf allen 6 Seiten dasselbe Bild. Ohne Namensraum "
        "(block/cube_all) gilt minecraft:, bei eigenen Texturen muss "
        "rubin: davor.\n"
        "Andere Vorlagen: cube_column (Seiten und oben/unten "
        "verschieden, wie Holzstamm, mit \"side\" und \"end\"), "
        "cube_bottom_top, orientable (Vorderseite wie beim Ofen).\n"
        "Eigene 3D-Formen baut man am einfachsten in Blockbench.",
        nullptr
    },
    {
        "Blockstate", nullptr,
        "{\n"
        "  \"variants\": {\n"
        "    \"\": {\n"
        "      \"model\":\n"
        "        \"rubin:block/rubinblock\"\n"
        "    }\n"
        "  }\n"
        "}",
        "Datei: assets/rubin/blockstates/rubinblock.json\n"
        "Sagt, welches Modell für welchen Zustand gilt. \"\" heißt: "
        "der Block hat keine Zustände.\n"
        "Mit Zustand, z. B. an/aus:\n"
        "\"lit=false\": {\"model\": \"rubin:block/lampe_aus\"}\n"
        "\"lit=true\": {\"model\": \"rubin:block/lampe_an\"}",
        nullptr
    },
    {
        "Modell für das BlockItem", nullptr,
        "{\n"
        "  \"parent\":\n"
        "    \"rubin:block/rubinblock\"\n"
        "}",
        "Datei: assets/rubin/models/item/rubinblock.json\n"
        "Das BlockItem im Inventar sieht damit genauso aus wie der "
        "Block.\n"
        "Fehlt diese Datei, ist der Block in der Welt richtig, aber "
        "im Inventar lila-schwarz.",
        nullptr
    },
    {
        "Namen (lang)", nullptr,
        "{\n"
        "  \"item.rubin.rubin\": \"Rubin\",\n"
        "  \"block.rubin.rubinblock\":\n"
        "    \"Rubinblock\",\n"
        "  \"itemGroup.rubin\":\n"
        "    \"Rubin Mod\",\n"
        "  \"tooltip.rubin.stab\":\n"
        "    \"Verwandelt Blöcke\"\n"
        "}",
        "Datei: assets/rubin/lang/de_de.json (Deutsch) und "
        "en_us.json (Englisch, wird genommen, wenn eine Sprache fehlt).\n"
        "Schlüssel: item.MODID.NAME und block.MODID.NAME.\n"
        "Die Datei muss gültiges JSON sein: Komma zwischen den "
        "Einträgen, keins nach dem letzten. Ein Fehler, und alle "
        "Namen fehlen.",
        nullptr
    },
    {
        "Rezept mit Form", nullptr,
        "{\n"
        "  \"type\":\n"
        "    \"crafting_shaped\",\n"
        "  \"pattern\": [\n"
        "    \"RRR\",\n"
        "    \"RRR\",\n"
        "    \"RRR\"\n"
        "  ],\n"
        "  \"key\": {\n"
        "    \"R\": {\"item\": \"rubin:rubin\"}\n"
        "  },\n"
        "  \"result\": {\n"
        "    \"item\": \"rubin:rubinblock\",\n"
        "    \"count\": 1\n"
        "  }\n"
        "}",
        "Datei: data/rubin/recipes/rubinblock.json\n"
        "pattern: die Werkbank-Felder, jeder Buchstabe steht für "
        "eine Zutat aus key, Leerzeichen = leer.\n"
        "\"crafting_shaped\" ist kurz für \"minecraft:crafting_shaped\", "
        "beides geht.\n"
        "Statt \"item\" geht auch \"tag\", z. B. {\"tag\": "
        "\"minecraft:planks\"} für alle Bretter.",
        nullptr
    },
    {
        "Rezept ohne Form", nullptr,
        "{\n"
        "  \"type\":\n"
        "    \"crafting_shapeless\",\n"
        "  \"ingredients\": [\n"
        "    {\"item\":\n"
        "      \"rubin:rubinblock\"}\n"
        "  ],\n"
        "  \"result\": {\n"
        "    \"item\": \"rubin:rubin\",\n"
        "    \"count\": 9\n"
        "  }\n"
        "}",
        "Datei: data/rubin/recipes/rubin_aus_block.json\n"
        "Die Zutaten dürfen irgendwo in der Werkbank liegen.\n"
        "Der Dateiname ist egal, er muss nur eindeutig sein.",
        nullptr
    },
    {
        "Ofen-Rezept", nullptr,
        "{\n"
        "  \"type\": \"smelting\",\n"
        "  \"ingredient\": {\n"
        "    \"item\": \"rubin:roh_rubin\"\n"
        "  },\n"
        "  \"result\": \"rubin:rubin\",\n"
        "  \"experience\": 0.7,\n"
        "  \"cookingtime\": 200\n"
        "}",
        "Schmilzt einen Roh-Rubin im Ofen zu einem Rubin.\n"
        "cookingtime in Ticks: 200 = 10 Sekunden (normal beim Ofen).\n"
        "Für den Schmelzofen gleich mit \"minecraft:blasting\" und "
        "meist 100 Ticks. Weitere Typen: smoking (Räucherofen), "
        "campfire_cooking, stonecutting.",
        nullptr
    },
    {
        "Loot Table (Block)", nullptr,
        "{\n"
        "  \"type\": \"minecraft:block\",\n"
        "  \"pools\": [{\n"
        "    \"rolls\": 1,\n"
        "    \"entries\": [{\n"
        "      \"type\": \"minecraft:item\",\n"
        "      \"name\": \"rubin:rubinblock\"\n"
        "    }],\n"
        "    \"conditions\": [{\n"
        "      \"condition\":\n"
        "        \"survives_explosion\"\n"
        "    }]\n"
        "  }]\n"
        "}",
        "Datei: data/rubin/loot_tables/blocks/rubinblock.json\n"
        "Der Block droppt sich selbst.\n"
        "Für Erze, die etwas anderes droppen: Bei \"name\" das Item, "
        "dazu Funktionen wie \"minecraft:apply_bonus\" (für Glück) und "
        "\"minecraft:explosion_decay\". Vorlage: die Loot Table von "
        "iron_ore aus Minecraft.",
        nullptr
    },
    {
        "Tags", nullptr,
        "{\n"
        "  \"replace\": false,\n"
        "  \"values\": [\n"
        "    \"rubin:rubinblock\",\n"
        "    \"rubin:rubin_erz\"\n"
        "  ]\n"
        "}",
        "Ein Tag ist eine Gruppe von Blöcken oder Items.\n"
        "Datei: data/minecraft/tags/blocks/mineable/pickaxe.json\n"
        "\"replace\": false heißt: zur bestehenden Liste hinzufügen, "
        "nicht ersetzen. Immer false benutzen!\n"
        "Wichtige Block-Tags: mineable/pickaxe, mineable/axe, "
        "mineable/shovel, needs_stone_tool, needs_iron_tool, "
        "needs_diamond_tool.\n"
        "Eigene Item-Tags gehen auch, z. B. forge:gems/rubin, damit "
        "andere Mods deinen Rubin in Rezepten erkennen.",
        nullptr
    },
    {
        "Sounds", nullptr,
        "{\n"
        "  \"zauber\": {\n"
        "    \"sounds\": [\n"
        "      \"rubin:zauber\"\n"
        "    ]\n"
        "  }\n"
        "}",
        "Datei: assets/rubin/sounds.json\n"
        "Der Sound selbst: assets/rubin/sounds/zauber.ogg (Format "
        "OGG Vorbis, für Geräusche Mono, damit es aus der richtigen "
        "Richtung kommt).\n"
        "Im Code registriert man dazu ein SoundEvent (siehe "
        "FORTGESCHRITTEN).\n"
        "Umwandeln nach OGG geht mit Audacity.",
        nullptr
    },
    {
        "Datengeneratoren", nullptr,
        nullptr,
        "Statt alle JSON-Dateien von Hand zu schreiben, kann man sie "
        "mit Java erzeugen lassen (Data Generation):\n"
        "- Klassen für Rezepte, Loot Tables, Tags, Modelle, "
        "Blockstates und Sprachen.\n"
        "- Sie werden im GatherDataEvent (Mod-Bus) angemeldet.\n"
        "- gradlew runData erzeugt die Dateien in "
        "src/generated/resources.\n"
        "Lohnt sich, sobald man viele Blöcke und Items hat: "
        "Tippfehler in JSON gibt es dann nicht mehr. Für den Anfang "
        "reicht Handarbeit.",
        nullptr
    },
};
// INHALT-FORGE_RESSOURCEN-ENDE

// EVENTS UND BEFEHLE (11)
// INHALT-FORGE_EVENTS-ANFANG
static const Thema FORGE_EVENTS[] =
{
    {
        "Was sind Events?", nullptr,
        nullptr,
        "Ein Event ist eine Nachricht von Forge: \"Gerade passiert "
        "X\". Deine Methode kann darauf reagieren oder es sogar "
        "verhindern.\n"
        "So ändert man das Verhalten von Vanilla-Sachen, ohne "
        "Minecraft selbst zu ändern: z. B. Schaden verdoppeln, "
        "Block-Abbau verbieten, Spieler begrüßen.\n"
        "Eine Methode mit @SubscribeEvent und genau einem Parameter "
        "(dem Event) wird automatisch aufgerufen.",
        nullptr
    },
    {
        "Event-Klasse anmelden", nullptr,
        "@Mod.EventBusSubscriber(\n"
        "  modid = Rubin.MODID)\n"
        "public class ModEvents {\n"
        "\n"
        "  @SubscribeEvent\n"
        "  public static void\n"
        "    anmelden(PlayerEvent\n"
        "      .PlayerLoggedInEvent e)\n"
        "  {\n"
        "    e.getEntity()\n"
        "      .sendSystemMessage(\n"
        "        Component.literal(\n"
        "          \"Willkommen!\"));\n"
        "  }\n"
        "}",
        "@Mod.EventBusSubscriber meldet alle static-Methoden mit "
        "@SubscribeEvent automatisch an, hier am Forge-Bus "
        "(Spiel-Events).\n"
        "Für Mod-Bus-Events: bus = Mod.EventBusSubscriber.Bus.MOD "
        "dazuschreiben.\n"
        "Nur für den Client: value = Dist.CLIENT.\n"
        "Ohne die Annotation: "
        "MinecraftForge.EVENT_BUS.register(...), dann ohne static.",
        nullptr
    },
    {
        "Block abbauen", nullptr,
        "@SubscribeEvent\n"
        "public static void abbauen(\n"
        "    BlockEvent.BreakEvent e) {\n"
        "  if (e.getState().is(\n"
        "      Blocks.DIAMOND_ORE)) {\n"
        "    e.getPlayer()\n"
        "      .sendSystemMessage(\n"
        "        Component.literal(\n"
        "          \"Diamanten!\"));\n"
        "  }\n"
        "}",
        "BreakEvent läuft auf dem Server, kurz bevor ein Spieler "
        "einen Block abbaut.\n"
        "e.getPos(): wo, e.getLevel(): in welcher Welt.\n"
        "e.setCanceled(true) verhindert das Abbauen ganz (z. B. für "
        "geschützte Gebiete).\n"
        "e.setExpToDrop(10) ändert die Erfahrung.",
        nullptr
    },
    {
        "Schaden ändern", nullptr,
        "@SubscribeEvent\n"
        "public static void schaden(\n"
        "    LivingHurtEvent e) {\n"
        "  if (e.getSource()\n"
        "      .getEntity()\n"
        "      instanceof Player) {\n"
        "    e.setAmount(\n"
        "      e.getAmount() * 2);\n"
        "  }\n"
        "}",
        "LivingHurtEvent: ein Lebewesen bekommt Schaden.\n"
        "Hier machen Spieler doppelten Schaden.\n"
        "e.getEntity(): wer getroffen wird.\n"
        "e.getSource(): Ursache (Fall, Feuer, Angreifer ...). "
        "getEntity() an der Ursache ist der Angreifer, kann auch "
        "null sein.\n"
        "LivingDeathEvent: ein Lebewesen stirbt.",
        nullptr
    },
    {
        "Jeder Tick", nullptr,
        "@SubscribeEvent\n"
        "public static void tick(\n"
        "    TickEvent.PlayerTickEvent\n"
        "      e) {\n"
        "  Player p = e.player;\n"
        "  if (e.phase == TickEvent\n"
        "        .Phase.END\n"
        "      && !p.level()\n"
        "        .isClientSide()\n"
        "      && p.isInWater()) {\n"
        "    p.addEffect(new\n"
        "      MobEffectInstance(\n"
        "        MobEffects\n"
        "          .WATER_BREATHING,\n"
        "        40, 0));\n"
        "  }\n"
        "}",
        "Läuft für jeden Spieler 20-mal pro Sekunde, und zwar "
        "zweimal (phase START und END). Deshalb die Phase prüfen.\n"
        "Hier bekommt jeder Spieler im Wasser Unterwasseratmung.\n"
        "Vorsicht: Code im Tick muss schnell sein. Teure Sachen nur "
        "alle paar Ticks: if (p.tickCount % 20 == 0).",
        nullptr
    },
    {
        "Rechtsklick abfangen", nullptr,
        "@SubscribeEvent\n"
        "public static void klick(\n"
        "    PlayerInteractEvent\n"
        "      .RightClickBlock e) {\n"
        "  BlockState s = e.getLevel()\n"
        "    .getBlockState(e.getPos());\n"
        "  if (s.is(Blocks.CAKE)\n"
        "      && e.getEntity()\n"
        "        .isCrouching()) {\n"
        "    e.setCanceled(true);\n"
        "  }\n"
        "}",
        "RightClickBlock: Rechtsklick auf einen Block, mit welcher "
        "Hand (e.getHand()) und welchem Item (e.getItemStack()).\n"
        "Hier kann man beim Schleichen keinen Kuchen essen.\n"
        "Weitere: RightClickItem (in die Luft), LeftClickBlock, "
        "EntityInteract (auf ein Tier oder einen Villager).",
        nullptr
    },
    {
        "Mob-Drops ändern", nullptr,
        "@SubscribeEvent\n"
        "public static void drops(\n"
        "    LivingDropsEvent e) {\n"
        "  if (e.getEntity()\n"
        "      instanceof Zombie z) {\n"
        "    e.getDrops().add(\n"
        "      new ItemEntity(z.level(),\n"
        "        z.getX(), z.getY(),\n"
        "        z.getZ(), new ItemStack(\n"
        "          ModItems.RUBIN\n"
        "            .get())));\n"
        "  }\n"
        "}",
        "LivingDropsEvent: ein Lebewesen stirbt und lässt Sachen "
        "fallen. getDrops() ist die Liste der fallenden Items, man "
        "kann hinzufügen oder entfernen.\n"
        "Hier lässt jeder Zombie zusätzlich einen Rubin fallen.\n"
        "instanceof Zombie z prüft den Typ und legt gleich die "
        "Variable z an (ab Java 16).\n"
        "Saubere Alternative für Drops: Global Loot Modifiers (JSON).",
        nullptr
    },
    {
        "Eigener Befehl", nullptr,
        "@SubscribeEvent\n"
        "public static void befehle(\n"
        "    RegisterCommandsEvent e) {\n"
        "  e.getDispatcher().register(\n"
        "    Commands.literal(\"heilen\")\n"
        "      .requires(s ->\n"
        "        s.hasPermission(2))\n"
        "      .executes(c -> {\n"
        "        ServerPlayer p =\n"
        "          c.getSource()\n"
        "        .getPlayerOrException();\n"
        "        p.setHealth(\n"
        "          p.getMaxHealth());\n"
        "        return 1;\n"
        "      }));\n"
        "}",
        "Ergibt den Befehl /heilen.\n"
        "requires: nur für Operatoren (Stufe 2 = darf Cheats).\n"
        "executes: was passiert. return 1 heißt Erfolg.\n"
        "Befehle werden mit Brigadier gebaut, der Befehls-Bibliothek "
        "von Mojang.",
        nullptr
    },
    {
        "Befehl mit Argument", nullptr,
        "Commands.literal(\"springe\")\n"
        "  .then(Commands.argument(\n"
        "      \"hoehe\",\n"
        "      IntegerArgumentType\n"
        "        .integer(1, 100))\n"
        "    .executes(c -> {\n"
        "      int h =\n"
        "        IntegerArgumentType\n"
        "        .getInteger(c, \"hoehe\");\n"
        "      ServerPlayer p = c\n"
        "        .getSource()\n"
        "        .getPlayerOrException();\n"
        "      p.teleportTo(p.getX(),\n"
        "        p.getY() + h, p.getZ());\n"
        "      return 1;\n"
        "    }))",
        "/springe 10 teleportiert 10 Blöcke nach oben.\n"
        "then(...) hängt ein Argument an. Typen: "
        "IntegerArgumentType, StringArgumentType, BoolArgumentType, "
        "und von Minecraft z. B. EntityArgument.player(), "
        "BlockPosArgument.blockPos().\n"
        "Die Eingabe wird geprüft, bevor executes läuft. Im Chat "
        "erscheint sogar eine Vervollständigung.",
        nullptr
    },
    {
        "Tastenbelegung", nullptr,
        "public static final\n"
        "  KeyMapping TASTE =\n"
        "    new KeyMapping(\n"
        "      \"key.rubin.zauber\",\n"
        "      GLFW.GLFW_KEY_R,\n"
        "      \"key.categories.rubin\");\n"
        "\n"
        "// Mod-Bus, nur Client:\n"
        "@SubscribeEvent\n"
        "public static void tasten(\n"
        "    RegisterKeyMappingsEvent e) {\n"
        "  e.register(TASTE);\n"
        "}\n"
        "\n"
        "// Forge-Bus, nur Client:\n"
        "// in TickEvent.ClientTickEvent\n"
        "while (TASTE.consumeClick()) {\n"
        "  // Taste wurde gedrückt\n"
        "}",
        "Die Taste erscheint in den Steuerungs-Einstellungen und "
        "kann geändert werden. Namen in die lang-Datei.\n"
        "Tasten gibt es nur auf dem Client. Soll dabei auf dem "
        "Server etwas passieren, muss der Client ein Paket schicken "
        "(siehe Netzwerk).",
        nullptr
    },
    {
        "Event verhindern", nullptr,
        nullptr,
        "Viele Events kann man abbrechen: e.setCanceled(true). Dann "
        "passiert das, was gerade passieren wollte, nicht. Welche "
        "das sind, steht im Quellcode des Events (@Cancelable).\n"
        "Reihenfolge: @SubscribeEvent(priority = EventPriority.HIGH) "
        "läuft vor anderen Mods.\n"
        "receiveCanceled = true: die Methode wird auch aufgerufen, "
        "wenn eine andere Mod das Event schon abgebrochen hat.\n"
        "Faustregel: so wenig wie möglich abbrechen, sonst gibt es "
        "Ärger mit anderen Mods.",
        nullptr
    },
};
// INHALT-FORGE_EVENTS-ENDE

// FORTGESCHRITTEN (10)
// INHALT-FORGE_FORTGESCHRITTEN-ANFANG
static const Thema FORGE_FORTGESCHRITTEN[] =
{
    {
        "Eigener Sound", nullptr,
        "public static final\n"
        "  DeferredRegister<SoundEvent>\n"
        "    SOUNDS = DeferredRegister\n"
        "      .create(ForgeRegistries\n"
        "        .SOUND_EVENTS,\n"
        "        Rubin.MODID);\n"
        "\n"
        "public static final\n"
        "  RegistryObject<SoundEvent>\n"
        "    ZAUBER = SOUNDS.register(\n"
        "      \"zauber\", () ->\n"
        "      SoundEvent\n"
        "        .createVariableRangeEvent(\n"
        "          new ResourceLocation(\n"
        "            Rubin.MODID,\n"
        "            \"zauber\")));\n"
        "\n"
        "// abspielen:\n"
        "level.playSound(null, pos,\n"
        "  ZAUBER.get(),\n"
        "  SoundSource.PLAYERS,\n"
        "  1f, 1f);",
        "Dazu sounds.json und die .ogg-Datei (siehe RESSOURCEN).\n"
        "playSound mit null als Spieler auf dem Server: alle in der "
        "Nähe hören es.\n"
        "Die letzten Zahlen: Lautstärke und Tonhöhe (1 = normal).",
        nullptr
    },
    {
        "Effekte geben", nullptr,
        "player.addEffect(\n"
        "  new MobEffectInstance(\n"
        "    MobEffects.MOVEMENT_SPEED,\n"
        "    200, 1));\n"
        "\n"
        "player.removeEffect(\n"
        "  MobEffects.POISON);",
        "Gibt 200 Ticks (10 s) Schnelligkeit II (Stufe 1 = II, weil "
        "ab 0 gezählt).\n"
        "Andere: JUMP, NIGHT_VISION, INVISIBILITY, FIRE_RESISTANCE, "
        "DAMAGE_BOOST (Stärke), REGENERATION, GLOWING.\n"
        "Eigene Effekte: von MobEffect erben und in einem "
        "DeferredRegister für MOB_EFFECTS registrieren.",
        nullptr
    },
    {
        "Konfiguration", nullptr,
        "public class Config {\n"
        "  static final ForgeConfigSpec\n"
        "    .Builder B = new\n"
        "      ForgeConfigSpec.Builder();\n"
        "\n"
        "  public static final\n"
        "    ForgeConfigSpec.IntValue\n"
        "      REICHWEITE = B\n"
        "        .comment(\"Blöcke\")\n"
        "        .defineInRange(\n"
        "          \"reichweite\",\n"
        "          8, 1, 64);\n"
        "\n"
        "  public static final\n"
        "    ForgeConfigSpec SPEC =\n"
        "      B.build();\n"
        "}\n"
        "\n"
        "// im Konstruktor:\n"
        "ModLoadingContext.get()\n"
        "  .registerConfig(\n"
        "    ModConfig.Type.COMMON,\n"
        "    Config.SPEC);",
        "Erzeugt die Datei config/rubin-common.toml, in der Spieler "
        "Werte ändern können.\n"
        "Auslesen: Config.REICHWEITE.get()\n"
        "Typen: COMMON (überall), CLIENT (nur Client, z. B. "
        "Anzeige), SERVER (pro Welt, wird an Clients geschickt).",
        nullptr
    },
    {
        "Eigener Mob", nullptr,
        nullptr,
        "Ein Mob braucht mehrere Teile:\n"
        "1. Klasse, die z. B. von PathfinderMob oder Animal erbt. In "
        "registerGoals() bekommt er sein Verhalten (Goals): "
        "herumlaufen, angreifen, Spieler ansehen ...\n"
        "2. EntityType registrieren:\n"
        "EntityType.Builder.of(Rubinkaefer::new, "
        "MobCategory.CREATURE).sized(0.6f, 0.4f).build(\"rubinkaefer\")\n"
        "3. Attribute (Leben, Tempo) im EntityAttributeCreationEvent "
        "(Mod-Bus).\n"
        "4. Modell und Renderer (nur Client) im "
        "EntityRenderersEvent.RegisterRenderers. Modelle baut man in "
        "Blockbench und exportiert sie als Java.\n"
        "5. Optional ein Spawn-Ei: ForgeSpawnEggItem.\n"
        "Am Anfang einen Vanilla-Mob als Vorbild nehmen, z. B. Chicken.",
        nullptr
    },
    {
        "Netzwerk-Pakete", nullptr,
        nullptr,
        "Client und Server sind getrennt. Drückt der Spieler eine "
        "Taste (Client), muss der Server davon erfahren: Dafür "
        "schickt man ein Paket.\n"
        "In 1.20.1 mit SimpleChannel:\n"
        "- Kanal anlegen: NetworkRegistry.newSimpleChannel(...)\n"
        "- Paket-Klasse mit encode (Daten in einen Puffer "
        "schreiben), decode (lesen) und handle (was passiert).\n"
        "- registerMessage(...) für jede Paket-Klasse.\n"
        "- Senden: KANAL.sendToServer(new ZauberPaket()).\n"
        "In handle mit ctx.get().enqueueWork(...) arbeiten, dann "
        "läuft es im richtigen Thread.\n"
        "Wichtig: Der Server darf dem Client nicht blind glauben. "
        "Immer prüfen (Abstand, Item in der Hand, Cooldown), sonst "
        "kann man schummeln.",
        nullptr
    },
    {
        "Capabilities", nullptr,
        nullptr,
        "Capabilities hängen zusätzliche Fähigkeiten oder Daten an "
        "Dinge, ohne deren Klasse zu ändern.\n"
        "Forge hat fertige:\n"
        "- ForgeCapabilities.ITEM_HANDLER: Inventar (Trichter können "
        "hinein)\n"
        "- ForgeCapabilities.ENERGY: Energie (FE, wie in vielen "
        "Technik-Mods)\n"
        "- ForgeCapabilities.FLUID_HANDLER: Flüssigkeiten\n"
        "Ein BlockEntity bietet sie über getCapability an.\n"
        "Eigene Capabilities (z. B. Mana für jeden Spieler) hängt "
        "man im AttachCapabilitiesEvent an.\n"
        "In NeoForge ab 1.20.4 und Forge ab 1.21 wurde das System "
        "umgebaut. Anleitungen genau für 1.20.1 benutzen!",
        nullptr
    },
    {
        "Mixins", nullptr,
        nullptr,
        "Manches lässt sich mit Events nicht ändern. Mixins "
        "verändern dann direkt Minecraft-Methoden beim Laden: Code "
        "am Anfang oder Ende einer Methode einfügen (@Inject), "
        "Rückgabewerte ändern und mehr.\n"
        "Sehr mächtig, aber:\n"
        "- Fehler darin lassen das Spiel beim Start abstürzen.\n"
        "- Zwei Mods, die dieselbe Stelle ändern, vertragen sich oft "
        "nicht.\n"
        "Darum gilt: Erst nach einem Event suchen, Mixins nur, wenn "
        "es keins gibt.\n"
        "Forge 1.20.1 hat Mixin schon eingebaut, man braucht eine "
        "rubin.mixins.json und einen Eintrag in build.gradle.",
        nullptr
    },
    {
        "Access Transformer", nullptr,
        nullptr,
        "Manche Felder und Methoden von Minecraft sind private, und "
        "man kommt nicht an sie heran.\n"
        "Ein Access Transformer macht sie public:\n"
        "Datei src/main/resources/META-INF/accesstransformer.cfg, in "
        "build.gradle eingeschaltet.\n"
        "Eine Zeile pro Feld oder Methode: public, dann der volle "
        "Klassenname, dann der interne Name des Feldes (SRG-Name, "
        "sieht aus wie f_12345_).\n"
        "Den genauen Eintrag nicht von Hand suchen: Das "
        "Minecraft-Development-Plugin von IntelliJ erzeugt ihn per "
        "Rechtsklick auf das Feld → \"Copy AT Entry\".\n"
        "Nach Änderungen Gradle neu laden.",
        nullptr
    },
    {
        "GUI und Menüs", nullptr,
        nullptr,
        "Ein Block mit eigenem Fenster (wie ein Ofen) braucht:\n"
        "- Menu (Server und Client): welche Slots es gibt, "
        "Verbindung zum Inventar des BlockEntity. Registriert als "
        "MenuType.\n"
        "- Screen (nur Client): zeichnet das Hintergrundbild und "
        "Text. Wird im FMLClientSetupEvent mit "
        "MenuScreens.register(...) verbunden.\n"
        "- Hintergrundbild: assets/rubin/textures/gui/rubin_ofen.png "
        "(meist 256 × 256, das Fenster selbst 176 × 166).\n"
        "Öffnen auf dem Server mit NetworkHooks.openScreen(...).\n"
        "Vorbild: der Ofen (AbstractFurnaceMenu, FurnaceScreen).",
        nullptr
    },
    {
        "Gute Gewohnheiten", nullptr,
        nullptr,
        "- Git benutzen (z. B. mit GitHub): Jede funktionierende "
        "Version speichern.\n"
        "- Kleine Schritte: ein Item, testen, dann das nächste.\n"
        "- Klassen ordnen: ModItems, ModBlocks, ModEvents, ModSounds ...\n"
        "- Alle Texte über die lang-Datei.\n"
        "- Spiellogik nur auf dem Server, Client-Code getrennt.\n"
        "- Kein .get() von RegistryObject in static-Feldern.\n"
        "- Lizenz in mods.toml angeben (z. B. MIT), bevor du die Mod "
        "veröffentlichst.\n"
        "- Veröffentlichen: CurseForge oder Modrinth.",
        nullptr
    },
};
// INHALT-FORGE_FORTGESCHRITTEN-ENDE

// BEGRIFFE (44)
// INHALT-FORGE_BEGRIFFE-ANFANG
static const Karte FORGE_BEGRIFFE[] =
{
    { "Mod-Loader",
      "Programm, das Mods in Minecraft lädt: Forge, NeoForge, "
      "Fabric, Quilt" },
    { "MDK",
      "Mod Development Kit: Vorlage für eine neue Mod, mit Beispiel" },
    { "Mod-ID",
      "eindeutiger Name der Mod, nur klein, a-z, 0-9 und _, z. B. rubin" },
    { "mods.toml",
      "Datei mit Name, Version und Abhängigkeiten" },
    { "@Mod",
      "Annotation an der Hauptklasse der Mod, mit der Mod-ID" },
    { "Gradle",
      "Build-Werkzeug: kompiliert und baut die .jar" },
    { "runClient",
      "Gradle-Aufgabe: startet Minecraft mit der Mod zum Testen" },
    { "Registry",
      "Liste aller Dinge einer Art, z. B. aller Items" },
    { "DeferredRegister",
      "Forge-Hilfe zum Registrieren zur richtigen Zeit" },
    { "RegistryObject",
      "Platzhalter für etwas Registriertes, .get() liefert es" },
    { "ResourceLocation",
      "Name aus Namensraum und Pfad: rubin:rubin" },
    { "Mod-Bus",
      "Event-Bus für das Laden der Mod (Registrieren)" },
    { "Forge-Bus",
      "MinecraftForge.EVENT_BUS: Ereignisse im laufenden Spiel" },
    { "@SubscribeEvent",
      "markiert eine Methode, die bei einem Event aufgerufen wird" },
    { "Logische Seite",
      "Server (Spiellogik) oder Client (Anzeige). Prüfen mit "
      "level.isClientSide()" },
    { "Physische Seite",
      "Client (mit Fenster) oder Server (ohne Fenster)" },
    { "Tick",
      "ein Rechenschritt des Spiels, 20 pro Sekunde" },
    { "Level",
      "eine Welt (Oberwelt, Nether, End). Hieß früher World" },
    { "BlockPos",
      "Position eines Blocks: x, y, z" },
    { "BlockState",
      "Block mit Eigenschaften, z. B. Treppe nach Norden" },
    { "BlockEntity",
      "Zusatzdaten für einen Block, z. B. Truhe" },
    { "ItemStack",
      "Stapel im Inventar: Item, Anzahl und Zusatzdaten" },
    { "Entity",
      "alles, was sich frei bewegt: Mobs, Spieler, Pfeile, "
      "fallende Items" },
    { "NBT",
      "Speicherformat von Minecraft (CompoundTag)" },
    { "Component",
      "Text im Spiel: literal oder translatable" },
    { "lang-Datei",
      "JSON mit den Namen und Texten in einer Sprache, z. B. de_de.json" },
    { "assets",
      "Ordner für Texturen, Modelle, Sounds, Texte" },
    { "data",
      "Ordner für Rezepte, Loot Tables und Tags" },
    { "Blockstate-Datei",
      "JSON, das jedem Zustand eines Blocks ein Modell zuordnet" },
    { "Loot Table",
      "JSON, das festlegt, was ein Block, Mob oder eine Truhe droppt" },
    { "Tag",
      "Gruppe von Blöcken oder Items, z. B. logs" },
    { "Creative Tab",
      "Reiter im Kreativ-Inventar" },
    { "Datagen",
      "erzeugt JSON-Dateien mit Java (runData)" },
    { "Biome Modifier",
      "Forge-JSON, das Biomen etwas hinzufügt, z. B. ein Erz" },
    { "Capability",
      "angehängte Fähigkeit, z. B. Inventar, Energie oder Flüssigkeit" },
    { "Mixin",
      "ändert Minecraft-Code direkt beim Laden. Mächtig, aber riskant" },
    { "Access Transformer",
      "macht private Felder oder Methoden von Minecraft zugänglich" },
    { "Mappings",
      "lesbare Namen für Minecraft-Code (Mojmap)" },
    { "Obfuscation",
      "Verschleierung: Minecraft-Namen wie a, b, c im fertigen Spiel" },
    { "Vanilla",
      "das normale Minecraft ohne Mods" },
    { "NeoForge",
      "Abspaltung von Forge, Standard ab 1.21" },
    { "Fabric",
      "anderer, leichter Mod-Loader. Mods dafür laufen nicht mit Forge" },
    { "CurseForge / Modrinth",
      "Webseiten, auf denen man Mods findet" },
    { "Blockbench",
      "kostenloses Programm für Modelle und Texturen" },
};
// INHALT-FORGE_BEGRIFFE-ENDE

// MINECRAFT 26.3 (20)
// INHALT-FORGE_26-ANFANG
static const Thema FORGE_26[] =
{
    {
        "Was ist bei 26.x anders?", nullptr,
        nullptr,
        "Seit 2026 zählt Mojang die Versionen nach dem Jahr: 26.1, "
        "26.2, 26.3 ... (nach 1.21.11 kam 26.1).\n"
        "Unterschiede zu 1.20.1:\n"
        "- Java 25 statt Java 17.\n"
        "- Minecraft ist nicht mehr verschleiert, Mappings braucht "
        "man nicht mehr.\n"
        "- Forge hat ein neues Event-System (EventBus 7): jedes "
        "Event hat seinen eigenen BUS.\n"
        "- Items und Blöcke brauchen eine ID in ihren Properties "
        "(setId).\n"
        "- Viele JSON-Formate und Ordnernamen haben sich geändert.\n"
        "Code für 1.20.1 läuft also NICHT unverändert. Die "
        "Grundideen (Registrieren, Events, Client und Server, assets "
        "und data) sind aber gleich.",
        nullptr
    },
    {
        "Einrichten für 26.3", nullptr,
        nullptr,
        "1. JDK 25 installieren (z. B. Eclipse Temurin 25).\n"
        "2. Auf files.minecraftforge.net links 26.3 wählen und das "
        "\"Mdk\" herunterladen.\n"
        "3. Entpacken, in IntelliJ die build.gradle als Projekt "
        "öffnen, Gradle laden lassen. Das MDK benutzt ForgeGradle 7.\n"
        "4. Gradle-Aufgaben wie gewohnt: runClient, runServer, "
        "runData, build. Die fertige Mod liegt in build/libs.\n"
        "Zum Spielen: den Forge-Installer für 26.3 von derselben "
        "Seite (er braucht ein installiertes Java 25), dann die .jar "
        "in .minecraft/mods.\n"
        "Die Datei mit den Mod-Infos heißt weiter META-INF/mods.toml.",
        nullptr
    },
    {
        "Hauptklasse (Forge 26.3)", nullptr,
        "@Mod(Rubin.MODID)\n"
        "public final class Rubin {\n"
        "  public static final String\n"
        "      MODID = \"rubin\";\n"
        "\n"
        "  public Rubin(\n"
        "      FMLJavaModLoadingContext\n"
        "        context) {\n"
        "    var bus =\n"
        "      context.getModBusGroup();\n"
        "    ModItems.ITEMS\n"
        "        .register(bus);\n"
        "    ModBlocks.BLOCKS\n"
        "        .register(bus);\n"
        "    FMLCommonSetupEvent\n"
        "      .getBus(bus)\n"
        "      .addListener(this::setup);\n"
        "  }\n"
        "\n"
        "  private void setup(\n"
        "      FMLCommonSetupEvent e) {\n"
        "  }\n"
        "}",
        "Den Lade-Kontext bekommt man jetzt als Parameter im "
        "Konstruktor, daraus die \"BusGroup\" der Mod.\n"
        "Die Register werden an dieser BusGroup angemeldet.\n"
        "MinecraftForge.EVENT_BUS.register(this) gibt es nicht mehr "
        "(siehe Karte Events).",
        nullptr
    },
    {
        "Items registrieren", nullptr,
        "public static final\n"
        "  DeferredRegister<Item>\n"
        "    ITEMS = DeferredRegister\n"
        "      .create(ForgeRegistries\n"
        "        .ITEMS, Rubin.MODID);\n"
        "\n"
        "public static final\n"
        "  RegistryObject<Item> RUBIN =\n"
        "    ITEMS.register(\"rubin\",\n"
        "      () -> new Item(new\n"
        "        Item.Properties()\n"
        "          .setId(ITEMS\n"
        "            .key(\"rubin\"))\n"
        "          .stacksTo(16)));",
        "Fast wie in 1.20.1: DeferredRegister und RegistryObject "
        "gibt es bei Forge weiter.\n"
        "Neu: setId(ITEMS.key(\"rubin\")). Jedes Item muss seine ID in "
        "den Properties kennen, sonst stürzt das Spiel beim Start "
        "ab. Der Name in key(...) muss derselbe sein wie in "
        "register(...).\n"
        "Für eine eigene Klasse: () -> new Zauberstab(new "
        "Item.Properties().setId(ITEMS.key(\"stab\")))",
        nullptr
    },
    {
        "Blöcke registrieren", nullptr,
        "public static final\n"
        "  RegistryObject<Block>\n"
        "    RUBINBLOCK = BLOCKS.register(\n"
        "      \"rubinblock\", () ->\n"
        "      new Block(BlockBehaviour\n"
        "        .Properties.of()\n"
        "        .setId(BLOCKS\n"
        "          .key(\"rubinblock\"))\n"
        "        .strength(5f, 6f)\n"
        "        .requiresCorrectToolForDrops()));\n"
        "\n"
        "public static final\n"
        "  RegistryObject<Item>\n"
        "    RUBINBLOCK_ITEM =\n"
        "  ITEMS.register(\"rubinblock\",\n"
        "    () -> new BlockItem(\n"
        "      RUBINBLOCK.get(),\n"
        "      new Item.Properties()\n"
        "        .setId(ITEMS\n"
        "          .key(\"rubinblock\"))\n"
        "        .useBlockDescriptionPrefix()));",
        "Auch Blöcke brauchen setId, mit BLOCKS.key(...).\n"
        "Das BlockItem bekommt seine eigene ID aus ITEMS.key(...).\n"
        "useBlockDescriptionPrefix(): Das BlockItem benutzt den "
        "Namen block.rubin.rubinblock aus der lang-Datei.\n"
        "Properties.copy(...) heißt jetzt Properties.ofFullCopy(...).",
        nullptr
    },
    {
        "Essen in 26.3", nullptr,
        "() -> new Item(new\n"
        "  Item.Properties()\n"
        "    .setId(ITEMS\n"
        "      .key(\"rubinapfel\"))\n"
        "    .food(new FoodProperties\n"
        "      .Builder()\n"
        "      .nutrition(4)\n"
        "      .saturationModifier(0.6f)\n"
        "      .alwaysEdible()\n"
        "      .build()))",
        "saturationMod heißt jetzt saturationModifier, alwaysEat "
        "heißt alwaysEdible.\n"
        "Effekte beim Essen stehen nicht mehr in FoodProperties, "
        "sondern im Datenteil \"Consumable\" "
        "(DataComponents.CONSUMABLE) mit ApplyStatusEffectsConsumeEffect.",
        nullptr
    },
    {
        "Rechtsklick in 26.3", nullptr,
        "@Override\n"
        "public InteractionResult use(\n"
        "    Level lv, Player p,\n"
        "    InteractionHand h) {\n"
        "  if (!lv.isClientSide()) {\n"
        "    p.sendSystemMessage(\n"
        "      Component.literal(\n"
        "        \"Zack!\"));\n"
        "  }\n"
        "  return InteractionResult\n"
        "    .SUCCESS;\n"
        "}",
        "use gibt jetzt ein einfaches InteractionResult zurück, kein "
        "InteractionResultHolder mehr.\n"
        "Soll das Item in der Hand zu etwas anderem werden:\n"
        "InteractionResult.SUCCESS.heldItemTransformedTo(...)\n"
        "Cooldown einfacher über die Properties: .useCooldown(2) "
        "(Sekunden).\n"
        "Bei Blöcken heißt der Rechtsklick jetzt useWithoutItem "
        "(leere Hand) bzw. useItemOn (mit Item).",
        nullptr
    },
    {
        "Werkzeuge in 26.3", nullptr,
        "public static final\n"
        "  ToolMaterial RUBIN_MAT =\n"
        "    new ToolMaterial(\n"
        "      BlockTags\n"
        "        .INCORRECT_FOR_DIAMOND_TOOL,\n"
        "      1200, 8f, 3f, 15,\n"
        "      ModTags.RUBINE);\n"
        "\n"
        "() -> new Item(new\n"
        "  Item.Properties()\n"
        "    .setId(ITEMS\n"
        "      .key(\"rubinschwert\"))\n"
        "    .sword(RUBIN_MAT,\n"
        "      3, -2.4f))",
        "Tier und ForgeTier heißen jetzt ToolMaterial. Werte: welche "
        "Blöcke es NICHT abbauen kann (Tag), Haltbarkeit, Tempo, "
        "Schaden, Verzauberbarkeit, Reparatur-Items (Item-Tag).\n"
        "Schwerter, Spitzhacken und Co. sind normale Items mit "
        ".sword(...), .pickaxe(...) usw. in den Properties. Rüstung "
        "geht ähnlich mit .humanoidArmor(...).",
        nullptr
    },
    {
        "Identifier", nullptr,
        "Identifier id = Identifier\n"
        "  .fromNamespaceAndPath(\n"
        "    \"rubin\", \"rubin\");\n"
        "\n"
        "Identifier id2 =\n"
        "  Identifier.parse(\n"
        "    \"rubin:rubin\");",
        "ResourceLocation heißt seit 1.21.11 Identifier (auch bei "
        "Forge, weil Forge die Namen von Mojang benutzt).\n"
        "new ResourceLocation(...) gibt es nicht mehr. Man benutzt "
        "fromNamespaceAndPath, parse oder tryParse.\n"
        "Die Regeln bleiben gleich: rubin:rubin, nur kleine Buchstaben.",
        nullptr
    },
    {
        "Events in 26.3", nullptr,
        "// im Konstruktor oder einer\n"
        "// eigenen Methode:\n"
        "PlayerEvent\n"
        "  .PlayerLoggedInEvent.BUS\n"
        "  .addListener(e ->\n"
        "    e.getEntity()\n"
        "      .sendSystemMessage(\n"
        "        Component.literal(\n"
        "          \"Willkommen!\")));\n"
        "\n"
        "TickEvent.PlayerTickEvent\n"
        "  .Post.BUS.addListener(e -> {\n"
        "    Player p = e.player();\n"
        "    // jeden Tick nach dem\n"
        "    // Spieler-Update\n"
        "  });",
        "Neu in Forge (EventBus 7): Jedes Event hat sein eigenes "
        "BUS-Feld. Man meldet sich direkt dort an: "
        "Event.BUS.addListener(...).\n"
        "Viele Events sind jetzt records: Werte holt man mit "
        "Methoden wie e.getEntity() oder e.player().\n"
        "Tick-Events gibt es getrennt als .Pre und .Post statt einem "
        "Event mit phase.\n"
        "@Mod.EventBusSubscriber mit @SubscribeEvent (aus "
        "net.minecraftforge.eventbus.api.listener) geht weiterhin.",
        nullptr
    },
    {
        "Event abbrechen", nullptr,
        "BlockEvent.BreakEvent.BUS\n"
        "  .addListener(e -> {\n"
        "    if (e.getState().is(\n"
        "        Blocks.DIAMOND_ORE)) {\n"
        "      return true;  // abbrechen\n"
        "    }\n"
        "    return false;\n"
        "  });",
        "Abbrechbare Events (z. B. BreakEvent, LivingHurtEvent, "
        "LivingDropsEvent) haben einen CancellableEventBus.\n"
        "Statt e.setCanceled(true) gibt die Methode jetzt true "
        "zurück, um das Event abzubrechen, sonst false.\n"
        "Soll ein Listener immer abbrechen: BUS.addListener(true, e "
        "-> ...).\n"
        "Hier kann niemand mehr Diamanterz abbauen.",
        nullptr
    },
    {
        "Befehle in 26.3", nullptr,
        "RegisterCommandsEvent.BUS\n"
        "  .addListener(e ->\n"
        "    e.getDispatcher().register(\n"
        "      Commands.literal(\"heilen\")\n"
        "        .executes(c -> {\n"
        "          ServerPlayer p =\n"
        "            c.getSource()\n"
        "          .getPlayerOrException();\n"
        "          p.setHealth(\n"
        "            p.getMaxHealth());\n"
        "          return 1;\n"
        "        })));",
        "Befehle baut man weiter mit Brigadier wie in 1.20.1, nur "
        "die Anmeldung geht über RegisterCommandsEvent.BUS.\n"
        "Wer darf: .requires(...) mit den Berechtigungen der neuen "
        "Version (in der Minecraft-Klasse Commands nachsehen).",
        nullptr
    },
    {
        "Item-Aussehen in 26.3", nullptr,
        "{\n"
        "  \"model\": {\n"
        "    \"type\": \"minecraft:model\",\n"
        "    \"model\": \"rubin:item/rubin\"\n"
        "  }\n"
        "}",
        "Neu (seit 1.21.4): Jedes Item braucht zusätzlich eine "
        "\"Client-Item\"-Datei:\n"
        "assets/rubin/items/rubin.json (Ordner items, nicht models!)\n"
        "Sie zeigt auf das Modell in "
        "assets/rubin/models/item/rubin.json, das bleibt wie gehabt "
        "(parent item/generated, layer0).\n"
        "Fehlt die neue Datei, ist das Item lila-schwarz.",
        nullptr
    },
    {
        "Rezepte in 26.3", nullptr,
        "{\n"
        "  \"type\":\n"
        "    \"minecraft:crafting_shaped\",\n"
        "  \"pattern\": [\n"
        "    \"RRR\",\n"
        "    \"RRR\",\n"
        "    \"RRR\"\n"
        "  ],\n"
        "  \"key\": {\n"
        "    \"R\": \"rubin:rubin\"\n"
        "  },\n"
        "  \"result\": {\n"
        "    \"id\": \"rubin:rubinblock\",\n"
        "    \"count\": 1\n"
        "  }\n"
        "}",
        "Ordner jetzt in der Einzahl: data/rubin/recipe/\n"
        "Im key steht nur noch der Name (oder \"#minecraft:planks\" "
        "für ein Tag), kein {\"item\": ...} mehr.\n"
        "Im result heißt es \"id\" statt \"item\".",
        nullptr
    },
    {
        "Neue Ordnernamen", nullptr,
        nullptr,
        "Seit 1.21 heißen die Ordner unter data in der Einzahl:\n"
        "recipes → recipe\n"
        "loot_tables → loot_table\n"
        "tags/blocks → tags/block\n"
        "tags/items → tags/item\n"
        "advancements → advancement\n"
        "Also z. B.:\n"
        "data/rubin/loot_table/blocks/rubinblock.json\n"
        "data/minecraft/tags/block/mineable/pickaxe.json\n"
        "Liegt eine Datei im alten Ordner, wird sie einfach "
        "ignoriert, ohne Fehlermeldung.",
        nullptr
    },
    {
        "Item-Daten (Components)", nullptr,
        "public static final\n"
        "  DeferredRegister<\n"
        "    DataComponentType<?>> COMP\n"
        "  = DeferredRegister.create(\n"
        "    Registries\n"
        "      .DATA_COMPONENT_TYPE,\n"
        "    Rubin.MODID);\n"
        "\n"
        "public static final\n"
        "  RegistryObject<\n"
        "    DataComponentType<Integer>>\n"
        "  LADUNG = COMP.register(\n"
        "    \"ladung\", () ->\n"
        "    DataComponentType\n"
        "      .<Integer>builder()\n"
        "      .persistent(Codec.INT)\n"
        "      .networkSynchronized(\n"
        "        ByteBufCodecs.INT)\n"
        "      .build());\n"
        "\n"
        "// benutzen:\n"
        "int n = stack.getOrDefault(\n"
        "  LADUNG.get(), 0);\n"
        "stack.set(LADUNG.get(), n + 1);",
        "Statt NBT (getOrCreateTag) speichern ItemStacks ihre Daten "
        "jetzt in Data Components.\n"
        "Jede Art von Daten wird einmal registriert, mit einem Codec "
        "(zum Speichern) und einem StreamCodec (zum Senden). "
        "COMP.register(bus) im Konstruktor nicht vergessen.\n"
        "Minecraft hat viele fertige: DataComponents.DAMAGE, "
        "CUSTOM_NAME, MAX_STACK_SIZE ...",
        nullptr
    },
    {
        "Tasten in 26.3", nullptr,
        "public static final\n"
        "  KeyMapping TASTE =\n"
        "    new KeyMapping(\n"
        "      \"key.rubin.zauber\",\n"
        "      InputConstants.Type.KEYSYM,\n"
        "      GLFW.GLFW_KEY_R,\n"
        "      KeyMapping.Category.MISC);\n"
        "\n"
        "RegisterKeyMappingsEvent.BUS\n"
        "  .addListener(e ->\n"
        "    e.register(TASTE));",
        "Die Kategorie ist jetzt ein Objekt (KeyMapping.Category), "
        "kein Text mehr.\n"
        "Abfragen wie früher mit consumeClick, jetzt in "
        "TickEvent.ClientTickEvent.Post.\n"
        "Tasten nur im Client-Code anmelden.",
        nullptr
    },
    {
        "Konfiguration in 26.3", nullptr,
        "static final ForgeConfigSpec\n"
        "  .Builder B = new\n"
        "    ForgeConfigSpec.Builder();\n"
        "\n"
        "public static final\n"
        "  ForgeConfigSpec.IntValue\n"
        "    REICHWEITE = B\n"
        "      .defineInRange(\n"
        "        \"reichweite\",\n"
        "        8, 1, 64);\n"
        "\n"
        "static final ForgeConfigSpec\n"
        "  SPEC = B.build();\n"
        "\n"
        "// im Konstruktor:\n"
        "context.registerConfig(\n"
        "  ModConfig.Type.COMMON,\n"
        "  Config.SPEC);",
        "ForgeConfigSpec bleibt wie in 1.20.1.\n"
        "Angemeldet wird über den context aus dem Konstruktor der "
        "Hauptklasse, nicht mehr über ModLoadingContext.get().",
        nullptr
    },
    {
        "Und NeoForge?", nullptr,
        nullptr,
        "NeoForge ist eine Abspaltung von Forge. Für 26.3 gibt es "
        "beide. Mods laufen nur auf dem Loader, für den sie gebaut sind.\n"
        "Unterschiede bei NeoForge 26.3:\n"
        "- DeferredItem und DeferredBlock statt RegistryObject, mit "
        "Hilfen wie ITEMS.registerSimpleItem(\"rubin\", p -> "
        "p.stacksTo(16)), die setId selbst erledigen.\n"
        "- Konstruktor bekommt IEventBus und ModContainer, "
        "Spiel-Events über NeoForge.EVENT_BUS.\n"
        "- Datei neoforge.mods.toml statt mods.toml, Pakete "
        "net.neoforged statt net.minecraftforge.\n"
        "JSON-Dateien, Identifier, Components, Werkzeuge und Essen "
        "sind bei beiden gleich, weil das von Minecraft selbst kommt.\n"
        "Tipp: Eine Anleitung immer genau für deinen Loader UND "
        "deine Version nehmen.",
        nullptr
    },
    {
        "Was gleich bleibt", nullptr,
        nullptr,
        "- Java selbst: Klassen, Lambdas, Generics, Streams.\n"
        "- Mod-ID-Regeln, Ordner assets und data, lang-Dateien, "
        "Texturen (PNG 16 × 16), Block-Modelle und Blockstates.\n"
        "- Client und Server trennen, Logik nur auf dem Server.\n"
        "- Registrieren mit DeferredRegister zur richtigen Zeit.\n"
        "- Befehle mit Brigadier.\n"
        "- Gradle-Aufgaben runClient, runData, build.\n"
        "Tipp: Wenn eine Anleitung ResourceLocation, "
        "MinecraftForge.EVENT_BUS oder setCanceled benutzt, ist sie "
        "für eine alte Forge-Version.",
        nullptr
    },
};
// INHALT-FORGE_26-ENDE


// ============================================================
// MINECRAFT FORGE: Untermenü
// ============================================================

static void back_to_java(lv_event_t *event);
static void back_to_forge(lv_event_t *event);

// Die Lernkarten-Teile in der Reihenfolge im Menü. Die Begriffe
// (Karteikarten) stehen im Menü zwischen FORTGESCHRITTEN und 26.3.
static Lernstapel forge_stapel[] =
{
    { "EINRICHTEN", ANZAHL_VON(FORGE_EINRICHTEN), nullptr, nullptr, 0,
      "Tippen für die Lösung", 0, FORGE_EINRICHTEN },
    { "GRUNDLAGEN", ANZAHL_VON(FORGE_GRUNDLAGEN), nullptr, nullptr, 0,
      "Tippen für die Lösung", 0, FORGE_GRUNDLAGEN },
    { "ITEMS", ANZAHL_VON(FORGE_ITEMS), nullptr, nullptr, 0,
      "Tippen für die Lösung", 0, FORGE_ITEMS },
    { "BLÖCKE", ANZAHL_VON(FORGE_BLOECKE), nullptr, nullptr, 0,
      "Tippen für die Lösung", 0, FORGE_BLOECKE },
    { "RESSOURCEN", ANZAHL_VON(FORGE_RESSOURCEN), nullptr, nullptr, 0,
      "Tippen für die Lösung", 0, FORGE_RESSOURCEN },
    { "EVENTS UND BEFEHLE", ANZAHL_VON(FORGE_EVENTS), nullptr, nullptr, 0,
      "Tippen für die Lösung", 0, FORGE_EVENTS },
    { "FORTGESCHRITTEN", ANZAHL_VON(FORGE_FORTGESCHRITTEN), nullptr, nullptr, 0,
      "Tippen für die Lösung", 0, FORGE_FORTGESCHRITTEN },
    { "MINECRAFT 26.3", ANZAHL_VON(FORGE_26), nullptr, nullptr, 0,
      "Tippen für die Lösung", 0, FORGE_26 },
};
constexpr int FORGE_TEILE = ANZAHL_VON(forge_stapel);
constexpr int TEIL_26 = FORGE_TEILE - 1;   // steht im Menü nach den Begriffen

static uint16_t begriffe_reihenfolge[ANZAHL_VON(FORGE_BEGRIFFE)];
static uint8_t  begriffe_gewusst[(ANZAHL_VON(FORGE_BEGRIFFE) + 7) / 8];

// Titel, Karten, Anzahl, Reihenfolge, Gewusst, Name im Flash,
// umkehrbar, Vorderseite als Code, dann Startwerte
static Stapel begriffe_stapel = { "BEGRIFFE", FORGE_BEGRIFFE, ANZAHL_VON(FORGE_BEGRIFFE),
                                  begriffe_reihenfolge, begriffe_gewusst, "g_forge",
                                  false, false, 0, false, false, false };

// Menü-Nummer -> Lernkarten-Teil, -1 = Begriffe
static int forge_teil(int nummer)
{
    if (nummer < TEIL_26) return nummer;
    if (nummer == TEIL_26) return -1;
    return TEIL_26;
}

static void forge_eintrag_clicked(lv_event_t *event)
{
    int teil = forge_teil(menu_nummer(event));
    if (teil < 0)
        show_karten(begriffe_stapel, back_to_forge);
    else
        show_lernkarten(forge_stapel[teil], back_to_forge);
}


// Suchliste: alle Lernkarten der Teile hintereinander, dann die Begriffe
static int forge_anzahl()
{
    int n = 0;
    for (int t = 0; t < FORGE_TEILE; t++) n += forge_stapel[t].anzahl;
    return n;
}

// Nummer i in der Suchliste -> Teil und Karte darin
static void forge_finden(int i, int *teil, int *karte)
{
    int t = 0;
    while (t < FORGE_TEILE - 1 && i >= forge_stapel[t].anzahl)
    {
        i -= forge_stapel[t].anzahl;
        t++;
    }
    *teil = t;
    *karte = i;
}

static void forge_text(int i, const char **a, const char **b)
{
    int t, k;
    forge_finden(i, &t, &k);
    *a = forge_stapel[t].themen[k].titel;
    *b = forge_stapel[t].titel;
}

static void forge_oeffnen(int i, lv_event_cb_t z)
{
    int t, k;
    forge_finden(i, &t, &k);
    forge_stapel[t].current = k;
    show_lernkarten(forge_stapel[t], z);
}

static int  begriff_anzahl() { return ANZAHL_VON(FORGE_BEGRIFFE); }
static void begriff_text(int i, const char **a, const char **b)
{
    *a = FORGE_BEGRIFFE[i].vorne;
    *b = FORGE_BEGRIFFE[i].hinten;
}
static void begriff_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(begriffe_stapel, i, z); }

static const ListenQuelle FORGE_QUELLEN[] =
{
    { forge_anzahl,   forge_text,   forge_oeffnen },
    { begriff_anzahl, begriff_text, begriff_oeffnen },
};

static Liste forge_liste = { "MINECRAFT FORGE", FORGE_QUELLEN, ANZAHL_VON(FORGE_QUELLEN),
                             back_to_forge, "", 0 };

static void forge_suche_clicked(lv_event_t *event) { show_liste(forge_liste); }


static void show_forge()
{
    lv_obj_t *screen = create_page("MINECRAFT FORGE", back_to_java);

    constexpr int ANZAHL = FORGE_TEILE + 1;   // + Begriffe
    static char text[ANZAHL][32];
    MenuEintrag eintraege[ANZAHL];
    for (int i = 0; i < ANZAHL; i++)
    {
        int teil = forge_teil(i);
        if (teil < 0)
            snprintf(text[i], sizeof(text[i]), "BEGRIFFE (%d)", ANZAHL_VON(FORGE_BEGRIFFE));
        else
            snprintf(text[i], sizeof(text[i]), "%s (%d)", forge_stapel[teil].titel,
                     forge_stapel[teil].anzahl);
        eintraege[i] = { text[i], forge_eintrag_clicked };
    }
    create_menu_buttons(screen, eintraege, ANZAHL);
    create_such_button(screen, forge_suche_clicked);

    show_screen(screen);
}

static void back_to_forge(lv_event_t *event) { show_forge(); }


// ============================================================
// JAVA: Untermenü und Seiten
// ============================================================

static uint16_t befehle_reihenfolge[ANZAHL_VON(BEFEHLE)];
static uint8_t  befehle_gewusst[(ANZAHL_VON(BEFEHLE) + 7) / 8];

static Stapel befehle_stapel = { "BEFEHLE", BEFEHLE, ANZAHL_VON(BEFEHLE),
                                 befehle_reihenfolge, befehle_gewusst, "g_java",
                                 false, true, 0, false, false, false };

static Lernstapel themen_stapel = { "THEMEN", ANZAHL_VON(THEMEN), nullptr,
                                    nullptr, 0, "Tippen für die Lösung", 0, THEMEN };
static Lernstapel quiz_stapel   = { "QUIZ", ANZAHL_VON(QUIZ), nullptr,
                                    nullptr, 0, "Tippen für die Lösung", 0, QUIZ };

static void back_to_java(lv_event_t *event) { show_java(); }

static void befehle_clicked(lv_event_t *event) { show_karten(befehle_stapel, back_to_java); }
static void themen_clicked(lv_event_t *event)  { show_lernkarten(themen_stapel, back_to_java); }
static void quiz_clicked(lv_event_t *event)    { show_lernkarten(quiz_stapel, back_to_java); }
static void forge_clicked(lv_event_t *event)   { show_forge(); }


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

static const ListenQuelle JAVA_QUELLEN[] =
{
    { bef_anzahl,   bef_text,   bef_oeffnen },
    { thema_anzahl, thema_text, thema_oeffnen },
    { quiz_anzahl,  quiz_text,  quiz_oeffnen },
};

static Liste java_liste = { "JAVA", JAVA_QUELLEN, ANZAHL_VON(JAVA_QUELLEN),
                            back_to_java, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(java_liste); }


void show_java()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("JAVA");

    char text[4][32];
    snprintf(text[0], sizeof(text[0]), "BEFEHLE (%d)", ANZAHL_VON(BEFEHLE));
    snprintf(text[1], sizeof(text[1]), "THEMEN (%d)", ANZAHL_VON(THEMEN));
    snprintf(text[2], sizeof(text[2]), "QUIZ (%d)", ANZAHL_VON(QUIZ));
    snprintf(text[3], sizeof(text[3]), "MINECRAFT FORGE (%d)", forge_anzahl() + ANZAHL_VON(FORGE_BEGRIFFE));

    const MenuEintrag eintraege[] =
    {
        { text[0], befehle_clicked },
        { text[1], themen_clicked },
        { text[2], quiz_clicked },
        { text[3], forge_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void java_fortschritt_zuruecksetzen()
{
    stapel_zuruecksetzen(befehle_stapel);
    stapel_zuruecksetzen(begriffe_stapel);
    themen_stapel.current = 0;
    quiz_stapel.current   = 0;
    for (int t = 0; t < FORGE_TEILE; t++) forge_stapel[t].current = 0;
}

void java_gewusst_loeschen()
{
    stapel_gewusst_loeschen(befehle_stapel);
    stapel_gewusst_loeschen(begriffe_stapel);
}

int java_anzahl_gewusst()
{
    return stapel_anzahl_gewusst(befehle_stapel) + stapel_anzahl_gewusst(begriffe_stapel);
}

int anzahl_java()
{
    return ANZAHL_VON(BEFEHLE) + ANZAHL_VON(THEMEN) + ANZAHL_VON(QUIZ) +
           forge_anzahl() + ANZAHL_VON(FORGE_BEGRIFFE);
}
