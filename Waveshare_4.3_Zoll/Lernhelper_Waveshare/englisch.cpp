// ============================================================
// ENGLISCH
//
// Untermenü mit vier Bereichen, aufgebaut wie Spanisch:
//
//   +--------------------------------+
//   | <          ENGLISCH       [Q]  |
//   |   +------------------------+   |
//   |   |    VOKABELN (959)      |   |
//   |   +------------------------+   |
//   |   |    SÄTZE (182)         |   |
//   |   +------------------------+   |
//   |   |    GRAMMATIK (41)      |   |
//   |   +------------------------+   |
//   |   |    VOKABEL-QUIZ        |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// Vokabeln und Sätze sind Karteikarten: Die Karte zeigt das
// Englische, Antippen deckt das Deutsche auf (karten.cpp).
// Das Vokabel-Quiz zeigt ein Wort und vier Übersetzungen zur
// Auswahl (auswahl.cpp). Die Lupe oben rechts öffnet eine
// Suchliste mit allen Vokabeln, Sätzen und Grammatik-Themen.
//
// Neue Karten immer HINTEN anfügen: Gespeichert wird pro Karte
// nur ein Bit "gewusst", in der Reihenfolge der Liste.
// ============================================================

#include <stdio.h>
#include "screens.h"


// ------------------------------------------------------------
// Inhalte: Vokabeln
// ------------------------------------------------------------
//
// { "Englisch", "Deutsch" }

