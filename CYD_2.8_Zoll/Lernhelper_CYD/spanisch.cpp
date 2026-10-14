// ============================================================
// SPANISCH: VOKABEL-KARTEIKARTEN
//
// Die Karte zeigt ein spanisches Wort. Antippen deckt die
// deutsche Übersetzung auf, "Weiter" und "Zurueck" blättern.
//
//   +--------------------------------+
//   | <          SPANISCH            |
//   |  +--------------------------+  |
//   |  |         el perro         |  |
//   |  |                          |  |
//   |  |  Tippen zum Aufdecken    |  |
//   |  +--------------------------+  |
//   | [< Zurueck] 1 / 310 [Weiter >] |
//   +--------------------------------+
// ============================================================

#include "screens.h"


// ------------------------------------------------------------
// Vokabeln
// ------------------------------------------------------------

struct Vokabel
{
    const char *spanisch;
    const char *deutsch;
};

// Vorerst nur Wörter ohne Akzente und ohne ñ, weil die
// eingebaute Schrift diese Zeichen nicht enthält.
static const Vokabel VOKABELN[] =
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

static constexpr int ANZAHL = sizeof(VOKABELN) / sizeof(VOKABELN[0]);


// ------------------------------------------------------------
// Zustand der Seite
// ------------------------------------------------------------

// "static" außerhalb einer Funktion heißt: nur in dieser Datei
// sichtbar. Die aktuelle Karte bleibt auch erhalten, wenn man
// zwischendurch ins Menü wechselt.
static int current = 0;

// Labels, die beim Umblättern geändert werden
static lv_obj_t *label_spanisch = nullptr;
static lv_obj_t *label_deutsch  = nullptr;
static lv_obj_t *label_hint     = nullptr;
static lv_obj_t *label_counter  = nullptr;


static void update_card()
{
    const Vokabel &vokabel = VOKABELN[current];

    lv_label_set_text(label_spanisch, vokabel.spanisch);
    lv_label_set_text(label_deutsch, vokabel.deutsch);

    // Übersetzung verstecken, Hinweis zeigen
    lv_obj_add_flag(label_deutsch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(label_hint, LV_OBJ_FLAG_HIDDEN);

    lv_label_set_text_fmt(label_counter, "%d / %d", current + 1, ANZAHL);
}


static void card_clicked(lv_event_t *event)
{
    // Übersetzung zeigen, Hinweis verstecken
    lv_obj_remove_flag(label_deutsch, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(label_hint, LV_OBJ_FLAG_HIDDEN);
}


static void next_clicked(lv_event_t *event)
{
    // Nach der letzten Karte wieder von vorne anfangen
    current = (current + 1) % ANZAHL;
    update_card();
}

static void prev_clicked(lv_event_t *event)
{
    // Vor der ersten Karte zur letzten springen.
    // "+ ANZAHL" verhindert, dass current negativ wird.
    current = (current - 1 + ANZAHL) % ANZAHL;
    update_card();
}



// ------------------------------------------------------------
// Seite aufbauen
// ------------------------------------------------------------

void show_spanisch()
{
    lv_obj_t *screen = create_page("SPANISCH");

    // Die Karte ist ein großer Button, damit man sie antippen kann.
    lv_obj_t *card = lv_button_create(screen);
    lv_obj_set_size(card, 280, 130);
    lv_obj_align(card, LV_ALIGN_TOP_MID, 0, 48);
    lv_obj_set_style_bg_color(card, lv_color_hex(COLOR_CARD), 0);
    lv_obj_add_event_cb(card, card_clicked, LV_EVENT_CLICKED, nullptr);

    label_spanisch = lv_label_create(card);
    lv_obj_set_style_text_font(label_spanisch, &lv_font_montserrat_20, 0);
    lv_obj_align(label_spanisch, LV_ALIGN_CENTER, 0, -20);

    // Übersetzung und Hinweis liegen an derselben Stelle,
    // es ist immer nur eins von beiden sichtbar.
    label_deutsch = lv_label_create(card);
    lv_obj_set_style_text_font(label_deutsch, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(label_deutsch, lv_color_hex(COLOR_HIGHLIGHT), 0);
    lv_obj_align(label_deutsch, LV_ALIGN_CENTER, 0, 25);

    label_hint = lv_label_create(card);
    lv_label_set_text(label_hint, "Tippen zum Aufdecken");
    lv_obj_set_style_text_color(label_hint, lv_color_hex(COLOR_HINT), 0);
    lv_obj_align(label_hint, LV_ALIGN_CENTER, 0, 25);

    // Zähler in der Mitte, links "Zurueck", rechts "Weiter"
    label_counter = lv_label_create(screen);
    lv_obj_align(label_counter, LV_ALIGN_BOTTOM_MID, 0, -22);

    create_button(screen, LV_SYMBOL_LEFT " Zurueck",
                  10, SCREEN_H - 50, 110, 40, prev_clicked);

    create_button(screen, "Weiter " LV_SYMBOL_RIGHT,
                  SCREEN_W - 120, SCREEN_H - 50, 110, 40, next_clicked);

    update_card();
    show_screen(screen);
}
