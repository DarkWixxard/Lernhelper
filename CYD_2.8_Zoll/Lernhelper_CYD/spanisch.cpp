// ============================================================
// SPANISCH
//
// Untermenü mit drei Bereichen:
//
//   +--------------------------------+
//   | <          SPANISCH            |
//   |   +------------------------+   |
//   |   |    VOKABELN (693)      |   |
//   |   +------------------------+   |
//   |   |    SÄTZE (123)         |   |
//   |   +------------------------+   |
//   |   |    GRAMMATIK (40)      |   |
//   |   +------------------------+   |
//   |   |    VOKABEL-QUIZ        |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// Vokabeln und Sätze sind Karteikarten: Die Karte zeigt das
// Spanische, Antippen deckt das Deutsche auf (karten.cpp).
//
// Das Vokabel-Quiz zeigt ein Wort und vier Übersetzungen zur
// Auswahl (auswahl.cpp).
//
// Die Lupe oben rechts öffnet eine Suchliste mit allen Vokabeln,
// Sätzen und Grammatik-Themen (liste.cpp).
//
// Grammatik zeigt pro Karte ein Thema, z. B. eine Konjugation
// (lernkarten.cpp).
//
// Die eigene Schrift (lernfont) kann á é í ó ú ñ ¿ ¡ und ä ö ü ß.
// ============================================================

#include <stdio.h>
#include "screens.h"


// ------------------------------------------------------------
// Inhalte: Vokabeln
// ------------------------------------------------------------
//
// { "Spanisch", "Deutsch" }, neue Vokabeln einfach dazuschreiben.