static const Karte VOKABELN[] =
{
// INHALT-VOKABELN-ANFANG
    // --- Begrüßung und Höflichkeit ---------------------
    { "hello",                 "hallo" },
    { "hi",                    "hallo, hi" },
    { "good morning",          "guten Morgen" },
    { "good afternoon",        "guten Tag (nachmittags)" },
    { "good evening",          "guten Abend" },
    { "good night",            "gute Nacht" },
    { "goodbye",               "auf Wiedersehen" },
    { "bye",                   "tschüss" },
    { "see you later",         "bis später" },
    { "see you soon",          "bis bald" },
    { "please",                "bitte (bei einer Bitte)" },
    { "thank you",             "danke" },
    { "thanks a lot",          "vielen Dank" },
    { "you're welcome",        "gern geschehen, bitte" },
    { "sorry",                 "Entschuldigung, tut mir leid" },
    { "excuse me",             "entschuldigen Sie" },
    { "yes",                   "ja" },
    { "no",                    "nein" },
    { "of course",             "natürlich" },
    { "welcome",               "willkommen" },
    { "nice to meet you",      "freut mich" },
    { "How are you?",          "Wie geht es dir?" },
    { "I'm fine",              "mir geht es gut" },
    { "cheers",                "prost; danke (UK)" },
    { "Mr",                    "Herr (Anrede)" },
    { "Mrs",                   "Frau (verheiratet)" },
    { "Ms",                    "Frau (allgemein)" },

    // --- Zahlen ----------------------------------------
    { "zero",                  "null" },
    { "one",                   "eins" },
    { "two",                   "zwei" },
    { "three",                 "drei" },
    { "four",                  "vier" },
    { "five",                  "fünf" },
    { "six",                   "sechs" },
    { "seven",                 "sieben" },
    { "eight",                 "acht" },
    { "nine",                  "neun" },
    { "ten",                   "zehn" },
    { "eleven",                "elf" },
    { "twelve",                "zwölf" },
    { "thirteen",              "dreizehn" },
    { "fourteen",              "vierzehn" },
    { "fifteen",               "fünfzehn" },
    { "sixteen",               "sechzehn" },
    { "seventeen",             "siebzehn" },
    { "eighteen",              "achtzehn" },
    { "nineteen",              "neunzehn" },
    { "twenty",                "zwanzig" },
    { "thirty",                "dreißig" },
    { "forty",                 "vierzig" },
    { "fifty",                 "fünfzig" },
    { "sixty",                 "sechzig" },
    { "seventy",               "siebzig" },
    { "eighty",                "achtzig" },
    { "ninety",                "neunzig" },
    { "hundred",               "hundert" },
    { "thousand",              "tausend" },
    { "million",               "Million" },
    { "first",                 "erste(r)" },
    { "second",                "zweite(r); die Sekunde" },
    { "third",                 "dritte(r)" },
    { "half",                  "halb; die Hälfte" },
    { "quarter",               "das Viertel" },
    { "number",                "die Zahl, die Nummer" },

    // --- Farben ----------------------------------------
    { "red",                   "rot" },
    { "blue",                  "blau" },
    { "green",                 "grün" },
    { "yellow",                "gelb" },
    { "orange",                "orange; die Orange" },
    { "black",                 "schwarz" },
    { "white",                 "weiß" },
    { "grey",                  "grau (UK)" },
    { "brown",                 "braun" },
    { "pink",                  "rosa, pink" },
    { "purple",                "lila" },
    { "light blue",            "hellblau" },
    { "dark green",            "dunkelgrün" },
    { "colour",                "die Farbe (UK)" },

    // --- Familie und Menschen --------------------------
    { "family",                "die Familie" },
    { "mother",                "die Mutter" },
    { "father",                "der Vater" },
    { "parents",               "die Eltern" },
    { "son",                   "der Sohn" },
    { "daughter",              "die Tochter" },
    { "brother",               "der Bruder" },
    { "sister",                "die Schwester" },
    { "siblings",              "die Geschwister" },
    { "grandmother",           "die Großmutter" },
    { "grandfather",           "der Großvater" },
    { "uncle",                 "der Onkel" },
    { "aunt",                  "die Tante" },
    { "cousin",                "der Cousin, die Cousine" },
    { "husband",               "der Ehemann" },
    { "wife",                  "die Ehefrau" },
    { "child",                 "das Kind" },
    { "children",              "die Kinder" },
    { "baby",                  "das Baby" },
    { "man",                   "der Mann" },
    { "woman",                 "die Frau" },
    { "boy",                   "der Junge" },
    { "girl",                  "das Mädchen" },
    { "friend",                "der Freund, die Freundin" },
    { "boyfriend",             "der (feste) Freund" },
    { "girlfriend",            "die (feste) Freundin" },
    { "neighbour",             "der Nachbar (UK)" },
    { "people",                "die Leute, die Menschen" },
    { "person",                "die Person" },

    // --- Körper ----------------------------------------
    { "body",                  "der Körper" },
    { "head",                  "der Kopf" },
    { "hair",                  "die Haare" },
    { "face",                  "das Gesicht" },
    { "eye",                   "das Auge" },
    { "ear",                   "das Ohr" },
    { "nose",                  "die Nase" },
    { "mouth",                 "der Mund" },
    { "tooth",                 "der Zahn" },
    { "teeth",                 "die Zähne" },
    { "neck",                  "der Hals" },
    { "shoulder",              "die Schulter" },
    { "arm",                   "der Arm" },
    { "hand",                  "die Hand" },
    { "finger",                "der Finger" },
    { "leg",                   "das Bein" },
    { "knee",                  "das Knie" },
    { "foot",                  "der Fuß" },
    { "feet",                  "die Füße" },
    { "back",                  "der Rücken; zurück" },
    { "stomach",               "der Bauch, der Magen" },
    { "heart",                 "das Herz" },
    { "skin",                  "die Haut" },
    { "blood",                 "das Blut" },

    // --- Gesundheit ------------------------------------
    { "health",                "die Gesundheit" },
    { "healthy",               "gesund" },
    { "ill",                   "krank (UK)" },
    { "sick",                  "krank" },
    { "pain",                  "der Schmerz" },
    { "headache",              "die Kopfschmerzen" },
    { "toothache",             "die Zahnschmerzen" },
    { "cold",                  "die Erkältung; kalt" },
    { "fever",                 "das Fieber" },
    { "cough",                 "der Husten" },
    { "injury",                "die Verletzung" },
    { "to hurt",               "wehtun, verletzen" },
    { "doctor",                "der Arzt, die Ärztin" },
    { "nurse",                 "die Krankenpflegerin" },
    { "hospital",              "das Krankenhaus" },
    { "medicine",              "das Medikament" },
    { "pharmacy",              "die Apotheke" },
    { "appointment",           "der Termin" },
    { "ambulance",             "der Krankenwagen" },
    { "emergency",             "der Notfall" },

    // --- Essen und Trinken -----------------------------
    { "food",                  "das Essen" },
    { "drink",                 "das Getränk" },
    { "water",                 "das Wasser" },
    { "bread",                 "das Brot" },
    { "butter",                "die Butter" },
    { "cheese",                "der Käse" },
    { "egg",                   "das Ei" },
    { "milk",                  "die Milch" },
    { "coffee",                "der Kaffee" },
    { "tea",                   "der Tee" },
    { "juice",                 "der Saft" },
    { "sugar",                 "der Zucker" },
    { "salt",                  "das Salz" },
    { "pepper",                "der Pfeffer; die Paprika" },
    { "meat",                  "das Fleisch" },
    { "chicken",               "das Huhn, das Hähnchen" },
    { "fish",                  "der Fisch" },
    { "rice",                  "der Reis" },
    { "potato",                "die Kartoffel" },
    { "chips",                 "Pommes (UK); Chips (US)" },
    { "crisps",                "die Kartoffelchips (UK)" },
    { "vegetables",            "das Gemüse" },
    { "fruit",                 "das Obst" },
    { "apple",                 "der Apfel" },
    { "banana",                "die Banane" },
    { "strawberry",            "die Erdbeere" },
    { "tomato",                "die Tomate" },
    { "onion",                 "die Zwiebel" },
    { "salad",                 "der Salat" },
    { "soup",                  "die Suppe" },
    { "cake",                  "der Kuchen" },
    { "biscuit",               "der Keks (UK)" },
    { "sandwich",              "das belegte Brot" },
    { "breakfast",             "das Frühstück" },
    { "lunch",                 "das Mittagessen" },
    { "dinner",                "das Abendessen" },
    { "snack",                 "der Imbiss, der Snack" },
    { "bill",                  "die Rechnung (UK)" },
    { "menu",                  "die Speisekarte; das Menü" },
    { "waiter",                "der Kellner" },
    { "hungry",                "hungrig" },
    { "thirsty",               "durstig" },
    { "delicious",             "lecker" },

    // --- Kleidung --------------------------------------
    { "clothes",               "die Kleidung" },
    { "shirt",                 "das Hemd" },
    { "T-shirt",               "das T-Shirt" },
    { "trousers",              "die Hose (UK)" },
    { "pants",                 "die Hose (US)" },
    { "jeans",                 "die Jeans" },
    { "skirt",                 "der Rock" },
    { "dress",                 "das Kleid" },
    { "jumper",                "der Pullover (UK)" },
    { "jacket",                "die Jacke" },
    { "coat",                  "der Mantel" },
    { "shoes",                 "die Schuhe" },
    { "trainers",              "die Turnschuhe (UK)" },
    { "socks",                 "die Socken" },
    { "hat",                   "der Hut" },
    { "cap",                   "die Mütze, die Kappe" },
    { "scarf",                 "der Schal" },
    { "gloves",                "die Handschuhe" },
    { "belt",                  "der Gürtel" },
    { "pocket",                "die Tasche (an Kleidung)" },
    { "size",                  "die Größe" },
    { "to wear",               "tragen (Kleidung)" },
    { "to put on",             "anziehen" },
    { "to take off",           "ausziehen; abheben" },

    // --- Zu Hause --------------------------------------
    { "house",                 "das Haus" },
    { "flat",                  "die Wohnung (UK); flach" },
    { "apartment",             "die Wohnung (US)" },
    { "home",                  "das Zuhause" },
    { "room",                  "das Zimmer, der Raum" },
    { "kitchen",               "die Küche" },
    { "bathroom",              "das Badezimmer" },
    { "bedroom",               "das Schlafzimmer" },
    { "living room",           "das Wohnzimmer" },
    { "garden",                "der Garten" },
    { "door",                  "die Tür" },
    { "window",                "das Fenster" },
    { "wall",                  "die Wand" },
    { "floor",                 "der Boden; die Etage" },
    { "ceiling",               "die Decke (Zimmer)" },
    { "stairs",                "die Treppe" },
    { "roof",                  "das Dach" },
    { "table",                 "der Tisch; die Tabelle" },
    { "chair",                 "der Stuhl" },
    { "bed",                   "das Bett" },
    { "sofa",                  "das Sofa" },
    { "cupboard",              "der Schrank" },
    { "shelf",                 "das Regal" },
    { "lamp",                  "die Lampe" },
    { "fridge",                "der Kühlschrank" },
    { "oven",                  "der Backofen" },
    { "washing machine",       "die Waschmaschine" },
    { "key",                   "der Schlüssel; die Taste" },
    { "rubbish",               "der Müll (UK)" },

    // --- Schule ----------------------------------------
    { "school",                "die Schule" },
    { "teacher",               "der Lehrer, die Lehrerin" },
    { "pupil",                 "der Schüler (UK)" },
    { "student",               "der Student; Schüler (US)" },
    { "class",                 "die Klasse; die Stunde" },
    { "classroom",             "das Klassenzimmer" },
    { "lesson",                "die Schulstunde" },
    { "homework",              "die Hausaufgaben" },
    { "exam",                  "die Prüfung" },
    { "test",                  "der Test, die Klassenarbeit" },
    { "mark",                  "die Note (UK)" },
    { "grade",                 "die Note (US); Klasse" },
    { "subject",               "das Schulfach; das Thema" },
    { "maths",                 "Mathe (UK)" },
    { "English",               "Englisch" },
    { "German",                "Deutsch" },
    { "history",               "Geschichte" },
    { "biology",               "Biologie" },
    { "physics",               "Physik" },
    { "chemistry",             "Chemie" },
    { "art",                   "Kunst" },
    { "PE",                    "Sport (Schulfach)" },
    { "timetable",             "der Stundenplan, Fahrplan" },
    { "break",                 "die Pause" },
    { "book",                  "das Buch" },
    { "exercise book",         "das Schulheft" },
    { "pen",                   "der Kuli, der Füller" },
    { "pencil",                "der Bleistift" },
    { "rubber",                "der Radiergummi" },
    { "ruler",                 "das Lineal" },
    { "calculator",            "der Taschenrechner" },
    { "dictionary",            "das Wörterbuch" },
    { "page",                  "die Seite" },
    { "word",                  "das Wort" },
    { "sentence",              "der Satz" },
    { "question",              "die Frage" },
    { "answer",                "die Antwort" },
    { "mistake",               "der Fehler" },
    { "to learn",              "lernen" },
    { "to teach",              "unterrichten, lehren" },

    // --- Arbeit und Berufe -----------------------------
    { "work",                  "die Arbeit" },
    { "job",                   "die Stelle, der Job" },
    { "company",               "die Firma" },
    { "office",                "das Büro" },
    { "boss",                  "der Chef, die Chefin" },
    { "colleague",             "der Kollege, die Kollegin" },
    { "customer",              "der Kunde, die Kundin" },
    { "meeting",               "die Besprechung" },
    { "salary",                "das Gehalt" },
    { "apprenticeship",        "die Ausbildung (Lehre)" },
    { "apprentice",            "der Azubi, Lehrling" },
    { "trainee",               "der Praktikant, Azubi" },
    { "internship",            "das Praktikum" },
    { "application",           "die Bewerbung; App" },
    { "interview",             "das Interview, Gespräch" },
    { "CV",                    "der Lebenslauf" },
    { "experience",            "die Erfahrung" },
    { "skill",                 "die Fähigkeit" },
    { "task",                  "die Aufgabe" },
    { "deadline",              "die Frist, der Abgabetermin" },
    { "shift",                 "die Schicht" },
    { "workshop",              "die Werkstatt" },
    { "factory",               "die Fabrik" },
    { "engineer",              "der Ingenieur" },
    { "electrician",           "der Elektriker" },
    { "mechanic",              "der Mechaniker" },
    { "technician",            "der Techniker" },
    { "programmer",            "der Programmierer" },
    { "developer",             "der Entwickler" },
    { "cook",                  "der Koch; kochen" },
    { "police officer",        "der Polizist" },
    { "firefighter",           "der Feuerwehrmann" },
    { "farmer",                "der Bauer, Landwirt" },
    { "shop assistant",        "der Verkäufer (im Laden)" },

    // --- Stadt und Verkehr -----------------------------
    { "city",                  "die (große) Stadt" },
    { "town",                  "die (kleine) Stadt" },
    { "village",               "das Dorf" },
    { "street",                "die Straße" },
    { "road",                  "die Straße (Landstraße)" },
    { "corner",                "die Ecke" },
    { "crossroads",            "die Kreuzung" },
    { "traffic lights",        "die Ampel" },
    { "bridge",                "die Brücke" },
    { "square",                "der Platz; quadratisch" },
    { "building",              "das Gebäude" },
    { "shop",                  "der Laden" },
    { "supermarket",           "der Supermarkt" },
    { "bank",                  "die Bank (Geld)" },
    { "post office",           "die Post" },
    { "church",                "die Kirche" },
    { "park",                  "der Park" },
    { "library",               "die Bibliothek" },
    { "museum",                "das Museum" },
    { "cinema",                "das Kino" },
    { "restaurant",            "das Restaurant" },
    { "car",                   "das Auto" },
    { "bus",                   "der Bus" },
    { "bus stop",              "die Bushaltestelle" },
    { "train",                 "der Zug" },
    { "station",               "der Bahnhof" },
    { "underground",           "die U-Bahn (UK)" },
    { "tram",                  "die Straßenbahn" },
    { "bike",                  "das Fahrrad" },
    { "lorry",                 "der Lastwagen (UK)" },
    { "truck",                 "der Lastwagen (US)" },
    { "traffic",               "der Verkehr" },
    { "traffic jam",           "der Stau" },
    { "car park",              "der Parkplatz (UK)" },
    { "petrol",                "das Benzin (UK)" },
    { "ticket",                "die Fahrkarte, das Ticket" },
    { "left",                  "links" },
    { "right",                 "rechts; richtig" },
    { "straight on",           "geradeaus" },

    // --- Reisen ----------------------------------------
    { "travel",                "das Reisen; reisen" },
    { "trip",                  "der Ausflug, die Reise" },
    { "journey",               "die (lange) Fahrt, Reise" },
    { "holiday",               "der Urlaub (UK); Feiertag" },
    { "vacation",              "der Urlaub (US)" },
    { "airport",               "der Flughafen" },
    { "plane",                 "das Flugzeug" },
    { "flight",                "der Flug" },
    { "passport",              "der Reisepass" },
    { "luggage",               "das Gepäck" },
    { "suitcase",              "der Koffer" },
    { "backpack",              "der Rucksack" },
    { "hotel",                 "das Hotel" },
    { "reservation",           "die Reservierung" },
    { "to book",               "buchen, reservieren" },
    { "single room",           "das Einzelzimmer" },
    { "double room",           "das Doppelzimmer" },
    { "reception",             "die Rezeption" },
    { "map",                   "die Landkarte, der Stadtplan" },
    { "sightseeing",           "Besichtigungen" },
    { "tourist",               "der Tourist" },
    { "abroad",                "im Ausland, ins Ausland" },
    { "country",               "das Land" },
    { "border",                "die Grenze" },
    { "departure",             "die Abfahrt, der Abflug" },
    { "arrival",               "die Ankunft" },
    { "delay",                 "die Verspätung" },
    { "platform",              "das Gleis, der Bahnsteig" },
    { "gate",                  "das Gate, das Tor" },
    { "return ticket",         "die Rückfahrkarte" },

    // --- Natur und Wetter ------------------------------
    { "weather",               "das Wetter" },
    { "sun",                   "die Sonne" },
    { "rain",                  "der Regen" },
    { "snow",                  "der Schnee" },
    { "wind",                  "der Wind" },
    { "cloud",                 "die Wolke; die Cloud" },
    { "storm",                 "der Sturm, das Gewitter" },
    { "fog",                   "der Nebel" },
    { "sunny",                 "sonnig" },
    { "rainy",                 "regnerisch" },
    { "cloudy",                "bewölkt" },
    { "windy",                 "windig" },
    { "hot",                   "heiß" },
    { "warm",                  "warm" },
    { "cool",                  "kühl; cool" },
    { "temperature",           "die Temperatur" },
    { "degree",                "das Grad" },
    { "nature",                "die Natur" },
    { "tree",                  "der Baum" },
    { "flower",                "die Blume" },
    { "grass",                 "das Gras" },
    { "forest",                "der Wald" },
    { "mountain",              "der Berg" },
    { "hill",                  "der Hügel" },
    { "river",                 "der Fluss" },
    { "lake",                  "der See" },
    { "sea",                   "das Meer" },
    { "beach",                 "der Strand" },
    { "island",                "die Insel" },
    { "sky",                   "der Himmel" },
    { "earth",                 "die Erde; Schutzleiter (UK)" },
    { "moon",                  "der Mond" },
    { "star",                  "der Stern" },

    // --- Tiere -----------------------------------------
    { "animal",                "das Tier" },
    { "dog",                   "der Hund" },
    { "cat",                   "die Katze" },
    { "horse",                 "das Pferd" },
    { "cow",                   "die Kuh" },
    { "pig",                   "das Schwein" },
    { "sheep",                 "das Schaf" },
    { "bird",                  "der Vogel" },
    { "mouse",                 "die Maus (Tier, PC)" },
    { "rabbit",                "das Kaninchen" },
    { "duck",                  "die Ente" },
    { "bear",                  "der Bär" },
    { "wolf",                  "der Wolf" },
    { "fox",                   "der Fuchs" },
    { "lion",                  "der Löwe" },
    { "monkey",                "der Affe" },
    { "snake",                 "die Schlange" },
    { "spider",                "die Spinne" },
    { "bee",                   "die Biene" },
    { "insect",                "das Insekt" },
    { "pet",                   "das Haustier" },

    // --- Zeit und Kalender -----------------------------
    { "time",                  "die Zeit; das Mal" },
    { "hour",                  "die Stunde" },
    { "minute",                "die Minute" },
    { "day",                   "der Tag" },
    { "week",                  "die Woche" },
    { "month",                 "der Monat" },
    { "year",                  "das Jahr" },
    { "today",                 "heute" },
    { "tomorrow",              "morgen" },
    { "yesterday",             "gestern" },
    { "morning",               "der Morgen, Vormittag" },
    { "afternoon",             "der Nachmittag" },
    { "evening",               "der Abend" },
    { "night",                 "die Nacht" },
    { "weekend",               "das Wochenende" },
    { "Monday",                "Montag" },
    { "Tuesday",               "Dienstag" },
    { "Wednesday",             "Mittwoch" },
    { "Thursday",              "Donnerstag" },
    { "Friday",                "Freitag" },
    { "Saturday",              "Samstag" },
    { "Sunday",                "Sonntag" },
    { "January",               "Januar" },
    { "February",              "Februar" },
    { "March",                 "März" },
    { "April",                 "April" },
    { "May",                   "Mai" },
    { "June",                  "Juni" },
    { "July",                  "Juli" },
    { "August",                "August" },
    { "September",             "September" },
    { "October",               "Oktober" },
    { "November",              "November" },
    { "December",              "Dezember" },
    { "spring",                "der Frühling; die Feder" },
    { "summer",                "der Sommer" },
    { "autumn",                "der Herbst (UK)" },
    { "winter",                "der Winter" },
    { "birthday",              "der Geburtstag" },
    { "date",                  "das Datum; das Date" },
    { "calendar",              "der Kalender" },
    { "o'clock",               "Uhr (volle Stunde)" },

    // --- Freizeit und Sport ----------------------------
    { "free time",             "die Freizeit" },
    { "hobby",                 "das Hobby" },
    { "sport",                 "der Sport" },
    { "football",              "der Fußball (UK)" },
    { "team",                  "die Mannschaft, das Team" },
    { "match",                 "das Spiel (Sport)" },
    { "game",                  "das Spiel" },
    { "to win",                "gewinnen" },
    { "to lose",               "verlieren" },
    { "music",                 "die Musik" },
    { "song",                  "das Lied" },
    { "film",                  "der Film (UK)" },
    { "movie",                 "der Film (US)" },
    { "party",                 "die Party, die Feier" },
    { "concert",               "das Konzert" },
    { "swimming pool",         "das Schwimmbad" },
    { "gym",                   "das Fitnessstudio" },
    { "ball",                  "der Ball" },
    { "guitar",                "die Gitarre" },
    { "to swim",               "schwimmen" },
    { "to dance",              "tanzen" },
    { "to sing",               "singen" },
    { "to draw",               "zeichnen" },
    { "to paint",              "malen, streichen" },
    { "to cycle",              "Rad fahren" },
    { "to go shopping",        "einkaufen gehen" },

    // --- Gefühle ---------------------------------------
    { "feeling",               "das Gefühl" },
    { "happy",                 "glücklich, froh" },
    { "sad",                   "traurig" },
    { "angry",                 "wütend" },
    { "afraid",                "ängstlich" },
    { "scared",                "erschrocken, ängstlich" },
    { "tired",                 "müde" },
    { "bored",                 "gelangweilt" },
    { "boring",                "langweilig" },
    { "interested",            "interessiert" },
    { "interesting",           "interessant" },
    { "excited",               "aufgeregt, gespannt" },
    { "nervous",               "nervös" },
    { "worried",               "besorgt" },
    { "surprised",             "überrascht" },
    { "proud",                 "stolz" },
    { "lonely",                "einsam" },
    { "calm",                  "ruhig" },
    { "to love",               "lieben" },
    { "to hate",               "hassen" },
    { "to like",               "mögen" },
    { "to miss",               "vermissen; verpassen" },
    { "to hope",               "hoffen" },
    { "to worry",              "sich Sorgen machen" },

    // --- Häufige Verben --------------------------------
    { "to be",                 "sein" },
    { "to have",               "haben" },
    { "to do",                 "tun, machen" },
    { "to make",               "machen, herstellen" },
    { "to go",                 "gehen, fahren" },
    { "to come",               "kommen" },
    { "to get",                "bekommen, holen" },
    { "to give",               "geben" },
    { "to take",               "nehmen" },
    { "to bring",              "bringen" },
    { "to put",                "legen, stellen" },
    { "to see",                "sehen" },
    { "to look",               "schauen" },
    { "to watch",              "anschauen, beobachten" },
    { "to hear",               "hören" },
    { "to listen",             "zuhören" },
    { "to say",                "sagen" },
    { "to tell",               "erzählen, sagen" },
    { "to speak",              "sprechen" },
    { "to talk",               "reden" },
    { "to ask",                "fragen" },
    { "to answer",             "antworten" },
    { "to know",               "wissen, kennen" },
    { "to think",              "denken, glauben" },
    { "to understand",         "verstehen" },
    { "to remember",           "sich erinnern" },
    { "to forget",             "vergessen" },
    { "to want",               "wollen" },
    { "to need",               "brauchen" },
    { "to use",                "benutzen" },
    { "to try",                "versuchen" },
    { "to help",               "helfen" },
    { "to find",               "finden" },
    { "to look for",           "suchen" },
    { "to keep",               "behalten" },
    { "to leave",              "verlassen; abfahren" },
    { "to stay",               "bleiben" },
    { "to wait",               "warten" },
    { "to start",              "anfangen, starten" },
    { "to finish",             "beenden, fertig machen" },
    { "to stop",               "aufhören, anhalten" },
    { "to open",               "öffnen" },
    { "to close",              "schließen" },
    { "to read",               "lesen" },
    { "to write",              "schreiben" },
    { "to eat",                "essen" },
    { "to drink",              "trinken" },
    { "to sleep",              "schlafen" },
    { "to wake up",            "aufwachen" },
    { "to buy",                "kaufen" },
    { "to sell",               "verkaufen" },
    { "to pay",                "bezahlen" },
    { "to cost",               "kosten" },
    { "to spend",              "ausgeben; verbringen" },
    { "to send",               "schicken" },
    { "to call",               "anrufen; nennen" },
    { "to meet",               "treffen" },
    { "to live",               "leben, wohnen" },
    { "to work",               "arbeiten; funktionieren" },
    { "to play",               "spielen" },
    { "to run",                "rennen; laufen (Programm)" },
    { "to walk",               "(zu Fuß) gehen" },
    { "to drive",              "(Auto) fahren" },
    { "to ride",               "reiten; fahren (Rad)" },
    { "to fly",                "fliegen" },
    { "to sit",                "sitzen" },
    { "to stand",              "stehen" },
    { "to change",             "ändern, wechseln" },
    { "to move",               "bewegen; umziehen" },
    { "to carry",              "tragen" },
    { "to show",               "zeigen" },
    { "to explain",            "erklären" },
    { "to decide",             "entscheiden" },
    { "to believe",            "glauben" },
    { "to mean",               "bedeuten, meinen" },
    { "to feel",               "fühlen" },
    { "to become",             "werden" },
    { "to happen",             "passieren" },
    { "to build",              "bauen" },
    { "to break",              "brechen, kaputt machen" },
    { "to fix",                "reparieren" },
    { "to repair",             "reparieren" },
    { "to clean",              "putzen, reinigen" },
    { "to wash",               "waschen" },
    { "to cut",                "schneiden" },
    { "to fall",               "fallen" },
    { "to grow",               "wachsen" },
    { "to choose",             "wählen" },
    { "to borrow",             "(sich) ausleihen" },
    { "to lend",               "(jdm.) leihen" },
    { "to check",              "prüfen, kontrollieren" },
    { "to agree",              "zustimmen" },
    { "to allow",              "erlauben" },
    { "to arrive",             "ankommen" },
    { "to join",               "beitreten, mitmachen" },
    { "to practise",           "üben (UK)" },

    // --- Adjektive -------------------------------------
    { "big",                   "groß" },
    { "small",                 "klein" },
    { "long",                  "lang" },
    { "short",                 "kurz" },
    { "tall",                  "groß (Person)" },
    { "high",                  "hoch" },
    { "low",                   "niedrig" },
    { "old",                   "alt" },
    { "new",                   "neu" },
    { "young",                 "jung" },
    { "good",                  "gut" },
    { "bad",                   "schlecht" },
    { "nice",                  "nett, schön" },
    { "beautiful",             "schön" },
    { "ugly",                  "hässlich" },
    { "easy",                  "leicht, einfach" },
    { "difficult",             "schwierig" },
    { "hard",                  "hart; schwer" },
    { "soft",                  "weich" },
    { "fast",                  "schnell" },
    { "quick",                 "schnell, kurz" },
    { "slow",                  "langsam" },
    { "cheap",                 "billig, günstig" },
    { "expensive",             "teuer" },
    { "rich",                  "reich" },
    { "poor",                  "arm" },
    { "full",                  "voll" },
    { "empty",                 "leer" },
    { "open",                  "offen" },
    { "closed",                "geschlossen" },
    { "clean",                 "sauber" },
    { "dirty",                 "schmutzig" },
    { "heavy",                 "schwer (Gewicht)" },
    { "light",                 "leicht; das Licht" },
    { "strong",                "stark" },
    { "weak",                  "schwach" },
    { "loud",                  "laut" },
    { "quiet",                 "leise, ruhig" },
    { "early",                 "früh" },
    { "late",                  "spät" },
    { "important",             "wichtig" },
    { "possible",              "möglich" },
    { "ready",                 "bereit, fertig" },
    { "busy",                  "beschäftigt" },
    { "free",                  "frei; kostenlos" },
    { "different",             "verschieden, anders" },
    { "same",                  "gleich, derselbe" },
    { "wrong",                 "falsch" },
    { "correct",               "korrekt, richtig" },
    { "true",                  "wahr" },
    { "safe",                  "sicher" },
    { "dangerous",             "gefährlich" },
    { "broken",                "kaputt" },
    { "funny",                 "lustig" },
    { "friendly",              "freundlich" },
    { "polite",                "höflich" },
    { "clever",                "klug" },

    // --- Kleine Wörter ---------------------------------
    { "in",                    "in" },
    { "on",                    "auf; an (Tag)" },
    { "at",                    "an, bei, um (Uhrzeit)" },
    { "under",                 "unter" },
    { "over",                  "über" },
    { "above",                 "oberhalb, über" },
    { "below",                 "unterhalb, unter" },
    { "between",               "zwischen" },
    { "next to",               "neben" },
    { "behind",                "hinter" },
    { "in front of",           "vor (Ort)" },
    { "opposite",              "gegenüber" },
    { "near",                  "nahe, in der Nähe" },
    { "from",                  "von, aus" },
    { "to",                    "zu, nach" },
    { "into",                  "in ... hinein" },
    { "out of",                "aus ... heraus" },
    { "with",                  "mit" },
    { "without",               "ohne" },
    { "for",                   "für; seit (Zeitraum)" },
    { "since",                 "seit (Zeitpunkt)" },
    { "during",                "während" },
    { "until",                 "bis" },
    { "before",                "vor; bevor" },
    { "after",                 "nach; nachdem" },
    { "about",                 "über; ungefähr" },
    { "and",                   "und" },
    { "or",                    "oder" },
    { "but",                   "aber" },
    { "because",               "weil" },
    { "so",                    "also, deshalb; so" },
    { "if",                    "wenn, falls; ob" },
    { "when",                  "wenn, als" },
    { "while",                 "während (Nebensatz)" },
    { "although",              "obwohl" },
    { "than",                  "als (beim Vergleich)" },
    { "also",                  "auch" },
    { "too",                   "auch; zu (zu viel)" },
    { "very",                  "sehr" },
    { "only",                  "nur" },
    { "already",               "schon" },
    { "still",                 "noch, immer noch" },
    { "yet",                   "schon; noch (nicht)" },
    { "again",                 "wieder, noch einmal" },
    { "always",                "immer" },
    { "usually",               "normalerweise" },
    { "often",                 "oft" },
    { "sometimes",             "manchmal" },
    { "never",                 "nie" },
    { "now",                   "jetzt" },
    { "then",                  "dann; damals" },
    { "soon",                  "bald" },
    { "here",                  "hier" },
    { "there",                 "dort, da" },
    { "everywhere",            "überall" },
    { "maybe",                 "vielleicht" },
    { "almost",                "fast" },
    { "really",                "wirklich" },
    { "together",              "zusammen" },

    // --- Fragewörter -----------------------------------
    { "what?",                 "was?" },
    { "who?",                  "wer?" },
    { "where?",                "wo? wohin?" },
    { "when?",                 "wann?" },
    { "why?",                  "warum?" },
    { "how?",                  "wie?" },
    { "which?",                "welche(r)?" },
    { "whose?",                "wessen?" },
    { "how much?",             "wie viel? (nicht zählbar)" },
    { "how many?",             "wie viele? (zählbar)" },
    { "how old?",              "wie alt?" },
    { "how long?",             "wie lange?" },
    { "how often?",            "wie oft?" },
    { "how far?",              "wie weit?" },
    { "what time?",            "um wie viel Uhr?" },

    // --- Computer und Internet -------------------------
    { "computer",              "der Computer" },
    { "laptop",                "der Laptop" },
    { "screen",                "der Bildschirm" },
    { "keyboard",              "die Tastatur" },
    { "printer",               "der Drucker" },
    { "file",                  "die Datei" },
    { "folder",                "der Ordner" },
    { "password",              "das Passwort" },
    { "username",              "der Benutzername" },
    { "account",               "das Konto, Benutzerkonto" },
    { "email",                 "die E-Mail" },
    { "attachment",            "der Anhang" },
    { "website",               "die Webseite" },
    { "link",                  "der Link" },
    { "browser",               "der Browser" },
    { "search engine",         "die Suchmaschine" },
    { "app",                   "die App" },
    { "software",              "die Software" },
    { "hardware",              "die Hardware" },
    { "update",                "die Aktualisierung" },
    { "download",              "der Download" },
    { "upload",                "das Hochladen" },
    { "memory",                "der Speicher (RAM)" },
    { "storage",               "der Speicherplatz" },
    { "hard drive",            "die Festplatte" },
    { "USB stick",             "der USB-Stick" },
    { "network",               "das Netzwerk" },
    { "Wi-Fi",                 "das WLAN" },
    { "internet",              "das Internet" },
    { "server",                "der Server" },
    { "data",                  "die Daten" },
    { "database",              "die Datenbank" },
    { "code",                  "der Code" },
    { "bug",                   "der Fehler (im Programm)" },
    { "error message",         "die Fehlermeldung" },
    { "to click",              "klicken" },
    { "to type",               "tippen, eingeben" },
    { "to save",               "speichern; retten" },
    { "to delete",             "löschen" },
    { "to copy",               "kopieren" },
    { "to paste",              "einfügen" },
    { "to print",              "drucken" },
    { "to log in",             "sich anmelden" },
    { "to log out",            "sich abmelden" },
    { "to install",            "installieren" },
    { "to restart",            "neu starten" },
    { "to search",             "suchen" },
    { "to share",              "teilen" },
    { "to program",            "programmieren" },
    { "to debug",              "Fehler suchen und beheben" },
    { "to crash",              "abstürzen" },

    // --- Technik und Elektronik ------------------------
    { "electricity",           "die Elektrizität, der Strom" },
    { "current",               "der Strom (Stärke); aktuell" },
    { "voltage",               "die Spannung" },
    { "resistance",            "der Widerstand (Größe)" },
    { "resistor",              "der Widerstand (Bauteil)" },
    { "capacitor",             "der Kondensator" },
    { "inductor",              "die Spule (Bauteil)" },
    { "coil",                  "die Spule" },
    { "diode",                 "die Diode" },
    { "LED",                   "die Leuchtdiode" },
    { "transistor",            "der Transistor" },
    { "integrated circuit",    "der IC, integrierte Schaltung" },
    { "chip",                  "der Chip" },
    { "microcontroller",       "der Mikrocontroller" },
    { "circuit",               "Stromkreis, Schaltung" },
    { "circuit diagram",       "der Schaltplan" },
    { "component",             "das Bauteil" },
    { "board",                 "die Platine; die Tafel" },
    { "PCB",                   "die Leiterplatte" },
    { "breadboard",            "das Steckbrett" },
    { "wire",                  "der Draht, die Leitung" },
    { "cable",                 "das Kabel" },
    { "plug",                  "der Stecker" },
    { "socket",                "die Steckdose (UK)" },
    { "switch",                "der Schalter" },
    { "button",                "der Knopf, Taster" },
    { "fuse",                  "die Sicherung" },
    { "battery",               "die Batterie, der Akku" },
    { "charger",               "das Ladegerät" },
    { "power supply",          "das Netzteil" },
    { "ground",                "die Masse; der Boden" },
    { "short circuit",         "der Kurzschluss" },
    { "direct current",        "der Gleichstrom" },
    { "alternating current",   "der Wechselstrom" },
    { "power",                 "die Leistung; der Strom" },
    { "frequency",             "die Frequenz" },
    { "signal",                "das Signal" },
    { "input",                 "der Eingang" },
    { "output",                "der Ausgang" },
    { "pin",                   "der Pin, Anschluss" },
    { "terminal",              "die Klemme; das Terminal" },
    { "sensor",                "der Sensor" },
    { "motor",                 "der Motor" },
    { "relay",                 "das Relais" },
    { "speaker",               "der Lautsprecher" },
    { "display",               "die Anzeige, das Display" },
    { "multimeter",            "das Multimeter" },
    { "oscilloscope",          "das Oszilloskop" },
    { "soldering iron",        "der Lötkolben" },
    { "solder",                "das Lötzinn" },
    { "pliers",                "die Zange" },
    { "screwdriver",           "der Schraubendreher" },
    { "screw",                 "die Schraube" },
    { "tool",                  "das Werkzeug" },
    { "device",                "das Gerät" },
    { "machine",               "die Maschine" },
    { "measurement",           "die Messung" },
    { "value",                 "der Wert" },
    { "unit",                  "die Einheit" },
    { "positive",              "positiv, Plus-" },
    { "negative",              "negativ, Minus-" },
    { "in series",             "in Reihe" },
    { "in parallel",           "parallel" },
    { "to measure",            "messen" },
    { "to solder",             "löten" },
    { "to connect",            "verbinden, anschließen" },
    { "to disconnect",         "trennen" },
    { "to plug in",            "einstecken" },
    { "to unplug",             "den Stecker ziehen" },
    { "to switch on",          "einschalten" },
    { "to switch off",         "ausschalten" },
    { "to charge",             "(auf)laden" },
    { "to test",               "testen, prüfen" },
    { "to replace",            "ersetzen, austauschen" },
    { "to insulate",           "isolieren" },

    // --- Phrasal Verbs ---------------------------------
    { "to get up",             "aufstehen" },
    { "to sit down",           "sich hinsetzen" },
    { "to stand up",           "aufstehen (vom Sitz)" },
    { "to turn on",            "einschalten, aufdrehen" },
    { "to turn off",           "ausschalten, zudrehen" },
    { "to turn up",            "lauter stellen; auftauchen" },
    { "to turn down",          "leiser stellen; ablehnen" },
    { "to look after",         "sich kümmern um" },
    { "to look up",            "nachschlagen" },
    { "to look forward to",    "sich freuen auf" },
    { "to find out",           "herausfinden" },
    { "to give up",            "aufgeben" },
    { "to give back",          "zurückgeben" },
    { "to pick up",            "aufheben; abholen" },
    { "to set up",             "einrichten, aufbauen" },
    { "to fill in",            "ausfüllen" },
    { "to go on",              "weitermachen; los sein" },
    { "to go out",             "ausgehen" },
    { "to come back",          "zurückkommen" },
    { "to come in",            "hereinkommen" },
    { "to get on",             "einsteigen; zurechtkommen" },
    { "to get off",            "aussteigen" },
    { "to get along",          "sich verstehen" },
    { "to carry on",           "weitermachen" },
    { "to break down",         "kaputtgehen, liegen bleiben" },
    { "to run out of",         "ausgehen (Vorrat)" },
    { "to put off",            "verschieben" },
    { "to call back",          "zurückrufen" },
    { "to hang up",            "auflegen (Telefon)" },
    { "to hold on",            "warten (am Telefon)" },
    { "to work out",           "trainieren; klappen" },
    { "to figure out",         "herausfinden, verstehen" },
    { "to check in",           "einchecken" },
    { "to check out",          "auschecken; ansehen" },
    { "to show up",            "auftauchen" },
    { "to throw away",         "wegwerfen" },
    { "to try on",             "anprobieren" },
    { "to write down",         "aufschreiben" },
    { "to slow down",          "langsamer werden" },
    { "to take care of",       "sich kümmern um" },

    // --- Redewendungen ---------------------------------
    { "No problem.",           "Kein Problem." },
    { "Never mind.",           "Macht nichts." },
    { "Good luck!",            "Viel Glück!" },
    { "Well done!",            "Gut gemacht!" },
    { "Take care!",            "Mach's gut!" },
    { "Have fun!",             "Viel Spaß!" },
    { "Hurry up!",             "Beeil dich!" },
    { "Be careful!",           "Sei vorsichtig!" },
    { "Watch out!",            "Pass auf!" },
    { "Come on!",              "Komm schon!" },
    { "I see.",                "Verstehe." },
    { "It depends.",           "Es kommt darauf an." },
    { "That's right.",         "Das stimmt." },
    { "No way!",               "Auf keinen Fall! Echt?" },
    { "By the way",            "übrigens" },
    { "in my opinion",         "meiner Meinung nach" },
    { "at the moment",         "im Moment" },
    { "as soon as possible",   "so bald wie möglich" },
    { "for example",           "zum Beispiel" },
    { "in the end",            "am Ende, schließlich" },
    { "on time",               "pünktlich" },
    { "in time",               "rechtzeitig" },
    { "It's up to you.",       "Du entscheidest." },
    { "I don't mind.",         "Mir ist es egal." },
    { "What's up?",            "Was gibt's? Was ist los?" },
    { "Help yourself!",        "Bedien dich!" },
    { "Enjoy your meal!",      "Guten Appetit!" },
    { "Bless you!",            "Gesundheit! (beim Niesen)" },
    { "Get well soon!",        "Gute Besserung!" },
    { "Happy birthday!",       "Alles Gute zum Geburtstag!" },
// INHALT-VOKABELN-ENDE
};


