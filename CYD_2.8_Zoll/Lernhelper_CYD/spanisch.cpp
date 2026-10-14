// ============================================================
// SPANISCH
//
// Untermenü mit drei Bereichen:
//
//   +--------------------------------+
//   | <          SPANISCH            |
//   |   +------------------------+   |
//   |   |    VOKABELN (310)      |   |
//   |   +------------------------+   |
//   |   |    SÄTZE (44)          |   |
//   |   +------------------------+   |
//   |   |    GRAMMATIK (17)      |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// Vokabeln und Sätze sind Karteikarten: Die Karte zeigt das
// Spanische, Antippen deckt das Deutsche auf.
//
// Grammatik zeigt pro Karte ein Thema, z. B. eine Konjugation.
//
// Die eigene Schrift (lernfont) kann á é í ó ú ñ ¿ ¡ und ä ö ü ß.
// ============================================================

#include <stdio.h>
#include <stdlib.h>
#include "screens.h"

#define ANZAHL_VON(arr) ((int)(sizeof(arr) / sizeof(arr[0])))


// ------------------------------------------------------------
// Inhalte: Vokabeln
// ------------------------------------------------------------

struct Karte
{
    const char *spanisch;
    const char *deutsch;
};

static const Karte VOKABELN[] =
{
    // --- Begruessung und Hoeflichkeit ----------------------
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

    // --- Koerper -------------------------------------------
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

    // --- Kleine Woerter ------------------------------------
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

    // --- Nuetzliche Saetze ---------------------------------
    { "tengo hambre",  "ich habe Hunger" },
    { "tengo sed",     "ich habe Durst" },
    { "me gusta",      "ich mag das" },
    { "no entiendo",   "ich verstehe nicht" },
    { "te quiero",     "ich hab dich lieb" },
    { "buen provecho", "guten Appetit" },
    { "vale",          "okay" },
    { "claro",         "klar" },
};


// ------------------------------------------------------------
// Inhalte: Sätze
// ------------------------------------------------------------
//
// Jeder Satz darf auf der Karte höchstens 2 Zeilen lang sein.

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
};


// ------------------------------------------------------------
// Inhalte: Grammatik
// ------------------------------------------------------------
//
// Jedes Thema hat einen Titel und einen Text mit höchstens
// 6 Zeilen. "\n" beginnt eine neue Zeile.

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
        "estar = sein (Zustand, Ort)",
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
        "mein, dein, sein ...",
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
};


// ============================================================
// UNTERMENÜ
// ============================================================

static void show_vokabeln();
static void show_saetze();
static void show_grammatik();

static void vokabeln_clicked(lv_event_t *event)  { show_vokabeln(); }
static void saetze_clicked(lv_event_t *event)    { show_saetze(); }
static void grammatik_clicked(lv_event_t *event) { show_grammatik(); }

// Zurück-Button der Unterseiten: zurück ins Spanisch-Menü
static void back_to_spanisch(lv_event_t *event)  { show_spanisch(); }


void show_spanisch()
{
    // Ohne zweiten Parameter führt "<" ins Hauptmenü
    lv_obj_t *screen = create_page("SPANISCH");

    // lv_label_set_text kopiert den Text, deshalb reicht ein
    // kurzlebiger Puffer für die Beschriftung mit Anzahl.
    char text[32];

    snprintf(text, sizeof(text), "VOKABELN (%d)", ANZAHL_VON(VOKABELN));
    create_button(screen, text, 30, 50, SCREEN_W - 60, 50, vokabeln_clicked);

    snprintf(text, sizeof(text), "SÄTZE (%d)", ANZAHL_VON(SAETZE));
    create_button(screen, text, 30, 112, SCREEN_W - 60, 50, saetze_clicked);

    snprintf(text, sizeof(text), "GRAMMATIK (%d)", ANZAHL_VON(GRAMMATIK));
    create_button(screen, text, 30, 174, SCREEN_W - 60, 50, grammatik_clicked);

    show_screen(screen);
}


// ============================================================
// KARTEIKARTEN (für Vokabeln und Sätze)
// ============================================================
//
//   +--------------------------------+
//   | <          VOKABELN            |
//   |  +--------------------------+  |
//   |  |         el perro         |  |
//   |  |   Tippen zum Aufdecken   |  |
//   |  +--------------------------+  |
//   | [< Zurück]  1 / 310 [Weiter >] |
//   +--------------------------------+