static const Karte VOKABELN[] =
{
    // --- Begrüßung und Höflichkeit ------------------------
    { "hola",           "hallo" },
    { "gracias",        "danke" },
    { "buenas tardes",  "guten Tag" },
    { "buenas noches",  "gute Nacht" },
    { "hasta luego",    "bis dann" },
    { "hasta pronto",   "bis bald" },
    { "por favor",      "bitte" },
    { "muchas gracias", "vielen Dank" },
    { "de nada",        "gern geschehen" },
    { "lo siento",      "es tut mir leid" },
    { "no",             "nein" },
    { "bienvenido",     "willkommen" },
    { "encantado",      "sehr erfreut" },
    { "estoy bien",     "mir geht es gut" },
    { "el amigo",       "der Freund" },
    { "la amiga",       "die Freundin" },

    // --- Zahlen --------------------------------------------
    { "uno",    "eins" },
    { "dos",    "zwei" },
    { "tres",   "drei" },
    { "cuatro", "vier" },
    { "seis",   "sechs" },
    { "siete",  "sieben" },
    { "ocho",   "acht" },
    { "nueve",  "neun" },
    { "diez",   "zehn" },
    { "once",   "elf" },
    { "trece",  "dreizehn" },
    { "veinte", "zwanzig" },
    { "cien",   "hundert" },
    { "mil",    "tausend" },

    // --- Farben --------------------------------------------
    { "rojo",     "rot" },
    { "azul",     "blau" },
    { "amarillo", "gelb" },
    { "negro",    "schwarz" },
    { "gris",     "grau" },
    { "naranja",  "orange" },
    { "rosa",     "rosa" },
    { "morado",   "lila" },
    { "dorado",   "golden" },
    { "plateado", "silbern" },

    // --- Familie -------------------------------------------
    { "la familia", "die Familie" },
    { "la madre",   "die Mutter" },
    { "el padre",   "der Vater" },
    { "los padres", "die Eltern" },
    { "el hermano", "der Bruder" },
    { "la hermana", "die Schwester" },
    { "el hijo",    "der Sohn" },
    { "la hija",    "die Tochter" },
    { "el abuelo",  "der Opa" },
    { "la abuela",  "die Oma" },
    { "el primo",   "der Cousin" },
    { "la prima",   "die Cousine" },
    { "el marido",  "der Ehemann" },
    { "la esposa",  "die Ehefrau" },

    // --- Tiere ---------------------------------------------
    { "el perro",     "der Hund" },
    { "el gato",      "die Katze" },
    { "el caballo",   "das Pferd" },
    { "la vaca",      "die Kuh" },
    { "el cerdo",     "das Schwein" },
    { "la oveja",     "das Schaf" },
    { "la gallina",   "das Huhn" },
    { "el pato",      "die Ente" },
    { "el conejo",    "das Kaninchen" },
    { "el burro",     "der Esel" },
    { "el pez",       "der Fisch" },
    { "el lobo",      "der Wolf" },
    { "el zorro",     "der Fuchs" },
    { "el tigre",     "der Tiger" },
    { "el elefante",  "der Elefant" },
    { "el mono",      "der Affe" },
    { "la serpiente", "die Schlange" },
    { "la rana",      "der Frosch" },
    { "la abeja",     "die Biene" },
    { "la mariposa",  "der Schmetterling" },
    { "la ballena",   "der Wal" },

    // --- Essen und Trinken ---------------------------------
    { "la comida",      "das Essen" },
    { "la cena",        "das Abendessen" },
    { "el agua",        "das Wasser" },
    { "la leche",       "die Milch" },
    { "el zumo",        "der Saft" },
    { "la cerveza",     "das Bier" },
    { "el vino",        "der Wein" },
    { "el pan",         "das Brot" },
    { "la mantequilla", "die Butter" },
    { "el huevo",       "das Ei" },
    { "la carne",       "das Fleisch" },
    { "el pescado",     "der Fisch" },
    { "el arroz",       "der Reis" },
    { "la patata",      "die Kartoffel" },
    { "el tomate",      "die Tomate" },
    { "la cebolla",     "die Zwiebel" },
    { "la ensalada",    "der Salat" },
    { "la sopa",        "die Suppe" },
    { "la sal",         "das Salz" },
    { "la manzana",     "der Apfel" },
    { "la naranja",     "die Orange" },
    { "la pera",        "die Birne" },
    { "la uva",         "die Traube" },
    { "la fresa",       "die Erdbeere" },
    { "el pastel",      "der Kuchen" },
    { "el helado",      "das Eis" },

    // --- Körper --------------------------------------------
    { "la cabeza",  "der Kopf" },
    { "el pelo",    "die Haare" },
    { "la cara",    "das Gesicht" },
    { "el ojo",     "das Auge" },
    { "la nariz",   "die Nase" },
    { "la boca",    "der Mund" },
    { "la oreja",   "das Ohr" },
    { "el diente",  "der Zahn" },
    { "el cuello",  "der Hals" },
    { "el hombro",  "die Schulter" },
    { "el brazo",   "der Arm" },
    { "la mano",    "die Hand" },
    { "el dedo",    "der Finger" },
    { "la pierna",  "das Bein" },
    { "la rodilla", "das Knie" },

    // --- Zu Hause ------------------------------------------
    { "la casa",       "das Haus" },
    { "la ventana",    "das Fenster" },
    { "la mesa",       "der Tisch" },
    { "la silla",      "der Stuhl" },
    { "la cama",       "das Bett" },
    { "el dormitorio", "das Schlafzimmer" },
    { "el espejo",     "der Spiegel" },
    { "el reloj",      "die Uhr" },
    { "la ropa",       "die Kleidung" },
    { "la taza",       "die Tasse" },
    { "el vaso",       "das Glas" },
    { "el plato",      "der Teller" },
    { "el cuchillo",   "das Messer" },
    { "el tenedor",    "die Gabel" },
    { "el coche",      "das Auto" },
    { "la bicicleta",  "das Fahrrad" },

    // --- Schule --------------------------------------------
    { "el libro",     "das Buch" },
    { "el colegio",   "die Schule" },
    { "la clase",     "die Klasse" },
    { "el profesor",  "der Lehrer" },
    { "la profesora", "die Lehrerin" },
    { "el cuaderno",  "das Heft" },
    { "la goma",      "der Radiergummi" },
    { "la mochila",   "der Rucksack" },
    { "la pizarra",   "die Tafel" },
    { "el ordenador", "der Computer" },
    { "los deberes",  "die Hausaufgaben" },
    { "el examen",    "die Klassenarbeit" },
    { "la pregunta",  "die Frage" },
    { "la respuesta", "die Antwort" },

    // --- Verben --------------------------------------------
    { "ser",       "sein" },
    { "estar",     "sein (Zustand)" },
    { "tener",     "haben" },
    { "hacer",     "machen" },
    { "ir",        "gehen" },
    { "venir",     "kommen" },
    { "comer",     "essen" },
    { "beber",     "trinken" },
    { "hablar",    "sprechen" },
    { "vivir",     "wohnen, leben" },
    { "dormir",    "schlafen" },
    { "leer",      "lesen" },
    { "escribir",  "schreiben" },
    { "ver",       "sehen" },
    { "mirar",     "anschauen" },
    { "jugar",     "spielen" },
    { "trabajar",  "arbeiten" },
    { "estudiar",  "lernen, studieren" },
    { "comprar",   "kaufen" },
    { "pagar",     "bezahlen" },
    { "correr",    "rennen" },
    { "saltar",    "springen" },
    { "nadar",     "schwimmen" },
    { "cantar",    "singen" },
    { "bailar",    "tanzen" },
    { "cocinar",   "kochen" },
    { "querer",    "wollen, lieben" },
    { "saber",     "wissen" },
    { "pensar",    "denken" },
    { "llamar",    "rufen, anrufen" },
    { "buscar",    "suchen" },
    { "encontrar", "finden" },
    { "esperar",   "warten, hoffen" },
    { "viajar",    "reisen" },
    { "llegar",    "ankommen" },
    { "salir",     "hinausgehen" },
    { "entrar",    "hereinkommen" },
    { "ayudar",    "helfen" },
    { "preguntar", "fragen" },
    { "contestar", "antworten" },
    { "limpiar",   "putzen" },
    { "lavar",     "waschen" },
    { "dibujar",   "zeichnen" },
    { "pintar",    "malen" },

    // --- Adjektive -----------------------------------------
    { "bueno",      "gut" },
    { "malo",       "schlecht" },
    { "nuevo",      "neu" },
    { "viejo",      "alt" },
    { "joven",      "jung" },
    { "alto",       "hoch" },
    { "bajo",       "klein, niedrig" },
    { "largo",      "lang" },
    { "corto",      "kurz" },
    { "lento",      "langsam" },
    { "fuerte",     "stark" },
    { "gordo",      "dick" },
    { "caro",       "teuer" },
    { "barato",     "billig" },
    { "limpio",     "sauber" },
    { "sucio",      "schmutzig" },
    { "abierto",    "offen" },
    { "cerrado",    "geschlossen" },
    { "lleno",      "voll" },
    { "rico",       "reich, lecker" },
    { "pobre",      "arm" },
    { "triste",     "traurig" },
    { "contento",   "zufrieden" },
    { "aburrido",   "langweilig" },
    { "divertido",  "lustig" },
    { "tranquilo",  "ruhig" },
    { "enfermo",    "krank" },
    { "importante", "wichtig" },
    { "correcto",   "richtig" },
    { "falso",      "falsch" },

    // --- Zeit ----------------------------------------------
    { "hoy",              "heute" },
    { "ayer",             "gestern" },
    { "ahora",            "jetzt" },
    { "siempre",          "immer" },
    { "nunca",            "nie" },
    { "a veces",          "manchmal" },
    { "la hora",          "die Stunde" },
    { "el minuto",        "die Minute" },
    { "la semana",        "die Woche" },
    { "el fin de semana", "das Wochenende" },
    { "el mes",           "der Monat" },
    { "la noche",         "die Nacht" },

    // --- Wochentage und Monate -----------------------------
    { "lunes",      "Montag" },
    { "martes",     "Dienstag" },
    { "jueves",     "Donnerstag" },
    { "viernes",    "Freitag" },
    { "domingo",    "Sonntag" },
    { "enero",      "Januar" },
    { "febrero",    "Februar" },
    { "abril",      "April" },
    { "mayo",       "Mai" },
    { "junio",      "Juni" },
    { "julio",      "Juli" },
    { "agosto",     "August" },
    { "septiembre", "September" },
    { "octubre",    "Oktober" },
    { "noviembre",  "November" },
    { "diciembre",  "Dezember" },

    // --- Wetter und Natur ----------------------------------
    { "el sol",      "die Sonne" },
    { "la luna",     "der Mond" },
    { "la estrella", "der Stern" },
    { "el cielo",    "der Himmel" },
    { "la nube",     "die Wolke" },
    { "la lluvia",   "der Regen" },
    { "la nieve",    "der Schnee" },
    { "el viento",   "der Wind" },
    { "llueve",      "es regnet" },
    { "nieva",       "es schneit" },
    { "hace calor",  "es ist warm" },
    { "hace sol",    "es ist sonnig" },
    { "el mar",      "das Meer" },
    { "la playa",    "der Strand" },
    { "la isla",     "die Insel" },
    { "el lago",     "der See" },
    { "el bosque",   "der Wald" },
    { "la flor",     "die Blume" },
    { "la piedra",   "der Stein" },
    { "la tierra",   "die Erde" },
    { "el fuego",    "das Feuer" },

    // --- In der Stadt --------------------------------------
    { "la ciudad",      "die Stadt" },
    { "el pueblo",      "das Dorf" },
    { "la tienda",      "der Laden" },
    { "el mercado",     "der Markt" },
    { "el parque",      "der Park" },
    { "el hospital",    "das Krankenhaus" },
    { "la farmacia",    "die Apotheke" },
    { "la iglesia",     "die Kirche" },
    { "el museo",       "das Museum" },
    { "la biblioteca",  "die Bibliothek" },
    { "el banco",       "die Bank" },
    { "el hotel",       "das Hotel" },
    { "el restaurante", "das Restaurant" },
    { "el tren",        "der Zug" },
    { "el barco",       "das Schiff" },
    { "el aeropuerto",  "der Flughafen" },
    { "a la derecha",   "rechts" },
    { "a la izquierda", "links" },
    { "todo recto",     "geradeaus" },
    { "cerca",          "nah" },
    { "lejos",          "weit weg" },

    // --- Kleine Wörter -------------------------------------
    { "y",      "und" },
    { "o",      "oder" },
    { "pero",   "aber" },
    { "porque", "weil" },
    { "con",    "mit" },
    { "sin",    "ohne" },
    { "muy",    "sehr" },
    { "mucho",  "viel" },
    { "poco",   "wenig" },
    { "todo",   "alles" },
    { "nada",   "nichts" },
    { "algo",   "etwas" },

    // --- Nützliche Sätze -----------------------------------
    { "tengo hambre",  "ich habe Hunger" },
    { "tengo sed",     "ich habe Durst" },
    { "me gusta",      "ich mag das" },
    { "no entiendo",   "ich verstehe nicht" },
    { "te quiero",     "ich hab dich lieb" },
    { "buen provecho", "guten Appetit" },
    { "vale",          "okay" },
    { "claro",         "klar" },

    // --- Begrüßung und Höflichkeit (mit Akzenten) ----------
    { "adiós",              "tschüss" },
    { "buenos días",        "guten Morgen" },
    { "sí",                 "ja" },
    { "hasta mañana",       "bis morgen" },
    { "¿qué tal?",          "wie geht's?" },
    { "perdón",             "Entschuldigung" },
    { "con permiso",        "darf ich mal vorbei?" },
    { "el señor",           "der Herr" },
    { "la señora",          "die Frau (Anrede)" },

    // --- Zahlen --------------------------------------------
    { "cinco",              "fünf" },
    { "doce",               "zwölf" },
    { "catorce",            "vierzehn" },
    { "quince",             "fünfzehn" },
    { "dieciséis",          "sechzehn" },
    { "diecisiete",         "siebzehn" },
    { "dieciocho",          "achtzehn" },
    { "diecinueve",         "neunzehn" },
    { "veintiuno",          "einundzwanzig" },
    { "treinta",            "dreißig" },
    { "cuarenta",           "vierzig" },
    { "cincuenta",          "fünfzig" },
    { "sesenta",            "sechzig" },
    { "setenta",            "siebzig" },
    { "ochenta",            "achtzig" },
    { "noventa",            "neunzig" },
    { "doscientos",         "zweihundert" },
    { "quinientos",         "fünfhundert" },
    { "un millón",          "eine Million" },
    { "primero",            "erster" },
    { "segundo",            "zweiter" },
    { "tercero",            "dritter" },
    { "último",             "letzter" },
    { "la mitad",           "die Hälfte" },
    { "el número",          "die Zahl, die Nummer" },

    // --- Farben --------------------------------------------
    { "verde",              "grün" },
    { "blanco",             "weiß" },
    { "marrón",             "braun" },
    { "oscuro",             "dunkel" },

    // --- Familie und Menschen ------------------------------
    { "el tío",             "der Onkel" },
    { "la tía",             "die Tante" },
    { "el nieto",           "der Enkel" },
    { "la nieta",           "die Enkelin" },
    { "el bebé",            "das Baby" },
    { "el niño",            "das Kind, der Junge" },
    { "la niña",            "das Mädchen (Kind)" },
    { "el chico",           "der Junge" },
    { "la chica",           "das Mädchen" },
    { "el hombre",          "der Mann" },
    { "la mujer",           "die Frau" },
    { "el novio",           "der feste Freund" },
    { "la novia",           "die feste Freundin" },
    { "los hermanos",       "die Geschwister" },
    { "el vecino",          "der Nachbar" },
    { "la gente",           "die Leute" },

    // --- Tiere ---------------------------------------------
    { "el pájaro",          "der Vogel" },
    { "el ratón",           "die Maus" },
    { "el oso",             "der Bär" },
    { "el león",            "der Löwe" },
    { "la jirafa",          "die Giraffe" },
    { "la tortuga",         "die Schildkröte" },
    { "la araña",           "die Spinne" },
    { "la mosca",           "die Fliege" },
    { "el delfín",          "der Delfin" },
    { "el tiburón",         "der Hai" },
    { "la hormiga",         "die Ameise" },
    { "el águila",          "der Adler" },
    { "el toro",            "der Stier" },
    { "la cabra",           "die Ziege" },

    // --- Essen und Trinken ---------------------------------
    { "el desayuno",        "das Frühstück" },
    { "el almuerzo",        "das Mittagessen" },
    { "la fruta",           "das Obst" },
    { "la verdura",         "das Gemüse" },
    { "el queso",           "der Käse" },
    { "el jamón",           "der Schinken" },
    { "el pollo",           "das Hähnchen" },
    { "la zanahoria",       "die Karotte" },
    { "el plátano",         "die Banane" },
    { "el limón",           "die Zitrone" },
    { "el azúcar",          "der Zucker" },
    { "el aceite",          "das Öl" },
    { "el chocolate",       "die Schokolade" },
    { "el café",            "der Kaffee" },
    { "el té",              "der Tee" },
    { "el refresco",        "die Limo" },
    { "la galleta",         "der Keks" },
    { "el bocadillo",       "das belegte Brötchen" },
    { "las patatas fritas", "die Pommes" },
    { "la cuchara",         "der Löffel" },
    { "la botella",         "die Flasche" },
    { "delicioso",          "lecker" },
    { "dulce",              "süß" },
    { "picante",            "scharf" },

    // --- Körper und Gesundheit -----------------------------
    { "el pie",             "der Fuß" },
    { "la espalda",         "der Rücken" },
    { "el estómago",        "der Magen" },
    { "el corazón",         "das Herz" },
    { "la piel",            "die Haut" },
    { "la garganta",        "der Hals (innen)" },
    { "la lengua",          "die Zunge, die Sprache" },
    { "el labio",           "die Lippe" },
    { "el médico",          "der Arzt" },
    { "la médica",          "die Ärztin" },
    { "la medicina",        "das Medikament" },
    { "el dolor",           "der Schmerz" },
    { "me duele la cabeza", "ich habe Kopfschmerzen" },

    // --- Kleidung ------------------------------------------
    { "la camiseta",        "das T-Shirt" },
    { "la camisa",          "das Hemd" },
    { "los pantalones",     "die Hose" },
    { "la falda",           "der Rock" },
    { "el vestido",         "das Kleid" },
    { "la chaqueta",        "die Jacke" },
    { "el abrigo",          "der Mantel" },
    { "los zapatos",        "die Schuhe" },
    { "los calcetines",     "die Socken" },
    { "la gorra",           "die Mütze, die Kappe" },
    { "la bufanda",         "der Schal" },
    { "los guantes",        "die Handschuhe" },
    { "las gafas",          "die Brille" },
    { "el bolso",           "die Tasche" },

    // --- Zu Hause ------------------------------------------
    { "la cocina",          "die Küche" },
    { "el baño",            "das Bad" },
    { "el salón",           "das Wohnzimmer" },
    { "la habitación",      "das Zimmer" },
    { "la puerta",          "die Tür" },
    { "el suelo",           "der Boden" },
    { "la pared",           "die Wand" },
    { "la escalera",        "die Treppe" },
    { "el jardín",          "der Garten" },
    { "la llave",           "der Schlüssel" },
    { "la lámpara",         "die Lampe" },
    { "el sofá",            "das Sofa" },
    { "la nevera",          "der Kühlschrank" },
    { "el armario",         "der Schrank" },
    { "la ducha",           "die Dusche" },
    { "el piso",            "die Wohnung, das Stockwerk" },

    // --- Schule --------------------------------------------
    { "el lápiz",           "der Bleistift" },
    { "el bolígrafo",       "der Kuli" },
    { "la regla",           "das Lineal" },
    { "las tijeras",        "die Schere" },
    { "el diccionario",     "das Wörterbuch" },
    { "la asignatura",      "das Schulfach" },
    { "las matemáticas",    "Mathe" },
    { "la física",          "Physik" },
    { "la historia",        "Geschichte" },
    { "el inglés",          "Englisch" },
    { "el recreo",          "die Pause" },
    { "el alumno",          "der Schüler" },
    { "la alumna",          "die Schülerin" },
    { "la nota",            "die Note" },
    { "el horario",         "der Stundenplan" },
    { "aprender",           "lernen" },
    { "enseñar",            "lehren, zeigen" },

    // --- Verben --------------------------------------------
    { "abrir",              "öffnen" },
    { "cerrar",             "schließen" },
    { "empezar",            "anfangen" },
    { "terminar",           "beenden" },
    { "poder",              "können" },
    { "deber",              "müssen, sollen" },
    { "necesitar",          "brauchen" },
    { "decir",              "sagen" },
    { "dar",                "geben" },
    { "poner",              "stellen, legen" },
    { "traer",              "bringen" },
    { "llevar",             "tragen, mitnehmen" },
    { "volver",             "zurückkommen" },
    { "conocer",            "kennen" },
    { "entender",           "verstehen" },
    { "olvidar",            "vergessen" },
    { "recordar",           "sich erinnern" },
    { "perder",             "verlieren" },
    { "ganar",              "gewinnen, verdienen" },
    { "vender",             "verkaufen" },
    { "usar",               "benutzen" },
    { "cambiar",            "ändern, tauschen" },
    { "creer",              "glauben" },
    { "oír",                "hören" },
    { "escuchar",           "zuhören" },
    { "tocar",              "berühren, spielen (Instrument)" },
    { "caminar",            "gehen, laufen" },
    { "subir",              "hinaufgehen" },
    { "bajar",              "hinuntergehen" },
    { "llamarse",           "heißen" },
    { "levantarse",         "aufstehen" },
    { "ducharse",           "duschen" },
    { "acostarse",          "ins Bett gehen" },
    { "despertarse",        "aufwachen" },
    { "sentarse",           "sich setzen" },
    { "encantar",           "sehr gefallen" },
    { "preferir",           "lieber mögen" },
    { "pedir",              "bestellen, bitten" },
    { "probar",             "probieren" },
    { "enviar",             "schicken" },
    { "recibir",            "bekommen" },
    { "contar",             "zählen, erzählen" },
    { "explicar",           "erklären" },
    { "descansar",          "sich ausruhen" },
    { "celebrar",           "feiern" },
    { "invitar",            "einladen" },
    { "conducir",           "Auto fahren" },
    { "volar",              "fliegen" },
    { "regalar",            "schenken" },

    // --- Adjektive -----------------------------------------
    { "grande",             "groß" },
    { "pequeño",            "klein" },
    { "bonito",             "schön" },
    { "feo",                "hässlich" },
    { "guapo",              "hübsch, gutaussehend" },
    { "fácil",              "leicht, einfach" },
    { "difícil",            "schwierig" },
    { "rápido",             "schnell" },
    { "caliente",           "heiß, warm" },
    { "frío",               "kalt" },
    { "cansado",            "müde" },
    { "nervioso",           "nervös" },
    { "feliz",              "glücklich" },
    { "simpático",          "nett" },
    { "inteligente",        "klug" },
    { "amable",             "freundlich" },
    { "tímido",             "schüchtern" },
    { "delgado",            "schlank, dünn" },
    { "mayor",              "älter" },
    { "menor",              "jünger" },
    { "mejor",              "besser" },
    { "peor",               "schlechter" },
    { "libre",              "frei" },
    { "ocupado",            "beschäftigt, besetzt" },
    { "listo",              "fertig, schlau" },
    { "seguro",             "sicher" },
    { "peligroso",          "gefährlich" },
    { "interesante",        "interessant" },
    { "famoso",             "berühmt" },
    { "moderno",            "modern" },
    { "antiguo",            "alt, antik" },
    { "pesado",             "schwer" },
    { "ligero",             "leicht (Gewicht)" },
    { "mojado",             "nass" },
    { "seco",               "trocken" },

    // --- Zeit ----------------------------------------------
    { "mañana",             "morgen" },
    { "la mañana",          "der Morgen" },
    { "la tarde",           "der Nachmittag" },
    { "el día",             "der Tag" },
    { "el año",             "das Jahr" },
    { "temprano",           "früh" },
    { "tarde",              "spät" },
    { "pronto",             "bald" },
    { "todavía",            "noch" },
    { "ya",                 "schon" },
    { "después",            "danach" },
    { "antes",              "vorher" },
    { "anoche",             "gestern Abend" },
    { "pasado mañana",      "übermorgen" },
    { "miércoles",          "Mittwoch" },
    { "sábado",             "Samstag" },
    { "marzo",              "März" },
    { "la primavera",       "der Frühling" },
    { "el verano",          "der Sommer" },
    { "el otoño",           "der Herbst" },
    { "el invierno",        "der Winter" },
    { "el cumpleaños",      "der Geburtstag" },
    { "las vacaciones",     "die Ferien" },
    { "la fiesta",          "die Party, das Fest" },

    // --- Wetter und Natur ----------------------------------
    { "hace frío",          "es ist kalt" },
    { "hace viento",        "es ist windig" },
    { "hace buen tiempo",   "das Wetter ist schön" },
    { "está nublado",       "es ist bewölkt" },
    { "la tormenta",        "das Gewitter" },
    { "el arco iris",       "der Regenbogen" },
    { "el río",             "der Fluss" },
    { "la montaña",         "der Berg" },
    { "el árbol",           "der Baum" },
    { "la hoja",            "das Blatt" },
    { "el campo",           "das Feld, das Land" },
    { "la arena",           "der Sand" },
    { "el hielo",           "das Eis (gefroren)" },

    // --- Stadt und Reisen ----------------------------------
    { "la calle",           "die Straße" },
    { "la plaza",           "der Platz" },
    { "el semáforo",        "die Ampel" },
    { "la estación",        "der Bahnhof" },
    { "el autobús",         "der Bus" },
    { "el metro",           "die U-Bahn" },
    { "el billete",         "die Fahrkarte" },
    { "la maleta",          "der Koffer" },
    { "el pasaporte",       "der Reisepass" },
    { "el mapa",            "die Landkarte" },
    { "la entrada",         "der Eingang" },
    { "la salida",          "der Ausgang" },
    { "el puente",          "die Brücke" },
    { "el castillo",        "die Burg, das Schloss" },
    { "la panadería",       "die Bäckerei" },
    { "el supermercado",    "der Supermarkt" },
    { "el cine",            "das Kino" },
    { "la policía",         "die Polizei" },
    { "el avión",           "das Flugzeug" },

    // --- Freizeit ------------------------------------------
    { "el fútbol",          "der Fußball" },
    { "el baloncesto",      "der Basketball" },
    { "el deporte",         "der Sport" },
    { "la música",          "die Musik" },
    { "la película",        "der Film" },
    { "la canción",         "das Lied" },
    { "el juego",           "das Spiel" },
    { "el videojuego",      "das Videospiel" },
    { "la foto",            "das Foto" },
    { "el móvil",           "das Handy" },
    { "la televisión",      "das Fernsehen" },
    { "la guitarra",        "die Gitarre" },
    { "el partido",         "das Spiel (Sport)" },
    { "el equipo",          "die Mannschaft" },
    { "la piscina",         "das Schwimmbad" },
    { "ir de compras",      "einkaufen gehen" },

    // --- Berufe --------------------------------------------
    { "el trabajo",         "die Arbeit" },
    { "el electricista",    "der Elektriker" },
    { "el ingeniero",       "der Ingenieur" },
    { "el mecánico",        "der Mechaniker" },
    { "el cocinero",        "der Koch" },
    { "el camarero",        "der Kellner" },
    { "el bombero",         "der Feuerwehrmann" },
    { "el policía",         "der Polizist" },
    { "el informático",     "der Informatiker" },
    { "el jefe",            "der Chef" },
    { "la empresa",         "die Firma" },

    // --- Technik -------------------------------------------
    { "la electricidad",    "der Strom, die Elektrizität" },
    { "la corriente",       "der Strom (Stärke)" },
    { "la tensión",         "die Spannung" },
    { "la resistencia",     "der Widerstand" },
    { "el cable",           "das Kabel" },
    { "el enchufe",         "die Steckdose, der Stecker" },
    { "la pila",            "die Batterie" },
    { "el interruptor",     "der Schalter" },
    { "la bombilla",        "die Glühbirne" },
    { "el circuito",        "der Schaltkreis" },
    { "la pantalla",        "der Bildschirm" },
    { "el teclado",         "die Tastatur" },
    { "la contraseña",      "das Passwort" },
    { "el archivo",         "die Datei" },
    { "el programa",        "das Programm" },
    { "programar",          "programmieren" },
    { "descargar",          "herunterladen" },
    { "guardar",            "speichern, aufbewahren" },
    { "borrar",             "löschen" },
    { "encender",           "einschalten" },
    { "apagar",             "ausschalten" },
    { "cargar",             "laden, aufladen" },

    // --- Fragewörter ---------------------------------------
    { "¿qué?",              "was?" },
    { "¿quién?",            "wer?" },
    { "¿dónde?",            "wo?" },
    { "¿adónde?",           "wohin?" },
    { "¿de dónde?",         "woher?" },
    { "¿cuándo?",           "wann?" },
    { "¿cómo?",             "wie?" },
    { "¿por qué?",          "warum?" },
    { "¿cuánto?",           "wie viel?" },
    { "¿cuál?",             "welcher, welche?" },

    // --- Kleine Wörter -------------------------------------
    { "también",            "auch" },
    { "tampoco",            "auch nicht" },
    { "aquí",               "hier" },
    { "allí",               "dort" },
    { "encima de",          "auf, über" },
    { "debajo de",          "unter" },
    { "delante de",         "vor" },
    { "detrás de",          "hinter" },
    { "al lado de",         "neben" },
    { "entre",              "zwischen" },
    { "para",               "für" },
    { "desde",              "seit, von" },
    { "otra vez",           "noch einmal" },
    { "quizás",             "vielleicht" },
    { "más",                "mehr" },
    { "menos",              "weniger" },
    { "demasiado",          "zu viel" },
    { "casi",               "fast" },
    { "solo",               "nur, allein" },
    { "juntos",             "zusammen" },
    { "cada",               "jeder, jede" },
    { "otro",               "ein anderer" },

    // --- Gefühle -------------------------------------------
    { "el amor",            "die Liebe" },
    { "la alegría",         "die Freude" },
    { "el miedo",           "die Angst" },
    { "tener miedo",        "Angst haben" },
    { "tener sueño",        "müde sein" },
    { "tener frío",         "frieren" },
    { "tener razón",        "recht haben" },
    { "tener prisa",        "es eilig haben" },
    { "estar enfadado",     "wütend sein" },
    { "estar preocupado",   "besorgt sein" },
// INHALT-VOKABELN-ENDE (neue Vokabeln direkt hier drüber anfügen)
};