// ------------------------------------------------------------
// Inhalte: Sätze
// ------------------------------------------------------------
//
// Jeder Satz sollte auf der Karte höchstens 2 Zeilen lang sein.

static const Karte SAETZE[] =
{
// INHALT-SAETZE-ANFANG
    // --- Kennenlernen ----------------------------------
    { "What's your name?",                     "Wie heißt du?" },
    { "My name is Tom.",                       "Ich heiße Tom." },
    { "Where are you from?",                   "Woher kommst du?" },
    { "I'm from Germany.",                     "Ich komme aus Deutschland." },
    { "I live in Hamburg.",                    "Ich wohne in Hamburg." },
    { "How old are you?",                      "Wie alt bist du?" },
    { "I'm sixteen years old.",                "Ich bin sechzehn Jahre alt." },
    { "Do you have any brothers or sisters?",  "Hast du Geschwister?" },
    { "I have one sister.",                    "Ich habe eine Schwester." },
    { "Nice to meet you too.",                 "Freut mich auch." },
    { "This is my friend Lisa.",               "Das ist meine Freundin Lisa." },
    { "What do you do?",                       "Was machst du beruflich?" },
    { "I'm training to be an electrician.",    "Ich lerne Elektriker." },

    // --- Smalltalk -------------------------------------
    { "How's it going?",                       "Wie läuft's?" },
    { "Not bad, thanks. And you?",             "Nicht schlecht, danke. Und dir?" },
    { "Lovely weather today, isn't it?",       "Schönes Wetter heute, oder?" },
    { "It's really cold today.",               "Heute ist es echt kalt." },
    { "It's going to rain later.",             "Später wird es regnen." },
    { "Did you have a nice weekend?",          "Hattest du ein schönes Wochenende?" },
    { "What did you do yesterday?",            "Was hast du gestern gemacht?" },
    { "Long time no see!",                     "Lange nicht gesehen!" },
    { "What are you up to?",                   "Was machst du gerade?" },
    { "Have a nice day!",                      "Schönen Tag noch!" },

    // --- Schule ----------------------------------------
    { "Can you repeat that, please?",          "Kannst du das bitte wiederholen?" },
    { "I don't understand.",                   "Ich verstehe das nicht." },
    { "What does this word mean?",             "Was bedeutet dieses Wort?" },
    { "How do you spell that?",                "Wie schreibt man das?" },
    { "What's \"Schraube\" in English?",       "Was heißt „Schraube“ auf Englisch?" },
    { "Can you speak more slowly, please?",    "Kannst du bitte langsamer sprechen?" },
    { "I've finished my homework.",            "Ich bin mit den Hausaufgaben fertig." },
    { "We have a test on Friday.",             "Wir schreiben am Freitag einen Test." },
    { "Which page are we on?",                 "Auf welcher Seite sind wir?" },
    { "May I open the window?",                "Darf ich das Fenster öffnen?" },
    { "Can I borrow your pen?",                "Kann ich mir deinen Stift leihen?" },
    { "I got a good mark in maths.",           "Ich habe in Mathe eine gute Note." },

    // --- Arbeit ----------------------------------------
    { "I work in a small company.",            "Ich arbeite in einer kleinen Firma." },
    { "I start work at seven o'clock.",        "Ich fange um sieben Uhr an zu arbeiten." },
    { "Could you show me how this works?",     "Könnten Sie mir zeigen, wie das geht?" },
    { "I'll finish it by tomorrow.",           "Ich mache es bis morgen fertig." },
    { "When is the deadline?",                 "Wann ist die Abgabefrist?" },
    { "The meeting has been moved.",           "Die Besprechung wurde verschoben." },
    { "I'm on the late shift this week.",      "Ich habe diese Woche Spätschicht." },
    { "I'd like to apply for the job.",        "Ich möchte mich auf die Stelle bewerben." },
    { "I have two years of experience.",       "Ich habe zwei Jahre Erfahrung." },
    { "Can I take a day off on Monday?",       "Kann ich am Montag frei nehmen?" },

    // --- Einkaufen -------------------------------------
    { "How much is this?",                     "Wie viel kostet das?" },
    { "How much are these shoes?",             "Wie viel kosten diese Schuhe?" },
    { "Can I pay by card?",                    "Kann ich mit Karte zahlen?" },
    { "Do you have this in a smaller size?",   "Haben Sie das eine Nummer kleiner?" },
    { "Can I try it on?",                      "Kann ich es anprobieren?" },
    { "I'm just looking, thanks.",             "Ich schaue nur, danke." },
    { "Where can I find the milk?",            "Wo finde ich die Milch?" },
    { "I'll take it.",                         "Ich nehme es." },
    { "Can I have a bag, please?",             "Kann ich bitte eine Tüte haben?" },
    { "Is there a discount?",                  "Gibt es einen Rabatt?" },
    { "I'd like to return this.",              "Ich möchte das zurückgeben." },

    // --- Restaurant und Café ---------------------------
    { "A table for two, please.",              "Einen Tisch für zwei, bitte." },
    { "Can I see the menu, please?",           "Kann ich bitte die Karte sehen?" },
    { "Are you ready to order?",               "Möchten Sie bestellen?" },
    { "I'd like a coffee, please.",            "Ich hätte gern einen Kaffee." },
    { "I'll have the chicken, please.",        "Ich nehme das Hähnchen, bitte." },
    { "Could I have some water?",              "Könnte ich etwas Wasser haben?" },
    { "Is this vegetarian?",                   "Ist das vegetarisch?" },
    { "I'm allergic to nuts.",                 "Ich bin allergisch gegen Nüsse." },
    { "To eat in or take away?",               "Zum Hieressen oder Mitnehmen?" },
    { "Can we have the bill, please?",         "Können wir bitte zahlen?" },
    { "Keep the change.",                      "Stimmt so." },
    { "The food was delicious.",               "Das Essen war sehr lecker." },

    // --- Wegbeschreibung -------------------------------
    { "Excuse me, where is the station?",      "Entschuldigung, wo ist der Bahnhof?" },
    { "How do I get to the city centre?",      "Wie komme ich ins Stadtzentrum?" },
    { "Is it far from here?",                  "Ist es weit von hier?" },
    { "It's about ten minutes on foot.",       "Es sind etwa zehn Minuten zu Fuß." },
    { "Go straight on.",                       "Gehen Sie geradeaus." },
    { "Turn left at the traffic lights.",      "Biegen Sie an der Ampel links ab." },
    { "Take the second road on the right.",    "Nehmen Sie die zweite Straße rechts." },
    { "It's next to the bank.",                "Es ist neben der Bank." },
    { "It's opposite the church.",             "Es ist gegenüber der Kirche." },
    { "Sorry, I'm not from here.",             "Tut mir leid, ich bin nicht von hier." },
    { "Can you show me on the map?",           "Können Sie es mir auf der Karte zeigen?" },

    // --- Verkehr ---------------------------------------
    { "When does the next bus leave?",         "Wann fährt der nächste Bus?" },
    { "Which bus goes to the airport?",        "Welcher Bus fährt zum Flughafen?" },
    { "A single ticket to Leeds, please.",     "Eine einfache Fahrt nach Leeds, bitte." },
    { "Which platform does it leave from?",    "Von welchem Gleis fährt er ab?" },
    { "The train is twenty minutes late.",     "Der Zug hat zwanzig Minuten Verspätung." },
    { "Where do I have to change?",            "Wo muss ich umsteigen?" },
    { "I missed my bus.",                      "Ich habe meinen Bus verpasst." },
    { "There was a lot of traffic.",           "Es war viel Verkehr." },
    { "Is this seat free?",                    "Ist dieser Platz frei?" },

    // --- Reisen, Hotel, Flughafen ----------------------
    { "I have a reservation.",                 "Ich habe eine Reservierung." },
    { "I'd like to check in, please.",         "Ich möchte bitte einchecken." },
    { "What time is breakfast?",               "Wann gibt es Frühstück?" },
    { "What's the Wi-Fi password?",            "Wie lautet das WLAN-Passwort?" },
    { "The shower doesn't work.",              "Die Dusche funktioniert nicht." },
    { "Could I have another towel?",           "Könnte ich noch ein Handtuch haben?" },
    { "What time do I have to check out?",     "Wann muss ich auschecken?" },
    { "Where is the check-in desk?",           "Wo ist der Check-in-Schalter?" },
    { "Can I see your passport, please?",      "Kann ich Ihren Pass sehen, bitte?" },
    { "My flight has been cancelled.",         "Mein Flug wurde gestrichen." },
    { "My luggage hasn't arrived.",            "Mein Gepäck ist nicht angekommen." },
    { "Window or aisle seat?",                 "Fenster- oder Gangplatz?" },

    // --- Telefon ---------------------------------------
    { "Hello, this is Max speaking.",          "Hallo, hier spricht Max." },
    { "Can I speak to Mrs Smith, please?",     "Kann ich bitte Frau Smith sprechen?" },
    { "Who's calling, please?",                "Wer spricht da, bitte?" },
    { "Hold on a moment, please.",             "Bleiben Sie bitte kurz dran." },
    { "She's not here at the moment.",         "Sie ist gerade nicht da." },
    { "Can I leave a message?",                "Kann ich etwas ausrichten lassen?" },
    { "I'll call you back later.",             "Ich rufe dich später zurück." },
    { "Sorry, wrong number.",                  "Entschuldigung, falsch verbunden." },
    { "The line is bad.",                      "Die Verbindung ist schlecht." },
    { "My battery is almost dead.",            "Mein Akku ist fast leer." },

    // --- Arzt und Notfall ------------------------------
    { "I don't feel well.",                    "Mir geht es nicht gut." },
    { "I have a headache.",                    "Ich habe Kopfschmerzen." },
    { "My stomach hurts.",                     "Mein Bauch tut weh." },
    { "I need to see a doctor.",               "Ich muss zum Arzt." },
    { "I'd like to make an appointment.",      "Ich möchte einen Termin machen." },
    { "How long have you had this?",           "Seit wann haben Sie das?" },
    { "Take this twice a day.",                "Nehmen Sie das zweimal am Tag." },
    { "Call an ambulance!",                    "Rufen Sie einen Krankenwagen!" },
    { "Help!",                                 "Hilfe!" },
    { "There's been an accident.",             "Es gab einen Unfall." },
    { "I've lost my wallet.",                  "Ich habe meinen Geldbeutel verloren." },
    { "Where is the nearest hospital?",        "Wo ist das nächste Krankenhaus?" },

    // --- Verabreden ------------------------------------
    { "Are you free tonight?",                 "Hast du heute Abend Zeit?" },
    { "Do you want to go to the cinema?",      "Willst du ins Kino gehen?" },
    { "Let's meet at six.",                    "Lass uns um sechs treffen." },
    { "Where shall we meet?",                  "Wo treffen wir uns?" },
    { "That sounds great!",                    "Das klingt super!" },
    { "Sorry, I can't make it.",               "Tut mir leid, ich schaffe es nicht." },
    { "Maybe another time.",                   "Vielleicht ein andermal." },
    { "What about Saturday?",                  "Wie wäre es mit Samstag?" },
    { "I'm running a bit late.",               "Ich bin etwas spät dran." },
    { "See you there!",                        "Wir sehen uns dort!" },

    // --- Meinung und Gefühle ---------------------------
    { "I think so.",                           "Ich glaube schon." },
    { "I don't think so.",                     "Ich glaube nicht." },
    { "I agree with you.",                     "Ich stimme dir zu." },
    { "I'm not sure.",                         "Ich bin nicht sicher." },
    { "In my opinion, it's too expensive.",    "Meiner Meinung nach ist es zu teuer." },
    { "I really like it.",                     "Es gefällt mir sehr." },
    { "I don't like it at all.",               "Es gefällt mir überhaupt nicht." },
    { "I'm looking forward to it.",            "Ich freue mich darauf." },
    { "I'm really tired today.",               "Ich bin heute echt müde." },
    { "I'm so happy for you!",                 "Ich freue mich so für dich!" },
    { "That's a good idea.",                   "Das ist eine gute Idee." },
    { "What do you think?",                    "Was meinst du?" },
    { "I prefer tea to coffee.",               "Ich mag Tee lieber als Kaffee." },

    // --- Bitten und Entschuldigen ----------------------
    { "Could you help me, please?",            "Könntest du mir bitte helfen?" },
    { "Can you do me a favour?",               "Kannst du mir einen Gefallen tun?" },
    { "Would you mind closing the door?",      "Würdest du bitte die Tür schließen?" },
    { "Sorry, I'm late.",                      "Entschuldigung, dass ich zu spät bin." },
    { "I'm sorry, it was my fault.",           "Es tut mir leid, es war meine Schuld." },
    { "Don't worry about it.",                 "Mach dir keine Sorgen." },
    { "No worries.",                           "Kein Ding. Alles gut." },
    { "Thanks for your help.",                 "Danke für deine Hilfe." },
    { "Sorry to bother you.",                  "Entschuldige die Störung." },
    { "Could you say that again?",             "Könntest du das noch mal sagen?" },

    // --- Technik und Computer --------------------------
    { "My computer has crashed.",              "Mein Computer ist abgestürzt." },
    { "Have you tried restarting it?",         "Hast du versucht, ihn neu zu starten?" },
    { "I can't log in.",                       "Ich kann mich nicht anmelden." },
    { "I forgot my password.",                 "Ich habe mein Passwort vergessen." },
    { "Did you save the file?",                "Hast du die Datei gespeichert?" },
    { "Can you send me the link?",             "Kannst du mir den Link schicken?" },
    { "The internet is very slow.",            "Das Internet ist sehr langsam." },
    { "The printer isn't working.",            "Der Drucker funktioniert nicht." },
    { "The battery needs charging.",           "Der Akku muss geladen werden." },
    { "Measure the voltage first.",            "Miss zuerst die Spannung." },
    { "The LED doesn't light up.",             "Die LED leuchtet nicht." },
    { "Check the wiring again.",               "Prüf die Verkabelung noch mal." },
    { "There's a short circuit.",              "Da ist ein Kurzschluss." },
    { "Switch off the power first!",           "Schalte zuerst den Strom ab!" },
    { "The code compiles without errors.",     "Der Code kompiliert ohne Fehler." },
    { "I found the bug.",                      "Ich habe den Fehler gefunden." },

    // --- Freizeit --------------------------------------
    { "What do you do in your free time?",     "Was machst du in deiner Freizeit?" },
    { "I like playing football.",              "Ich spiele gern Fußball." },
    { "I play the guitar.",                    "Ich spiele Gitarre." },
    { "I work out twice a week.",              "Ich trainiere zweimal pro Woche." },
    { "Have you seen the new film?",           "Hast du den neuen Film gesehen?" },
    { "What kind of music do you like?",       "Welche Musik magst du?" },
    { "We went to the beach.",                 "Wir sind an den Strand gegangen." },
    { "I'm reading a good book.",              "Ich lese gerade ein gutes Buch." },
    { "Who won the match?",                    "Wer hat das Spiel gewonnen?" },
    { "Let's go for a walk.",                  "Lass uns spazieren gehen." },
    { "I'm bored.",                            "Mir ist langweilig." },
// INHALT-SAETZE-ENDE
};