// Ein Stapel merkt sich, bei welcher Karte man zuletzt war.
// So geht der Platz nicht verloren, wenn man ins Menü wechselt.
//
// "reihenfolge" enthält die Nummern der Karten. Normal ist das
// 0, 1, 2, ... - bei "Zufällige Reihenfolge" wird sie gemischt.
// Die Karten selbst bleiben unverändert.
struct Stapel
{
    const char  *titel;
    const Karte *karten;
    int          anzahl;
    uint16_t    *reihenfolge;
    int          current;
    bool         bereit;     // Reihenfolge schon erstellt?
    bool         gemischt;   // Reihenfolge ist zufällig
};

static uint16_t vokabel_reihenfolge[ANZAHL_VON(VOKABELN)];
static uint16_t satz_reihenfolge[ANZAHL_VON(SAETZE)];

static Stapel vokabel_stapel = { "VOKABELN", VOKABELN, ANZAHL_VON(VOKABELN),
                                 vokabel_reihenfolge, 0, false, false };
static Stapel satz_stapel    = { "SÄTZE",    SAETZE,   ANZAHL_VON(SAETZE),
                                 satz_reihenfolge,    0, false, false };


// Erstellt die Reihenfolge neu, wenn sie noch fehlt oder wenn
// "Zufällige Reihenfolge" inzwischen umgestellt wurde.
static void stapel_vorbereiten(Stapel &s)
{
    if (s.bereit && s.gemischt == einstellungen.zufall)
    {
        return;
    }

    for (int i = 0; i < s.anzahl; i++)
    {
        s.reihenfolge[i] = i;
    }

    if (einstellungen.zufall)
    {
        // Mischen nach Fisher-Yates: von hinten nach vorne jede
        // Karte mit einer zufälligen davor tauschen
        for (int i = s.anzahl - 1; i > 0; i--)
        {
            int j = rand() % (i + 1);
            uint16_t tmp = s.reihenfolge[i];
            s.reihenfolge[i] = s.reihenfolge[j];
            s.reihenfolge[j] = tmp;
        }
    }

    s.current  = 0;
    s.gemischt = einstellungen.zufall;
    s.bereit   = true;
}

// Der Stapel, der gerade angezeigt wird
static Stapel *stapel = nullptr;

static lv_obj_t *label_spanisch = nullptr;
static lv_obj_t *label_deutsch  = nullptr;
static lv_obj_t *label_hint     = nullptr;
static lv_obj_t *label_counter  = nullptr;