// ------------------------------------------------------------
// Inhalte: Sätze
// ------------------------------------------------------------
//
// Jeder Satz sollte auf der Karte höchstens 2 Zeilen lang sein.

static const Karte SAETZE[] =
{
    // --- Kennenlernen -----------------------------------
    { "¿Cómo estás?",                "Wie geht es dir?" },
    { "Estoy bien, gracias.",        "Mir geht es gut, danke." },
    { "¿Cómo te llamas?",            "Wie heißt du?" },
    { "Me llamo Ana.",               "Ich heiße Ana." },
    { "¿Cuántos años tienes?",       "Wie alt bist du?" },
    { "Tengo quince años.",          "Ich bin fünfzehn Jahre alt." },
    { "¿De dónde eres?",             "Woher kommst du?" },
    { "Soy de Alemania.",            "Ich komme aus Deutschland." },
    { "Vivo en Berlín.",             "Ich wohne in Berlin." },
    { "¿Tienes hermanos?",           "Hast du Geschwister?" },
    { "Mi hermano tiene un perro.",  "Mein Bruder hat einen Hund." },

    // --- Verstehen --------------------------------------
    { "Hablo un poco de español.",   "Ich spreche ein bisschen Spanisch." },
    { "No entiendo.",                "Ich verstehe nicht." },
    { "¿Puedes repetir, por favor?", "Kannst du das bitte wiederholen?" },
    { "¿Qué significa esto?",        "Was bedeutet das?" },
    { "¿Me ayudas, por favor?",      "Hilfst du mir bitte?" },
    { "Necesito ayuda.",             "Ich brauche Hilfe." },

    // --- Unterwegs und Einkaufen ------------------------
    { "¿Dónde está el baño?",        "Wo ist die Toilette?" },
    { "¿Dónde está la estación?",    "Wo ist der Bahnhof?" },
    { "Todo recto y luego a la derecha.", "Geradeaus und dann rechts." },
    { "¿Cuánto cuesta?",             "Wie viel kostet das?" },
    { "Quiero un agua, por favor.",  "Ich möchte ein Wasser, bitte." },
    { "La cuenta, por favor.",       "Die Rechnung, bitte." },

    // --- Gefühle und Vorlieben --------------------------
    { "Tengo hambre.",               "Ich habe Hunger." },
    { "Tengo sed.",                  "Ich habe Durst." },
    { "Estoy cansado.",              "Ich bin müde." },
    { "Me gusta la música.",         "Ich mag Musik." },
    { "No me gusta el café.",        "Ich mag keinen Kaffee." },

    // --- Alltag -----------------------------------------
    { "¿Qué hora es?",               "Wie spät ist es?" },
    { "Hoy hace calor.",             "Heute ist es heiß." },
    { "Está lloviendo.",             "Es regnet gerade." },
    { "¿Qué haces?",                 "Was machst du?" },
    { "Estoy en casa.",              "Ich bin zu Hause." },
    { "Voy al colegio.",             "Ich gehe zur Schule." },
    { "Mañana tengo un examen.",     "Morgen schreibe ich eine Arbeit." },

    // --- Verabreden -------------------------------------
    { "¿Quieres ir al cine?",        "Willst du ins Kino gehen?" },
    { "Sí, me encantaría.",          "Ja, sehr gern." },
    { "Lo siento, no puedo.",        "Tut mir leid, ich kann nicht." },
    { "¿A qué hora quedamos?",       "Um wie viel Uhr treffen wir uns?" },
    { "Nos vemos mañana.",           "Wir sehen uns morgen." },

    // --- Wünsche ----------------------------------------
    { "¡Que tengas un buen día!",    "Hab einen schönen Tag!" },
    { "¡Buen fin de semana!",        "Schönes Wochenende!" },
    { "¡Feliz cumpleaños!",          "Alles Gute zum Geburtstag!" },
    { "¡Buena suerte!",              "Viel Glück!" },

    // --- Kennenlernen --------------------------------------
    { "¿Qué tal?",                    "Wie geht's?" },
    { "Mucho gusto.",                 "Freut mich." },
    { "Este es mi amigo Pablo.",      "Das ist mein Freund Pablo." },
    { "¿Dónde vives?",                "Wo wohnst du?" },
    { "Tengo dos hermanas.",          "Ich habe zwei Schwestern." },
    { "¿Cuál es tu número de teléfono?", "Wie ist deine Telefonnummer?" },
    { "Soy estudiante.",              "Ich bin Schüler." },
    { "Mi cumpleaños es en mayo.",    "Mein Geburtstag ist im Mai." },

    // --- Schule --------------------------------------------
    { "¿Qué asignatura te gusta más?", "Welches Fach magst du am liebsten?" },
    { "Me gustan las matemáticas.",   "Ich mag Mathe." },
    { "No tengo los deberes.",        "Ich habe die Hausaufgaben nicht." },
    { "¿Puedo ir al baño?",           "Darf ich auf die Toilette gehen?" },
    { "¿Cómo se dice ... en español?", "Wie sagt man ... auf Spanisch?" },
    { "¿Cómo se escribe?",            "Wie schreibt man das?" },
    { "Más despacio, por favor.",     "Langsamer, bitte." },
    { "He sacado una buena nota.",    "Ich habe eine gute Note bekommen." },

    // --- Essen und Trinken ---------------------------------
    { "¿Qué quieres comer?",          "Was willst du essen?" },
    { "Para mí, una pizza.",          "Für mich eine Pizza." },
    { "¿Tienen una mesa libre?",      "Haben Sie einen freien Tisch?" },
    { "La carta, por favor.",         "Die Speisekarte, bitte." },
    { "Está muy rico.",               "Das schmeckt sehr gut." },
    { "Soy vegetariano.",             "Ich bin Vegetarier." },
    { "¿Me pasas la sal?",            "Gibst du mir das Salz?" },

    // --- Einkaufen -----------------------------------------
    { "¿Puedo pagar con tarjeta?",    "Kann ich mit Karte zahlen?" },
    { "Es demasiado caro.",           "Das ist zu teuer." },
    { "Busco una camiseta.",          "Ich suche ein T-Shirt." },
    { "¿Tiene otra talla?",           "Haben Sie eine andere Größe?" },
    { "Solo estoy mirando.",          "Ich schaue mich nur um." },
    { "Me lo llevo.",                 "Ich nehme es." },

    // --- Unterwegs -----------------------------------------
    { "¿Cómo llego al centro?",       "Wie komme ich ins Zentrum?" },
    { "Está cerca de aquí.",          "Es ist hier in der Nähe." },
    { "Está lejos.",                  "Es ist weit weg." },
    { "Un billete para Madrid, por favor.", "Eine Fahrkarte nach Madrid, bitte." },
    { "¿A qué hora sale el tren?",    "Um wie viel Uhr fährt der Zug ab?" },
    { "Me he perdido.",               "Ich habe mich verlaufen." },
    { "Tome la segunda calle a la izquierda.", "Nehmen Sie die zweite Straße links." },

    // --- Wetter --------------------------------------------
    { "¿Qué tiempo hace?",            "Wie ist das Wetter?" },
    { "Hace mucho frío hoy.",         "Heute ist es sehr kalt." },
    { "Mañana va a llover.",          "Morgen wird es regnen." },
    { "Hace sol y no hace viento.",   "Es ist sonnig und nicht windig." },

    // --- Freizeit ------------------------------------------
    { "¿Qué haces en tu tiempo libre?", "Was machst du in deiner Freizeit?" },
    { "Juego al fútbol los sábados.", "Ich spiele samstags Fußball." },
    { "Me gusta leer y escuchar música.", "Ich lese gern und höre gern Musik." },
    { "Toco la guitarra.",            "Ich spiele Gitarre." },
    { "¿Vamos a la piscina?",         "Gehen wir ins Schwimmbad?" },
    { "Prefiero quedarme en casa.",   "Ich bleibe lieber zu Hause." },

    // --- Gesundheit ----------------------------------------
    { "No me siento bien.",           "Ich fühle mich nicht gut." },
    { "Me duele el estómago.",        "Ich habe Bauchschmerzen." },
    { "Tengo fiebre.",                "Ich habe Fieber." },
    { "Necesito un médico.",          "Ich brauche einen Arzt." },
    { "¡Que te mejores!",             "Gute Besserung!" },

    // --- Tagesablauf ---------------------------------------
    { "Me levanto a las siete.",      "Ich stehe um sieben auf." },
    { "Desayuno con mi familia.",     "Ich frühstücke mit meiner Familie." },
    { "Voy al colegio en autobús.",   "Ich fahre mit dem Bus zur Schule." },
    { "Por la tarde hago los deberes.", "Nachmittags mache ich die Hausaufgaben." },
    { "Me acuesto a las diez.",       "Ich gehe um zehn ins Bett." },

    // --- Technik -------------------------------------------
    { "Mi móvil no tiene batería.",   "Mein Handy hat keinen Akku mehr." },
    { "¿Cuál es la contraseña del wifi?", "Wie ist das WLAN-Passwort?" },
    { "El ordenador no funciona.",    "Der Computer funktioniert nicht." },
    { "Estoy programando un juego.",  "Ich programmiere gerade ein Spiel." },
    { "Hay que encender el interruptor.", "Man muss den Schalter einschalten." },
    { "La pila está vacía.",          "Die Batterie ist leer." },

    // --- Vergangenheit -------------------------------------
    { "Ayer fui al cine.",            "Gestern bin ich ins Kino gegangen." },
    { "El sábado visité a mis abuelos.", "Am Samstag besuchte ich Oma und Opa." },
    { "¿Qué hiciste ayer?",           "Was hast du gestern gemacht?" },
    { "He comido demasiado.",         "Ich habe zu viel gegessen." },
    { "Cuando era pequeño, vivía en Hamburgo.", "Als ich klein war, wohnte ich in Hamburg." },

    // --- Zukunft und Pläne ---------------------------------
    { "Voy a estudiar mucho.",        "Ich werde viel lernen." },
    { "¿Qué vas a hacer mañana?",     "Was machst du morgen?" },
    { "En verano vamos a ir a España.", "Im Sommer fahren wir nach Spanien." },
    { "Quiero ser ingeniero.",        "Ich will Ingenieur werden." },

    // --- Meinung -------------------------------------------
    { "Creo que sí.",                 "Ich glaube schon." },
    { "Creo que no.",                 "Ich glaube nicht." },
    { "Tienes razón.",                "Du hast recht." },
    { "Estoy de acuerdo.",            "Ich bin einverstanden." },
    { "No me importa.",               "Das ist mir egal." },
    { "¡Qué bien!",                   "Wie schön!" },
    { "¡Qué pena!",                   "Wie schade!" },
    { "¡No pasa nada!",               "Kein Problem!" },
// INHALT-SAETZE-ENDE (neue Sätze direkt hier drüber anfügen)
};