// ------------------------------------------------------------
// Inhalte: Grammatik
// ------------------------------------------------------------
//
// Jedes Thema hat einen kurzen Titel (er steht oben in der
// Titelzeile) und einen Text. "\n" beginnt eine neue Zeile.

struct Grammatik
{
    const char *titel;
    const char *text;
};

static const Grammatik GRAMMATIK[] =
{
// INHALT-GRAMMATIK-ANFANG
    {
        "Personalpronomen",
        "Subjekt → Objekt:\n"
        "I → me = ich → mich, mir\n"
        "you → you = du → dich, dir\n"
        "he → him = er → ihn, ihm\n"
        "she → her = sie → sie, ihr\n"
        "it → it = es → es, ihm\n"
        "we → us = wir → uns\n"
        "they → them = sie → sie, ihnen\n"
        "\"I\" schreibt man immer groß.\n"
        "Help me! = Hilf mir!"
    },
    {
        "to be = sein",
        "I am = ich bin\n"
        "you are = du bist\n"
        "he / she / it is = er/sie/es ist\n"
        "we are = wir sind\n"
        "you are = ihr seid\n"
        "they are = sie sind\n"
        "Kurz: I'm, you're, he's, we're\n"
        "Nein: I'm not, he isn't, they aren't\n"
        "Frage: Are you ready?"
    },
    {
        "have / have got",
        "I have a car. = Ich habe ein Auto.\n"
        "He has a dog. = Er hat einen Hund.\n"
        "(he / she / it: has!)\n"
        "UK auch: I've got a car.\n"
        "He's got a dog.\n"
        "Frage: Do you have ...?\n"
        "       Have you got ...?\n"
        "Nein: I don't have ...\n"
        "      I haven't got ..."
    },
    {
        "Artikel a/an/the",
        "the = der, die, das (immer gleich)\n"
        "a = ein/eine vor Konsonant-Laut:\n"
        "   a book, a car, a university\n"
        "an = vor Vokal-Laut:\n"
        "   an apple, an hour, an LED\n"
        "Es zählt der Laut, nicht der\n"
        "Buchstabe!\n"
        "Kein Artikel bei Allgemeinem:\n"
        "   I like music."
    },
    {
        "Plural",
        "Meist + s: car → cars\n"
        "Nach s, sh, ch, x: + es\n"
        "   bus → buses, box → boxes\n"
        "Konsonant + y → ies:\n"
        "   city → cities (aber: day → days)\n"
        "f / fe → ves: knife → knives\n"
        "Unregelmäßig:\n"
        "   man → men, woman → women\n"
        "   child → children\n"
        "   foot → feet, tooth → teeth\n"
        "   mouse → mice, person → people"
    },
    {
        "Possessivbegleiter",
        "my = mein\n"
        "your = dein / Ihr\n"
        "his = sein (er)\n"
        "her = ihr (sie)\n"
        "its = sein (es, Ding)\n"
        "our = unser\n"
        "your = euer\n"
        "their = ihr (sie, Mehrzahl)\n"
        "Ohne Nomen: mine, yours, his,\n"
        "hers, ours, theirs\n"
        "That's mine. = Das ist meins."
    },
    {
        "'s-Genitiv",
        "Besitz bei Personen und Tieren:\n"
        "Tom's bike = Toms Fahrrad\n"
        "my sister's room\n"
        "   = das Zimmer meiner Schwester\n"
        "Plural mit s: nur Apostroph\n"
        "   my parents' house\n"
        "Unregelmäßiger Plural: 's\n"
        "   the children's toys\n"
        "Bei Dingen meist \"of\":\n"
        "   the end of the film"
    },
    {
        "Simple Present",
        "Gewohnheiten, Fakten, Pläne\n"
        "nach Fahrplan:\n"
        "I work = ich arbeite\n"
        "you work = du arbeitest\n"
        "he / she / it works  ← -s!\n"
        "we / you / they work\n"
        "Signalwörter: always, usually,\n"
        "often, sometimes, never,\n"
        "every day\n"
        "She plays football every week."
    },
    {
        "do / does",
        "Frage mit do / does:\n"
        "   Do you like pizza?\n"
        "   Does he live here?\n"
        "Verneinung mit don't / doesn't:\n"
        "   I don't know.\n"
        "   She doesn't work today.\n"
        "Nach does / doesn't steht das\n"
        "Verb OHNE -s:\n"
        "   He doesn't play. (nicht plays)"
    },
    {
        "Present Progressive",
        "Was gerade passiert:\n"
        "am / is / are + Verb-ing\n"
        "I am reading. = Ich lese gerade.\n"
        "She is working.\n"
        "They are playing.\n"
        "Frage: Are you listening?\n"
        "Nein: He isn't sleeping.\n"
        "Signalwörter: now, at the moment,\n"
        "Look!, Listen!"
    },
    {
        "Simple Past regelm.",
        "Abgeschlossen in der Vergangen-\n"
        "heit, meist mit Zeitangabe.\n"
        "Verb + ed:\n"
        "work → worked, play → played\n"
        "stop → stopped, try → tried\n"
        "Für alle Personen gleich:\n"
        "I / she / they worked\n"
        "Frage: Did you work?\n"
        "Nein: I didn't work.\n"
        "Signalwörter: yesterday, last\n"
        "week, two days ago, in 2020"
    },
    {
        "Unregelm. Verben 1",
        "Grundform - Past - Partizip\n"
        "be - was/were - been\n"
        "have - had - had\n"
        "do - did - done\n"
        "go - went - gone\n"
        "come - came - come\n"
        "get - got - got\n"
        "give - gave - given\n"
        "take - took - taken\n"
        "make - made - made\n"
        "see - saw - seen"
    },
    {
        "Unregelm. Verben 2",
        "Grundform - Past - Partizip\n"
        "say - said - said\n"
        "tell - told - told\n"
        "know - knew - known\n"
        "think - thought - thought\n"
        "find - found - found\n"
        "buy - bought - bought\n"
        "bring - brought - brought\n"
        "pay - paid - paid\n"
        "leave - left - left\n"
        "keep - kept - kept"
    },
    {
        "Unregelm. Verben 3",
        "Grundform - Past - Partizip\n"
        "write - wrote - written\n"
        "read - read - read\n"
        "speak - spoke - spoken\n"
        "eat - ate - eaten\n"
        "drink - drank - drunk\n"
        "sleep - slept - slept\n"
        "meet - met - met\n"
        "send - sent - sent\n"
        "put - put - put\n"
        "cut - cut - cut"
    },
    {
        "Unregelm. Verben 4",
        "Grundform - Past - Partizip\n"
        "begin - began - begun\n"
        "break - broke - broken\n"
        "build - built - built\n"
        "choose - chose - chosen\n"
        "drive - drove - driven\n"
        "forget - forgot - forgotten\n"
        "lose - lost - lost\n"
        "run - ran - run\n"
        "sell - sold - sold\n"
        "win - won - won"
    },
    {
        "Past Progressive",
        "Was gerade im Gange war:\n"
        "was / were + Verb-ing\n"
        "I was reading when you called.\n"
        "   = Ich las gerade, als du\n"
        "     anriefst.\n"
        "They were sleeping.\n"
        "Oft zusammen mit Simple Past:\n"
        "lange Handlung = Progressive,\n"
        "kurze Handlung = Simple Past."
    },
    {
        "Present Perfect",
        "have / has + 3. Form (Partizip)\n"
        "I have finished.\n"
        "   = Ich bin fertig.\n"
        "She has lost her key.\n"
        "Ergebnis zählt jetzt, Zeitpunkt\n"
        "egal. Signalwörter: already,\n"
        "just, yet, ever, never, since,\n"
        "for\n"
        "Have you ever been to London?"
    },
    {
        "Perfect oder Past?",
        "Present Perfect: Zeitpunkt egal\n"
        "oder es dauert bis jetzt an.\n"
        "   I have lived here for 5 years.\n"
        "   (ich wohne immer noch hier)\n"
        "Simple Past: abgeschlossen, mit\n"
        "Zeitpunkt.\n"
        "   I lived there in 2019.\n"
        "Nie: \"I have seen him yesterday\"\n"
        "   → I saw him yesterday."
    },
    {
        "Past Perfect",
        "had + 3. Form (Partizip)\n"
        "Vorvergangenheit: was VOR\n"
        "einem anderen Ereignis in der\n"
        "Vergangenheit passiert war.\n"
        "When I arrived, the train had\n"
        "already left.\n"
        "   = Als ich ankam, war der Zug\n"
        "     schon abgefahren."
    },
    {
        "Zukunft will / going",
        "will + Verb: Vorhersage,\n"
        "spontaner Entschluss, Versprechen\n"
        "   It will rain tomorrow.\n"
        "   I'll help you!\n"
        "going to + Verb: Plan, Absicht,\n"
        "klare Anzeichen\n"
        "   I'm going to buy a laptop.\n"
        "   Look at the clouds! It's going\n"
        "   to rain.\n"
        "Nein: won't = will not"
    },
    {
        "some / any",
        "some: in bejahten Sätzen\n"
        "   I have some money.\n"
        "any: in Fragen und Verneinung\n"
        "   Do you have any questions?\n"
        "   There isn't any milk.\n"
        "Bei Angeboten und Bitten: some\n"
        "   Would you like some tea?\n"
        "somebody / anybody, something /\n"
        "anything genauso"
    },
    {
        "much / many",
        "many: zählbar (Plural)\n"
        "   many cars, How many?\n"
        "much: nicht zählbar\n"
        "   much water, How much?\n"
        "much / many vor allem in Fragen\n"
        "und Verneinung.\n"
        "a lot of: für beides, oft in\n"
        "bejahten Sätzen\n"
        "   a lot of people / of time\n"
        "little / few = wenig / wenige"
    },
    {
        "Steigerung",
        "Kurze Adjektive: -er, -est\n"
        "   cheap - cheaper - cheapest\n"
        "   big - bigger - biggest\n"
        "   easy - easier - easiest\n"
        "Lange: more, most\n"
        "   expensive - more expensive -\n"
        "   most expensive\n"
        "Unregelmäßig:\n"
        "   good - better - best\n"
        "   bad - worse - worst\n"
        "Vergleich: bigger than = größer als\n"
        "as big as = so groß wie"
    },
    {
        "Adverbien",
        "Adverb beschreibt ein Verb:\n"
        "WIE macht man etwas?\n"
        "Adjektiv + ly:\n"
        "   slow → slowly, quick → quickly\n"
        "   easy → easily\n"
        "   careful → carefully\n"
        "He drives carefully.\n"
        "Unregelmäßig: good → well,\n"
        "fast → fast, hard → hard\n"
        "She speaks English well."
    },
    {
        "can / could",
        "can = können, dürfen\n"
        "   I can swim.\n"
        "   Can I go now?\n"
        "can't = nicht können\n"
        "could = konnte; höflich: könnte\n"
        "   I could read at five.\n"
        "   Could you help me?\n"
        "Ersatzform: be able to\n"
        "   I will be able to come."
    },
    {
        "must / have to",
        "must = müssen (eigene Meinung)\n"
        "   I must study more.\n"
        "have to = müssen (Regel, Zwang)\n"
        "   I have to wear a helmet.\n"
        "Vorsicht:\n"
        "mustn't = darf nicht!\n"
        "   You mustn't smoke here.\n"
        "don't have to = muss nicht\n"
        "   You don't have to come."
    },
    {
        "should / may",
        "should = sollte (Rat)\n"
        "   You should see a doctor.\n"
        "shouldn't = sollte nicht\n"
        "may = darf (höflich)\n"
        "   May I come in?\n"
        "may / might = vielleicht\n"
        "   It may rain later.\n"
        "   I might be late.\n"
        "Nach Modalverben: Grundform ohne\n"
        "\"to\" und ohne -s."
    },
    {
        "If-Sätze Typ 1",
        "Real, gut möglich:\n"
        "If + Simple Present, will + Verb\n"
        "If it rains, we will stay home.\n"
        "   = Wenn es regnet, bleiben\n"
        "     wir zu Hause.\n"
        "If you press the button, the\n"
        "LED will light up.\n"
        "Kein \"will\" im if-Teil!"
    },
    {
        "If-Sätze Typ 2",
        "Unwahrscheinlich, nur gedacht:\n"
        "If + Simple Past, would + Verb\n"
        "If I had money, I would buy\n"
        "a car.\n"
        "   = Wenn ich Geld hätte, würde\n"
        "     ich ein Auto kaufen.\n"
        "Bei \"be\" oft were für alle:\n"
        "If I were you, I would ask.\n"
        "   = An deiner Stelle ..."
    },
    {
        "If-Sätze Typ 3",
        "Vergangen, nicht mehr änderbar:\n"
        "If + had + 3. Form,\n"
        "would have + 3. Form\n"
        "If I had learned, I would have\n"
        "passed the test.\n"
        "   = Wenn ich gelernt hätte,\n"
        "     hätte ich den Test bestanden."
    },
    {
        "Passiv",
        "be + 3. Form (Partizip)\n"
        "Wichtig ist die Handlung, nicht\n"
        "wer sie macht.\n"
        "English is spoken here.\n"
        "   = Hier wird Englisch gesprochen.\n"
        "The board was soldered by Tom.\n"
        "   = ... wurde von Tom gelötet.\n"
        "Present: is made, Past: was made\n"
        "Perfect: has been made\n"
        "Zukunft: will be made"
    },
    {
        "Indirekte Rede",
        "Mit \"said\": Zeit eine Stufe\n"
        "zurück.\n"
        "\"I am tired.\" →\n"
        "   He said (that) he was tired.\n"
        "\"I like it.\" → She said she\n"
        "   liked it.\n"
        "\"I will come.\" → He said he\n"
        "   would come.\n"
        "Fragen: She asked if I was OK.\n"
        "Bitten: He told me to wait."
    },
    {
        "Relativsätze",
        "who = der/die (Personen)\n"
        "   the man who lives next door\n"
        "which = der/die/das (Dinge)\n"
        "   the car which I bought\n"
        "that = für beides möglich\n"
        "   the board that I soldered\n"
        "whose = dessen / deren\n"
        "   the girl whose dad is a cook\n"
        "where = wo\n"
        "   the town where I live"
    },
    {
        "Präpositionen Zeit",
        "at: Uhrzeit, feste Ausdrücke\n"
        "   at 6 o'clock, at night,\n"
        "   at the weekend (UK)\n"
        "on: Tage, Datum\n"
        "   on Monday, on 3 May\n"
        "in: Monate, Jahre, Tageszeiten\n"
        "   in July, in 2025,\n"
        "   in the morning\n"
        "for = seit/für (Zeitraum)\n"
        "since = seit (Zeitpunkt)"
    },
    {
        "Präpositionen Ort",
        "in = in (drinnen)\n"
        "   in the box, in London\n"
        "on = auf, an (Fläche)\n"
        "   on the table, on the wall\n"
        "at = an, bei (Punkt, Ort)\n"
        "   at the door, at school,\n"
        "   at home, at work\n"
        "under, next to, behind,\n"
        "in front of, between, opposite"
    },
    {
        "Gerund / Infinitiv",
        "Gerund = Verb-ing als Nomen\n"
        "   Swimming is fun.\n"
        "Nach enjoy, like, love, hate,\n"
        "finish, stop, mind, avoid: -ing\n"
        "   I enjoy reading.\n"
        "Nach want, need, decide, hope,\n"
        "plan, would like: to + Verb\n"
        "   I want to learn English.\n"
        "Nach Präpositionen: -ing\n"
        "   I'm good at drawing."
    },
    {
        "Question Tags",
        "Kurze Rückfrage am Satzende\n"
        "(= nicht wahr? oder?)\n"
        "Bejaht → verneinter Tag:\n"
        "   It's cold, isn't it?\n"
        "   You like pizza, don't you?\n"
        "Verneint → bejahter Tag:\n"
        "   He can't swim, can he?\n"
        "   You didn't go, did you?\n"
        "Hilfsverb wie im Satz, sonst\n"
        "do / does / did."
    },
    {
        "Uhrzeit",
        "What time is it?\n"
        "3:00 = three o'clock\n"
        "3:15 = (a) quarter past three\n"
        "3:30 = half past three\n"
        "   (nicht \"halb vier\"!)\n"
        "3:45 = (a) quarter to four\n"
        "3:10 = ten past three\n"
        "3:50 = ten to four\n"
        "am = vormittags, pm = nachmittags\n"
        "Oft auch: three fifteen"
    },
    {
        "Datum",
        "Ordinalzahlen: 1st first,\n"
        "2nd second, 3rd third, 4th fourth,\n"
        "5th fifth, 12th twelfth,\n"
        "20th twentieth, 21st twenty-first\n"
        "Datum UK: 3 May 2025\n"
        "   Sprich: the third of May\n"
        "Datum US: May 3, 2025\n"
        "   Sprich: May third\n"
        "Jahr: 2025 = twenty twenty-five"
    },
    {
        "Zahlen",
        "1,000 = one thousand\n"
        "   (Komma als Tausender-Trenner!)\n"
        "2.5 = two point five\n"
        "   (Punkt statt Komma!)\n"
        "100 = a / one hundred\n"
        "250 = two hundred and fifty (UK)\n"
        "1/2 = a half, 1/4 = a quarter\n"
        "0 = zero, oh (Telefon), nil (Sport)\n"
        "Kein Plural-s: two hundred,\n"
        "three thousand"
    },
    {
        "False Friends",
        "become = werden (nicht bekommen)\n"
        "get = bekommen\n"
        "gift = Geschenk (nicht Gift)\n"
        "handy = praktisch\n"
        "   (Handy = mobile phone)\n"
        "chef = Koch (Chef = boss)\n"
        "also = auch (dt. also = so)\n"
        "actual = tatsächlich (nicht aktuell)\n"
        "current = aktuell\n"
        "eventually = schließlich\n"
        "sensible = vernünftig\n"
        "sensitive = empfindlich"
    },
// INHALT-GRAMMATIK-ENDE
};