static void update_card()
{
    const Karte &karte = stapel->karten[stapel->reihenfolge[stapel->current]];

    // Abfragerichtung: Was steht vorne, was ist verdeckt?
    if (einstellungen.deutsch_zuerst)
    {
        lv_label_set_text(label_spanisch, karte.deutsch);
        lv_label_set_text(label_deutsch, karte.spanisch);
    }
    else
    {
        lv_label_set_text(label_spanisch, karte.spanisch);
        lv_label_set_text(label_deutsch, karte.deutsch);
    }

    // Übersetzung verstecken, Hinweis zeigen
    lv_obj_add_flag(label_deutsch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(label_hint, LV_OBJ_FLAG_HIDDEN);

    lv_label_set_text_fmt(label_counter, "%d / %d",
                          stapel->current + 1, stapel->anzahl);
}


static void card_clicked(lv_event_t *event)
{
    // Übersetzung zeigen, Hinweis verstecken
    lv_obj_remove_flag(label_deutsch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(label_hint, LV_OBJ_FLAG_HIDDEN);
}


static void card_next_clicked(lv_event_t *event)
{
    // Nach der letzten Karte wieder von vorne anfangen
    stapel->current = (stapel->current + 1) % stapel->anzahl;
    update_card();
}

static void card_prev_clicked(lv_event_t *event)
{
    // Vor der ersten Karte zur letzten springen.
    // "+ anzahl" verhindert, dass current negativ wird.
    stapel->current = (stapel->current - 1 + stapel->anzahl) % stapel->anzahl;
    update_card();
}


// Label für die Karte: mittig, bricht lange Sätze um.
// label_spanisch ist immer die Vorderseite, label_deutsch die
// verdeckte Rückseite - auch wenn "Zuerst Deutsch" eingestellt ist.
static lv_obj_t *create_card_label(lv_obj_t *card, const lv_font_t *font, int y)
{
    lv_obj_t *label = lv_label_create(card);
    lv_obj_set_width(label, 250);
    lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_font(label, font, 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, y);
    return label;
}


static void show_karten(Stapel &s)
{
    stapel_vorbereiten(s);
    stapel = &s;

    lv_obj_t *screen = create_page(s.titel, back_to_spanisch);

    // Die Karte ist ein großer Button, damit man sie antippen kann.
    lv_obj_t *card = lv_button_create(screen);
    lv_obj_set_size(card, 280, 138);
    lv_obj_align(card, LV_ALIGN_TOP_MID, 0, 44);
    lv_obj_set_style_bg_color(card, lv_color_hex(COLOR_CARD), 0);
    lv_obj_set_style_pad_all(card, 6, 0);
    lv_obj_add_event_cb(card, card_clicked, LV_EVENT_CLICKED, nullptr);

    label_spanisch = create_card_label(card, FONT_GROSS, -28);

    // Übersetzung und Hinweis liegen an derselben Stelle,
    // es ist immer nur eins von beiden sichtbar.
    label_deutsch = create_card_label(card, FONT_GROSS, 32);
    lv_obj_set_style_text_color(label_deutsch, lv_color_hex(COLOR_HIGHLIGHT), 0);

    label_hint = create_card_label(card, FONT_NORMAL, 32);
    lv_label_set_text(label_hint, "Tippen zum Aufdecken");
    lv_obj_set_style_text_color(label_hint, lv_color_hex(COLOR_HINT), 0);

    // Zähler in der Mitte, links "Zurück", rechts "Weiter"
    label_counter = lv_label_create(screen);
    lv_obj_align(label_counter, LV_ALIGN_BOTTOM_MID, 0, -22);

    create_button(screen, LV_SYMBOL_LEFT " Zurück",
                  10, SCREEN_H - 50, 110, 40, card_prev_clicked);

    create_button(screen, "Weiter " LV_SYMBOL_RIGHT,
                  SCREEN_W - 120, SCREEN_H - 50, 110, 40, card_next_clicked);

    update_card();
    show_screen(screen);
}


static void show_vokabeln() { show_karten(vokabel_stapel); }
static void show_saetze()   { show_karten(satz_stapel); }


// ============================================================
// GRAMMATIK
// ============================================================
//
//   +--------------------------------+
//   | <          GRAMMATIK           |
//   |  ser = sein (dauerhaft)        |
//   |  yo soy = ich bin              |
//   |  tú eres = du bist             |
//   |  ...                           |
//   | [< Zurück]  2 / 17  [Weiter >] |
//   +--------------------------------+

static int grammatik_current = 0;

static lv_obj_t *label_g_titel   = nullptr;
static lv_obj_t *label_g_text    = nullptr;
static lv_obj_t *label_g_counter = nullptr;


static void update_grammatik()
{
    const Grammatik &g = GRAMMATIK[grammatik_current];

    lv_label_set_text(label_g_titel, g.titel);
    lv_label_set_text(label_g_text, g.text);
    lv_label_set_text_fmt(label_g_counter, "%d / %d",
                          grammatik_current + 1, ANZAHL_VON(GRAMMATIK));
}


static void grammatik_next_clicked(lv_event_t *event)
{
    grammatik_current = (grammatik_current + 1) % ANZAHL_VON(GRAMMATIK);
    update_grammatik();
}

static void grammatik_prev_clicked(lv_event_t *event)
{
    grammatik_current = (grammatik_current - 1 + ANZAHL_VON(GRAMMATIK))
                        % ANZAHL_VON(GRAMMATIK);
    update_grammatik();
}


static void show_grammatik()
{
    lv_obj_t *screen = create_page("GRAMMATIK", back_to_spanisch);

    label_g_titel = lv_label_create(screen);
    lv_obj_set_style_text_font(label_g_titel, FONT_GROSS, 0);
    lv_obj_set_style_text_color(label_g_titel, lv_color_hex(COLOR_HIGHLIGHT), 0);
    lv_obj_set_pos(label_g_titel, 15, 44);

    label_g_text = lv_label_create(screen);
    lv_label_set_long_mode(label_g_text, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(label_g_text, SCREEN_W - 30);
    lv_obj_set_pos(label_g_text, 15, 72);

    label_g_counter = lv_label_create(screen);
    lv_obj_align(label_g_counter, LV_ALIGN_BOTTOM_MID, 0, -22);

    create_button(screen, LV_SYMBOL_LEFT " Zurück",
                  10, SCREEN_H - 50, 110, 40, grammatik_prev_clicked);

    create_button(screen, "Weiter " LV_SYMBOL_RIGHT,
                  SCREEN_W - 120, SCREEN_H - 50, 110, 40, grammatik_next_clicked);

    update_grammatik();
    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void spanisch_fortschritt_zuruecksetzen()
{
    // Beim nächsten Öffnen wird neu sortiert bzw. neu gemischt
    // und wieder bei Karte 1 begonnen.
    vokabel_stapel.bereit = false;
    satz_stapel.bereit    = false;
    grammatik_current     = 0;
}

int anzahl_vokabeln()  { return ANZAHL_VON(VOKABELN); }
int anzahl_saetze()    { return ANZAHL_VON(SAETZE); }
int anzahl_grammatik() { return ANZAHL_VON(GRAMMATIK); }