// ------------------------------------------------------------
// Inhalte: Grammatik
// ------------------------------------------------------------
//
// Jedes Thema hat einen kurzen Titel (er steht oben in der
// Titelzeile) und einen Text. "\n" beginnt eine neue Zeile.
// Ist der Text länger als der Bildschirm, kann man scrollen.

struct Grammatik
{
    const char *titel;
    const char *text;
};

static const Grammatik GRAMMATIK[] =
{
    {
        "Artikel",
        "el perro = der Hund (männlich)\n"
        "la casa = das Haus (weiblich)\n"
        "los perros = die Hunde\n"
        "las casas = die Häuser\n"
        "un perro / una casa = ein / eine\n"
        "unos / unas = einige"
    },
    {
        "ser = sein (dauerhaft)",
        "yo soy = ich bin\n"
        "tú eres = du bist\n"
        "él / ella es = er / sie ist\n"
        "nosotros somos = wir sind\n"
        "vosotros sois = ihr seid\n"
        "ellos / ellas son = sie sind"
    },
    {
        "estar = sein (Zustand)",
        "yo estoy = ich bin\n"
        "tú estás = du bist\n"
        "él / ella está = er / sie ist\n"
        "nosotros estamos = wir sind\n"
        "vosotros estáis = ihr seid\n"
        "ellos / ellas están = sie sind"
    },
    {
        "ser oder estar?",
        "ser: Herkunft, Beruf, Eigenschaft\n"
        "   Soy de Alemania. Es alto.\n"
        "estar: Ort, Gefühl, Zustand\n"
        "   Estoy en casa. Estoy cansado.\n"
        "Merke: Wie etwas IST = ser,\n"
        "wie es sich gerade befindet = estar."
    },
    {
        "tener = haben",
        "yo tengo = ich habe\n"
        "tú tienes = du hast\n"
        "él / ella tiene = er / sie hat\n"
        "nosotros tenemos = wir haben\n"
        "vosotros tenéis = ihr habt\n"
        "ellos / ellas tienen = sie haben"
    },
    {
        "ir = gehen, fahren",
        "yo voy = ich gehe\n"
        "tú vas = du gehst\n"
        "él / ella va = er / sie geht\n"
        "nosotros vamos = wir gehen\n"
        "vosotros vais = ihr geht\n"
        "ellos / ellas van = sie gehen"
    },
    {
        "Verben auf -ar: hablar",
        "yo hablo = ich spreche\n"
        "tú hablas = du sprichst\n"
        "él / ella habla = er / sie spricht\n"
        "nosotros hablamos = wir sprechen\n"
        "vosotros habláis = ihr sprecht\n"
        "ellos / ellas hablan = sie sprechen"
    },
    {
        "Verben auf -er: comer",
        "yo como = ich esse\n"
        "tú comes = du isst\n"
        "él / ella come = er / sie isst\n"
        "nosotros comemos = wir essen\n"
        "vosotros coméis = ihr esst\n"
        "ellos / ellas comen = sie essen"
    },
    {
        "Verben auf -ir: vivir",
        "yo vivo = ich wohne\n"
        "tú vives = du wohnst\n"
        "él / ella vive = er / sie wohnt\n"
        "nosotros vivimos = wir wohnen\n"
        "vosotros vivís = ihr wohnt\n"
        "ellos / ellas viven = sie wohnen"
    },
    {
        "Plural",
        "Endet auf Vokal: + s\n"
        "   el libro - los libros\n"
        "Endet auf Konsonant: + es\n"
        "   la flor - las flores\n"
        "Endet auf -z: wird zu -ces\n"
        "   el lápiz - los lápices"
    },
    {
        "Adjektive anpassen",
        "Das Adjektiv steht meist hinter\n"
        "dem Nomen und passt sich an:\n"
        "el gato negro\n"
        "la casa negra\n"
        "los gatos negros\n"
        "las casas negras"
    },
    {
        "Verneinung",
        "\"no\" steht vor dem Verb:\n"
        "Hablo español.\n"
        "No hablo español.\n"
        "Doppelte Verneinung ist richtig:\n"
        "No tengo nada.\n"
        "= Ich habe nichts."
    },
    {
        "Fragen",
        "Fragen: ¿ am Anfang, ? am Ende.\n"
        "¿Qué? = Was?    ¿Quién? = Wer?\n"
        "¿Dónde? = Wo?   ¿Cuándo? = Wann?\n"
        "¿Cómo? = Wie?\n"
        "¿Por qué? = Warum?\n"
        "Antwort: porque = weil"
    },
    {
        "gustar = gefallen",
        "me gusta = mir gefällt (eins)\n"
        "me gustan = mir gefallen (mehrere)\n"
        "te gusta = dir gefällt\n"
        "le gusta = ihm / ihr gefällt\n"
        "Me gusta el chocolate.\n"
        "Me gustan los perros."
    },
    {
        "mein, dein, sein",
        "mi libro = mein Buch\n"
        "tu libro = dein Buch\n"
        "su libro = sein / ihr Buch\n"
        "nuestro libro = unser Buch\n"
        "vuestro libro = euer Buch\n"
        "Mehrzahl: mis libros, tus libros"
    },
    {
        "hay = es gibt",
        "hay gilt für eins und mehrere:\n"
        "Hay un gato.\n"
        "Hay dos gatos.\n"
        "¿Hay pan? = Gibt es Brot?\n"
        "No hay agua.\n"
        "= Es gibt kein Wasser."
    },
    {
        "Uhrzeit",
        "¿Qué hora es? = Wie spät ist es?\n"
        "Es la una. = Es ist ein Uhr.\n"
        "Son las dos. = Es ist zwei Uhr.\n"
        "y media = halb: las dos y media\n"
        "y cuarto = Viertel nach\n"
        "menos cuarto = Viertel vor"
    },
    {
        "Zahlen bis 100",
        "16 bis 19: dieciséis, diecisiete ...\n"
        "21 bis 29 in einem Wort:\n"
        "veintiuno, veintidós, veintitrés\n"
        "Ab 31 mit \"y\" (und):\n"
        "31 = treinta y uno\n"
        "45 = cuarenta y cinco\n"
        "99 = noventa y nueve"
    },
    {
        "Reflexive Verben",
        "Sie haben ein \"se\": llamarse\n"
        "me llamo = ich heiße\n"
        "te llamas = du heißt\n"
        "se llama = er / sie heißt\n"
        "nos llamamos = wir heißen\n"
        "os llamáis = ihr heißt\n"
        "se llaman = sie heißen\n"
        "Genauso: levantarse, ducharse"
    },
    {
        "e wird zu ie",
        "querer (wollen):\n"
        "quiero, quieres, quiere,\n"
        "queremos, queréis, quieren\n"
        "Bei wir und ihr bleibt das e!\n"
        "Genauso: pensar, empezar,\n"
        "entender, preferir, cerrar"
    },
    {
        "o wird zu ue",
        "poder (können):\n"
        "puedo, puedes, puede,\n"
        "podemos, podéis, pueden\n"
        "Bei wir und ihr bleibt das o!\n"
        "Genauso: dormir, volver,\n"
        "recordar, encontrar, contar\n"
        "jugar: juego, juegas (u zu ue)"
    },
    {
        "e wird zu i",
        "pedir (bitten, bestellen):\n"
        "pido, pides, pide,\n"
        "pedimos, pedís, piden\n"
        "Genauso: repetir, servir,\n"
        "vestirse"
    },
    {
        "Besondere yo-Form",
        "Nur \"ich\" ist unregelmäßig:\n"
        "hacer: hago (ich mache)\n"
        "poner: pongo, salir: salgo\n"
        "traer: traigo, saber: sé\n"
        "conocer: conozco, ver: veo\n"
        "dar: doy\n"
        "tener: tengo, venir: vengo\n"
        "(tener und venir: auch e zu ie)"
    },
    {
        "Zukunft mit ir a",
        "ir a + Grundform =\n"
        "etwas tun werden:\n"
        "Voy a comer. = Ich werde essen.\n"
        "Vas a ver. = Du wirst sehen.\n"
        "Vamos a jugar. = Wir werden spielen.\n"
        "So spricht man im Alltag\n"
        "meistens über die Zukunft."
    },
    {
        "Gerade dabei sein",
        "estar + Gerundium:\n"
        "-ar wird -ando: hablando\n"
        "-er / -ir wird -iendo: comiendo\n"
        "Estoy comiendo.\n"
        "= Ich esse gerade.\n"
        "¿Qué estás haciendo?\n"
        "= Was machst du gerade?"
    },
    {
        "Perfekt",
        "haber + Partizip:\n"
        "he, has, ha, hemos, habéis, han\n"
        "-ar wird -ado: hablado\n"
        "-er / -ir wird -ido: comido\n"
        "He comido. = Ich habe gegessen.\n"
        "Unregelmäßig: hecho (gemacht),\n"
        "visto (gesehen), escrito,\n"
        "dicho (gesagt), abierto"
    },
    {
        "Indefinido -ar",
        "Abgeschlossene Vergangenheit:\n"
        "hablar:\n"
        "hablé, hablaste, habló,\n"
        "hablamos, hablasteis, hablaron\n"
        "Ayer hablé con Ana.\n"
        "= Gestern sprach ich mit Ana."
    },
    {
        "Indefinido -er / -ir",
        "comer und vivir gleich:\n"
        "comí, comiste, comió,\n"
        "comimos, comisteis, comieron\n"
        "viví, viviste, vivió ...\n"
        "Anoche comí pizza.\n"
        "= Gestern Abend aß ich Pizza."
    },
    {
        "Indefinido: Ausnahmen",
        "ir und ser sind gleich:\n"
        "fui, fuiste, fue,\n"
        "fuimos, fuisteis, fueron\n"
        "tener: tuve, tuviste, tuvo\n"
        "hacer: hice, hiciste, hizo\n"
        "estar: estuve, estuviste, estuvo\n"
        "poder: pude, querer: quise"
    },
    {
        "Imperfecto",
        "Für Gewohnheiten und\n"
        "Beschreibungen in der Vergangenheit:\n"
        "-ar: hablaba, hablabas, hablaba,\n"
        "hablábamos, hablabais, hablaban\n"
        "-er / -ir: comía, comías, comía,\n"
        "comíamos, comíais, comían\n"
        "Unregelmäßig: era, iba, veía"
    },
    {
        "Indefinido / Imperfecto",
        "Indefinido: einmal, abgeschlossen\n"
        "Ayer fui al cine.\n"
        "Imperfecto: Hintergrund, immer\n"
        "Antes iba al cine cada semana.\n"
        "Beides zusammen:\n"
        "Leía cuando sonó el teléfono.\n"
        "= Ich las, als das Telefon klingelte."
    },
    {
        "Objektpronomen",
        "Wen? (direkt):\n"
        "me, te, lo / la, nos, os, los / las\n"
        "Lo veo. = Ich sehe ihn.\n"
        "Wem? (indirekt):\n"
        "me, te, le, nos, os, les\n"
        "Le doy el libro.\n"
        "= Ich gebe ihm das Buch.\n"
        "Das Pronomen steht vor dem Verb."
    },
    {
        "Imperativ (du)",
        "Wie die er-Form im Präsens:\n"
        "habla = sprich, come = iss\n"
        "escribe = schreib\n"
        "Unregelmäßig:\n"
        "ven (komm), ten (hab), haz (mach),\n"
        "pon (stell), sal (geh raus),\n"
        "di (sag), ve (geh), sé (sei)"
    },
    {
        "Vergleiche",
        "más ... que = mehr ... als\n"
        "Ana es más alta que Pablo.\n"
        "menos ... que = weniger ... als\n"
        "tan ... como = so ... wie\n"
        "Unregelmäßig:\n"
        "mejor = besser, peor = schlechter\n"
        "mayor = älter, menor = jünger"
    },
    {
        "muy oder mucho?",
        "muy vor Adjektiven:\n"
        "muy grande = sehr groß\n"
        "mucho nach Verben:\n"
        "Trabajo mucho. = Ich arbeite viel.\n"
        "mucho vor Nomen (passt sich an):\n"
        "mucha agua, muchos libros"
    },
    {
        "por oder para?",
        "para = für, um zu, Ziel:\n"
        "Es para ti. = Das ist für dich.\n"
        "Estudio para aprender.\n"
        "por = wegen, durch, pro:\n"
        "Gracias por la ayuda.\n"
        "Paseo por el parque.\n"
        "dos veces por semana"
    },
    {
        "Dieser, jener",
        "este libro = dieses Buch (hier)\n"
        "ese libro = das Buch da\n"
        "aquel libro = jenes Buch (weit weg)\n"
        "weiblich: esta, esa, aquella\n"
        "Mehrzahl: estos, esos, aquellos,\n"
        "estas, esas, aquellas"
    },
    {
        "Datum",
        "¿Qué día es hoy?\n"
        "Hoy es lunes.\n"
        "Es el cinco de mayo.\n"
        "el uno / primero de enero\n"
        "Wochentage und Monate\n"
        "schreibt man klein!\n"
        "el lunes = am Montag\n"
        "los lunes = montags"
    },
    {
        "doler = wehtun",
        "Wie gustar gebaut:\n"
        "Me duele la cabeza.\n"
        "= Mir tut der Kopf weh.\n"
        "Me duelen los pies.\n"
        "= Mir tun die Füße weh.\n"
        "¿Te duele algo?"
    },
    {
        "Aussprache",
        "ñ wie nj: España\n"
        "ll wie j: llamar\n"
        "j und g vor e / i wie ch: jamón\n"
        "h ist stumm: hola = ola\n"
        "z und c vor e / i wie engl. th\n"
        "Betonung: Wörter auf Vokal, n, s\n"
        "auf der vorletzten Silbe, sonst\n"
        "auf der letzten. Sonst Akzent: café"
    },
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
                                 vokabel_reihenfolge, vokabel_gewusst, "g_vokabeln",
                                 true, false, 0, false, false, false };