// ============================================================
// UNTERMENÜ UND SEITEN
// ============================================================

// Platz für die Reihenfolge der Karten (für das Mischen) und
// für die Gewusst-Markierungen (1 Bit pro Karte)
static uint16_t vokabel_reihenfolge[ANZAHL_VON(VOKABELN)];
static uint16_t satz_reihenfolge[ANZAHL_VON(SAETZE)];
static uint8_t  vokabel_gewusst[(ANZAHL_VON(VOKABELN) + 7) / 8];
static uint8_t  satz_gewusst[(ANZAHL_VON(SAETZE) + 7) / 8];

// Titel, Karten, Anzahl, Reihenfolge, Gewusst, Name im Flash,
// umkehrbar, Vorderseite als Code, dann Startwerte
static Stapel vokabel_stapel = { "VOKABELN", VOKABELN, ANZAHL_VON(VOKABELN),
                                 vokabel_reihenfolge, vokabel_gewusst, "g_en_vok",
                                 true, false, 0, false, false, false };
static Stapel satz_stapel    = { "SÄTZE", SAETZE, ANZAHL_VON(SAETZE),
                                 satz_reihenfolge, satz_gewusst, "g_en_saetze",
                                 true, false, 0, false, false, false };


// Vokabel-Quiz: Frage ist das Wort, Antworten sind Übersetzungen.
// "Zuerst Deutsch" dreht das um.
static void vokabel_frage(lv_obj_t *bereich, int i)
{
    lv_obj_t *label = lv_label_create(bereich);
    lv_label_set_text(label, einstellungen.deutsch_zuerst ? VOKABELN[i].hinten : VOKABELN[i].vorne);
    lv_obj_set_style_text_font(label, FONT_GROSS, 0);
    lv_obj_center(label);
}

static const char *vokabel_antwort(int i)
{
    return einstellungen.deutsch_zuerst ? VOKABELN[i].vorne : VOKABELN[i].hinten;
}

static AuswahlQuiz vokabel_quiz = { "VOKABEL-QUIZ", ANZAHL_VON(VOKABELN),
                                    vokabel_frage, vokabel_antwort, 0, 0 };

static Lernkarte grammatik_karte(int i)
{
    return Lernkarte{ GRAMMATIK[i].titel, nullptr, GRAMMATIK[i].text, nullptr };
}

static Lernstapel grammatik_stapel = { "GRAMMATIK", ANZAHL_VON(GRAMMATIK), grammatik_karte,
                                       nullptr, 0, nullptr, 0, nullptr };


// ------------------------------------------------------------
// Suchliste: Vokabeln, Sätze und Grammatik
// ------------------------------------------------------------

static int  vok_anzahl() { return ANZAHL_VON(VOKABELN); }
static void vok_text(int i, const char **a, const char **b) { *a = VOKABELN[i].vorne; *b = VOKABELN[i].hinten; }
static void vok_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(vokabel_stapel, i, z); }

static int  satz_anzahl() { return ANZAHL_VON(SAETZE); }
static void satz_text(int i, const char **a, const char **b) { *a = SAETZE[i].vorne; *b = SAETZE[i].hinten; }
static void satz_oeffnen(int i, lv_event_cb_t z) { show_karten_bei(satz_stapel, i, z); }