static Stapel satz_stapel    = { "SÄTZE", SAETZE, ANZAHL_VON(SAETZE),
                                 satz_reihenfolge, satz_gewusst, "g_saetze",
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

static const ListenQuelle SPANISCH_QUELLEN[] =
{
    { vok_anzahl,  vok_text,  vok_oeffnen },
    { satz_anzahl, satz_text, satz_oeffnen },
    { gram_anzahl, gram_text, gram_oeffnen },
};


// Zurück-Button der Unterseiten: zurück ins Spanisch-Menü
static void back_to_spanisch(lv_event_t *event) { show_spanisch(); }

static void vokabeln_clicked(lv_event_t *event)  { show_karten(vokabel_stapel, back_to_spanisch); }
static void saetze_clicked(lv_event_t *event)    { show_karten(satz_stapel, back_to_spanisch); }
static void grammatik_clicked(lv_event_t *event) { show_lernkarten(grammatik_stapel, back_to_spanisch); }
static Liste spanisch_liste = { "SPANISCH", SPANISCH_QUELLEN, ANZAHL_VON(SPANISCH_QUELLEN),
                                back_to_spanisch, "", 0 };

static void suche_clicked(lv_event_t *event) { show_liste(spanisch_liste); }

static void quiz_clicked(lv_event_t *event)
{
    // Jedes Öffnen beginnt eine neue Runde
    vokabel_quiz.richtige = 0;
    vokabel_quiz.gestellt = 0;
    show_auswahl_quiz(vokabel_quiz, back_to_spanisch);
}


void show_spanisch()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("SPANISCH");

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

void spanisch_fortschritt_zuruecksetzen()
{
    // Beim nächsten Öffnen wird neu sortiert bzw. neu gemischt
    // und wieder bei Karte 1 begonnen.
    stapel_zuruecksetzen(vokabel_stapel);
    stapel_zuruecksetzen(satz_stapel);
    grammatik_stapel.current = 0;
}

void spanisch_gewusst_loeschen()
{
    stapel_gewusst_loeschen(vokabel_stapel);
    stapel_gewusst_loeschen(satz_stapel);
}

int spanisch_anzahl_gewusst()
{
    return stapel_anzahl_gewusst(vokabel_stapel) + stapel_anzahl_gewusst(satz_stapel);
}

int anzahl_vokabeln()  { return ANZAHL_VON(VOKABELN); }
int anzahl_saetze()    { return ANZAHL_VON(SAETZE); }
int anzahl_grammatik() { return ANZAHL_VON(GRAMMATIK); }