static int  gram_anzahl() { return ANZAHL_VON(GRAMMATIK); }
static void gram_text(int i, const char **a, const char **b) { *a = GRAMMATIK[i].titel; *b = "Grammatik"; }
static void gram_oeffnen(int i, lv_event_cb_t z)
{
    grammatik_stapel.current = i;
    show_lernkarten(grammatik_stapel, z);
}

static const ListenQuelle ENGLISCH_QUELLEN[] =
{
    { vok_anzahl,  vok_text,  vok_oeffnen },
    { satz_anzahl, satz_text, satz_oeffnen },
    { gram_anzahl, gram_text, gram_oeffnen },
};


// Zurück-Button der Unterseiten: zurück ins Englisch-Menü
static void back_to_englisch(lv_event_t *event) { show_englisch(); }

static void vokabeln_clicked(lv_event_t *event)  { show_karten(vokabel_stapel, back_to_englisch); }
static void saetze_clicked(lv_event_t *event)    { show_karten(satz_stapel, back_to_englisch); }
static void grammatik_clicked(lv_event_t *event) { show_lernkarten(grammatik_stapel, back_to_englisch); }
static Liste englisch_liste = { "ENGLISCH", ENGLISCH_QUELLEN, ANZAHL_VON(ENGLISCH_QUELLEN),
                                back_to_englisch, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(englisch_liste); }

static void quiz_clicked(lv_event_t *event)
{
    // Jedes Öffnen beginnt eine neue Runde
    vokabel_quiz.richtige = 0;
    vokabel_quiz.gestellt = 0;
    show_auswahl_quiz(vokabel_quiz, back_to_englisch);
}


void show_englisch()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("ENGLISCH");

    // lv_label_set_text kopiert den Text, deshalb reichen
    // kurzlebige Puffer für die Beschriftung mit Anzahl.
    char text[3][32];
    snprintf(text[0], sizeof(text[0]), "VOKABELN (%d)", ANZAHL_VON(VOKABELN));
    snprintf(text[1], sizeof(text[1]), "SÄTZE (%d)", ANZAHL_VON(SAETZE));
    snprintf(text[2], sizeof(text[2]), "GRAMMATIK (%d)", ANZAHL_VON(GRAMMATIK));

    const MenuEintrag eintraege[] =
    {
        { text[0], vokabeln_clicked },
        { text[1], saetze_clicked },
        { text[2], grammatik_clicked },
        { "VOKABEL-QUIZ", quiz_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));
    create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void englisch_fortschritt_zuruecksetzen()
{
    // Beim nächsten Öffnen wird neu sortiert bzw. neu gemischt
    // und wieder bei Karte 1 begonnen.
    stapel_zuruecksetzen(vokabel_stapel);
    stapel_zuruecksetzen(satz_stapel);
    grammatik_stapel.current = 0;
}

void englisch_gewusst_loeschen()
{
    stapel_gewusst_loeschen(vokabel_stapel);
    stapel_gewusst_loeschen(satz_stapel);
}

int englisch_anzahl_gewusst()
{
    return stapel_anzahl_gewusst(vokabel_stapel) + stapel_anzahl_gewusst(satz_stapel);
}

int anzahl_englisch_vokabeln()  { return ANZAHL_VON(VOKABELN); }
int anzahl_englisch_saetze()    { return ANZAHL_VON(SAETZE); }
int anzahl_englisch_grammatik() { return ANZAHL_VON(GRAMMATIK); }
