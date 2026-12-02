// ============================================================
// INHALTE VON DER SD-KARTE
//
// Liest die Textdateien auf der SD-Karte und baut daraus die
// Menüs und Seiten. Jeder Ordner ist ein Menü, jede .txt-Datei
// ein Stapel Karten:
//
//   SD-Karte
//   ├── 01_spanisch/            <- Knopf im Hauptmenü
//   │   ├── _titel.txt          <- Name des Ordners ("titel: SPANISCH")
//   │   ├── 1_vokabeln.txt      <- Knopf im Untermenü
//   │   └── 2_saetze.txt
//   └── 03_elektrotechnik/
//       └── 6_oszilloskop/      <- Ordner im Ordner: weiteres Untermenü
//
// Die Zahlen vorne bestimmen nur die Reihenfolge.
//
// So sieht eine Datei aus (genauer in SD_Version/README.md):
//
//   titel: VOKABELN        <- Kopf: gilt für die ganze Datei
//   art: karteikarten      <- karteikarten, lernkarten oder bauteile
//
//   === hola               <- neue Karte, dahinter der Titel
//   hallo                  <- normale Zeilen: der Text
//
//   === Ohmsches Gesetz
//   bild: schaltung.s_ohm  <- Feld in einer Zeile
//   loesung:               <- Feld über mehrere Zeilen, jede Zeile
//       I = U / R             mit 4 Leerzeichen eingerückt
//
// Es ist immer nur EINE Datei im Speicher (die gerade offen ist).
// Beim Öffnen der nächsten wird die alte freigegeben.
// ============================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "screens.h"
#include "bilder.h"
#include "bauteile.h"
#include "schnittstellen.h"


// ------------------------------------------------------------
// Grenzen
// ------------------------------------------------------------

constexpr int PFAD_MAX     = 128;
constexpr int EINTRAEGE_MAX = 24;    // Knöpfe in einem Menü
constexpr int TITEL_MAX    = 40;


// ============================================================
// TEIL 1: EINE DATEI LESEN
// ============================================================

// Felder einer Karte. Die Namen sind die Wörter vor dem
// Doppelpunkt in der Datei.
enum Feld
{
    F_TEXT, F_BILD, F_CODE, F_LOESUNG, F_SYMBOL, F_FORMELZEICHEN,
    F_EINHEIT, F_FORMEL, F_VERBINDUNG, F_GERAETE, F_LEITUNG, F_ANZAHL
};

static const char *const FELD_NAMEN[F_ANZAHL] =
{
    "text", "bild", "code", "loesung", "symbol", "formelzeichen",
    "einheit", "formel", "verbindung", "geraete", "leitung"
};

// Wörter im Kopf der Datei (vor der ersten Karte)
enum KopfFeld
{
    K_TITEL, K_ART, K_QUIZ, K_UMKEHRBAR, K_VORNE_CODE, K_AUFDECKEN,
    K_SUCHE, K_KNOPF, K_ANZAHL
};

static const char *const KOPF_NAMEN[K_ANZAHL] =
{
    "titel", "art", "quiz", "umkehrbar", "vorne_code", "aufdecken",
    "suche", "knopf"
};

struct SdKarte
{
    const char *titel;
    const char *feld[F_ANZAHL];   // nullptr = Feld fehlt
};

struct Datei
{
    char       *puffer;            // Inhalt der Datei (wird beim Lesen umgebaut)
    const char *kopf[K_ANZAHL];
    SdKarte    *karten;
    int         anzahl;
    char      **extra;             // selten: zusammengesetzte Texte
    int         extra_anzahl;
};


// --- Hilfen zum Lesen -----------------------------------------

static bool beginnt_mit(const char *p, int n, const char *wort)
{
    int l = strlen(wort);
    return n >= l && memcmp(p, wort, l) == 0;
}

// Prüft, ob die Zeile mit "name:" beginnt (name aus der Liste).
// Gibt die Nummer zurück oder -1.
static int schluessel(const char *p, int n, const char *const *namen, int anzahl)
{
    for (int i = 0; i < anzahl; i++)
    {
        int l = strlen(namen[i]);
        if (n > l && memcmp(p, namen[i], l) == 0 && p[l] == ':') return i;
    }
    return -1;
}

// Kopf-Schlüssel: beliebiges Wort aus a-z und _ vor dem Doppelpunkt
static int kopf_wort(const char *p, int n)
{
    int i = 0;
    while (i < n && ((p[i] >= 'a' && p[i] <= 'z') || p[i] == '_')) i++;
    return (i > 0 && i < n && p[i] == ':') ? i : -1;
}

static void leer_weg(const char *&p, int &n)
{
    while (n > 0 && (*p == ' ' || *p == '\t')) { p++; n--; }
    while (n > 0 && (p[n - 1] == ' ' || p[n - 1] == '\t')) n--;
}


// --- Der Leser --------------------------------------------------
//
// Die Datei wird an Ort und Stelle umgebaut: Was herauskommt, ist
// nie länger als das, was schon gelesen ist. So braucht eine Datei
// nur einmal Platz im Speicher. "w" ist die Schreibstelle, sie
// bleibt immer hinter der Lesestelle.

struct Sammler
{
    const char **ziel;     // wohin das Ergebnis kommt
    char        *start;
    char        *ende;     // hinter der letzten nicht leeren Zeile
    bool         leer;     // noch keine Zeile
};

struct Leser
{
    Datei    *datei;
    char     *w;
    SdKarte  *karte;
    char     *feld_ende[F_ANZAHL];   // wo das Feld in der Ausgabe endet
    Sammler   feld;
    bool      feld_aktiv;
    int       feld_nr;               // -1 = Kopf
    Sammler   normal;                // normale Textzeilen der Karte
    bool      normal_aktiv;
    const char *papierkorb;          // Ziel für unbekannte Kopf-Wörter
};

static void sammeln_start(Leser &l, Sammler &s, const char **ziel)
{
    s.ziel  = ziel;
    s.start = l.w;
    s.ende  = l.w;
    s.leer  = true;
}

static void zeile_anhaengen(Leser &l, Sammler &s, const char *p, int n)
{
    if (!s.leer) *l.w++ = '\n';
    memmove(l.w, p, n);
    l.w += n;
    s.leer = false;
    if (n > 0) s.ende = l.w;
}

// Zwei Teile Text mit "\n" verbinden. Liegen sie direkt
// hintereinander, reicht es, die 0 dazwischen zu ersetzen.
static const char *verbinden(Datei &d, const char *alt, char *alt_ende, const char *neu)
{
    if (alt_ende + 1 == neu)
    {
        *alt_ende = '\n';
        return alt;
    }
    size_t la = strlen(alt), ln = strlen(neu);
    char *s = (char *)malloc(la + ln + 2);
    if (s == nullptr) return alt;
    memcpy(s, alt, la);
    s[la] = '\n';
    memcpy(s + la + 1, neu, ln + 1);
    char **e = (char **)realloc(d.extra, (d.extra_anzahl + 1) * sizeof(char *));
    if (e == nullptr) { free(s); return alt; }
    d.extra = e;
    d.extra[d.extra_anzahl++] = s;
    return s;
}

// Fertig gesammelt: Ergebnis mit 0 abschließen und eintragen
static char *sammeln_ende(Leser &l, Sammler &s)
{
    l.w = s.ende;
    *l.w++ = '\0';
    return l.w - 1;   // Stelle der 0
}

static void feld_fertig(Leser &l)
{
    if (!l.feld_aktiv) return;
    l.feld_aktiv = false;
    char *null = sammeln_ende(l, l.feld);
    if (l.feld_nr < 0)
    {
        *l.feld.ziel = l.feld.start;
        return;
    }
    const char **ziel = l.feld.ziel;
    // "leitung" darf mehrfach vorkommen: dann aneinanderhängen
    if (*ziel != nullptr && l.feld_nr == F_LEITUNG)
    {
        *ziel = verbinden(*l.datei, *ziel, l.feld_ende[F_LEITUNG], l.feld.start);
    }
    else
    {
        *ziel = l.feld.start;
    }
    l.feld_ende[l.feld_nr] = null;
}

// Die normalen Zeilen gehören in das Feld "text". Kommt ein
// Feld dazwischen, wird ein neuer Teil begonnen und am Ende
// angehängt.
static void normal_zeile(Leser &l, const char *p, int n)
{
    if (!l.normal_aktiv)
    {
        const char *vorher = l.karte->feld[F_TEXT];
        l.karte->feld[F_TEXT] = nullptr;
        sammeln_start(l, l.normal, &l.karte->feld[F_TEXT]);
        l.normal_aktiv = true;
        zeile_anhaengen(l, l.normal, p, n);
        // Text gab es schon (z. B. vor einem Feld): merken, um ihn
        // beim Abschluss davorzusetzen
        if (vorher != nullptr)
        {
            // Sofort abschließen und verbinden geht nicht, weil
            // noch Zeilen kommen. Deshalb: alten Text vorne
            // eintragen, neuen Teil später anhängen.
            l.karte->feld[F_TEXT] = vorher;
            l.normal.ziel = nullptr;
        }
        return;
    }
    zeile_anhaengen(l, l.normal, p, n);
}

static void normal_abschliessen(Leser &l)
{
    if (!l.normal_aktiv) return;
    l.normal_aktiv = false;
    bool nur_leer = (l.normal.ende == l.normal.start);
    char *null = sammeln_ende(l, l.normal);
    if (l.normal.ziel == nullptr)
    {
        // Nur leere Zeilen nach einem Feld: nichts anhängen
        if (nur_leer) return;
        // Zweiter Teil: an den vorhandenen Text anhängen
        l.karte->feld[F_TEXT] = verbinden(*l.datei, l.karte->feld[F_TEXT],
                                          l.feld_ende[F_TEXT], l.normal.start);
    }
    else
    {
        l.karte->feld[F_TEXT] = l.normal.start;
    }
    l.feld_ende[F_TEXT] = null;
}

// Liest die Datei in d.puffer und füllt d.kopf und d.karten.
// Gibt false zurück, wenn kein Speicher da ist.
static bool datei_lesen(Datei &d)
{
    char *r = d.puffer;
    if ((uint8_t)r[0] == 0xEF && (uint8_t)r[1] == 0xBB && (uint8_t)r[2] == 0xBF) r += 3;

    // Karten zählen, damit genau so viel Platz reserviert wird
    int anzahl = 0;
    for (const char *p = r; *p; )
    {
        if (p[0] == '=' && p[1] == '=' && p[2] == '=') anzahl++;
        const char *nl = strchr(p, '\n');
        if (nl == nullptr) break;
        p = nl + 1;
    }
    d.karten = (SdKarte *)calloc(anzahl > 0 ? anzahl : 1, sizeof(SdKarte));
    if (d.karten == nullptr) return false;
    d.anzahl = 0;

    Leser l;
    memset(&l, 0, sizeof(l));
    l.datei = &d;
    l.w = d.puffer;

    while (*r)
    {
        char *nl = strchr(r, '\n');
        int n = nl ? (int)(nl - r) : (int)strlen(r);
        const char *p = r;
        r = nl ? nl + 1 : r + n;
        if (n > 0 && p[n - 1] == '\r') n--;

        // Neue Karte
        if (beginnt_mit(p, n, "==="))
        {
            feld_fertig(l);
            normal_abschliessen(l);
            l.karte = &d.karten[d.anzahl++];
            const char *t = p + 3;
            int tn = n - 3;
            leer_weg(t, tn);
            memmove(l.w, t, tn);
            l.karte->titel = l.w;
            l.w += tn;
            *l.w++ = '\0';
            continue;
        }

        // Fortsetzung eines Feldes: eingerückt oder leer
        if (l.feld_aktiv && (beginnt_mit(p, n, "    ") || n == 0))
        {
            zeile_anhaengen(l, l.feld, n >= 4 ? p + 4 : p, n >= 4 ? n - 4 : 0);
            continue;
        }
        feld_fertig(l);

        if (n > 0 && p[0] == '#') continue;   // Kommentar

        if (l.karte == nullptr)
        {
            // Kopf der Datei
            int wl = kopf_wort(p, n);
            if (wl < 0) continue;
            int k = -1;
            for (int i = 0; i < K_ANZAHL; i++)
            {
                if ((int)strlen(KOPF_NAMEN[i]) == wl && memcmp(p, KOPF_NAMEN[i], wl) == 0) k = i;
            }
            const char *rest = p + wl + 1;
            int rn = n - wl - 1;
            leer_weg(rest, rn);
            sammeln_start(l, l.feld, k >= 0 ? &d.kopf[k] : &l.papierkorb);
            l.feld_aktiv = true;
            l.feld_nr = -1;
            if (rn > 0) zeile_anhaengen(l, l.feld, rest, rn);
            continue;
        }

        // Feld einer Karte
        int f = schluessel(p, n, FELD_NAMEN, F_ANZAHL);
        if (f >= 0)
        {
            normal_abschliessen(l);
            int kl = strlen(FELD_NAMEN[f]);
            const char *rest = p + kl + 1;
            int rn = n - kl - 1;
            leer_weg(rest, rn);
            sammeln_start(l, l.feld, &l.karte->feld[f]);
            l.feld_aktiv = true;
            l.feld_nr = f;
            if (rn > 0) zeile_anhaengen(l, l.feld, rest, rn);
            continue;
        }

        // Normale Zeile: Text der Karte. Leere Zeilen vor dem
        // ersten Text zählen nicht.
        if (n == 0 && !l.normal_aktiv && l.karte->feld[F_TEXT] == nullptr) continue;
        normal_zeile(l, p, n);
    }
    feld_fertig(l);
    normal_abschliessen(l);
    return true;
}

static void datei_frei(Datei &d)
{
    for (int i = 0; i < d.extra_anzahl; i++) free(d.extra[i]);
    free(d.extra);
    free(d.karten);
    free(d.puffer);
    memset(&d, 0, sizeof(d));
}

// Datei von der Karte lesen. false = nicht da oder kein Speicher.
static bool datei_laden(Datei &d, const char *pfad)
{
    memset(&d, 0, sizeof(d));
    size_t laenge = 0;
    d.puffer = hw_datei_lesen(pfad, &laenge);
    if (d.puffer == nullptr) return false;
    if (!datei_lesen(d))
    {
        datei_frei(d);
        return false;
    }
    return true;
}

static const char *kopf(const Datei &d, KopfFeld k, const char *standard = "")
{
    return d.kopf[k] != nullptr ? d.kopf[k] : standard;
}

static bool ist_ja(const char *s)
{
    return s != nullptr && strcmp(s, "ja") == 0;
}


// ============================================================
// TEIL 2: PFADE UND MERKEN
// ============================================================

static void pfad_dazu(char *ziel, const char *ordner, const char *name)
{
    if (strcmp(ordner, "/") == 0)
        snprintf(ziel, PFAD_MAX, "/%s", name);
    else
        snprintf(ziel, PFAD_MAX, "%s/%s", ordner, name);
}

// Ordner einer Datei bzw. Elternordner: alles vor dem letzten "/"
static void eltern(char *ziel, const char *pfad)
{
    strncpy(ziel, pfad, PFAD_MAX - 1);
    ziel[PFAD_MAX - 1] = '\0';
    char *s = strrchr(ziel, '/');
    if (s == nullptr || s == ziel) strcpy(ziel, "/");
    else *s = '\0';
}

// Prüfsumme des Pfads: Name für "gewusst" im Flash
static uint32_t crc32(const char *s)
{
    uint32_t c = 0xFFFFFFFF;
    while (*s)
    {
        c ^= (uint8_t)*s++;
        for (int i = 0; i < 8; i++) c = (c >> 1) ^ (0xEDB88320 & (0 - (c & 1)));
    }
    return ~c;
}

// Bei welcher Karte man in welcher Datei war (nur bis zum Ausschalten)
struct Stelle
{
    uint32_t crc;
    int      karte;
};
static Stelle stellen[32];
static int    stellen_naechste = 0;

static int stelle_holen(uint32_t crc)
{
    for (const Stelle &s : stellen) if (s.crc == crc) return s.karte;
    return 0;
}

static void stelle_merken(uint32_t crc, int karte)
{
    for (Stelle &s : stellen)
    {
        if (s.crc == crc) { s.karte = karte; return; }
    }
    stellen[stellen_naechste] = Stelle{ crc, karte };
    stellen_naechste = (stellen_naechste + 1) % ANZAHL_VON(stellen);
}


// ============================================================
// TEIL 3: DIE OFFENE DATEI
// ============================================================

enum Art { ART_KARTEIKARTEN, ART_LERNKARTEN, ART_BAUTEILE, ART_UNBEKANNT };

static Art art_von(const Datei &d)
{
    const char *a = kopf(d, K_ART);
    if (strcmp(a, "karteikarten") == 0) return ART_KARTEIKARTEN;
    if (strcmp(a, "lernkarten") == 0) return ART_LERNKARTEN;
    if (strcmp(a, "bauteile") == 0) return ART_BAUTEILE;
    return ART_UNBEKANNT;
}

static Datei    offen;                  // die geladene Datei
static char     offen_pfad[PFAD_MAX];
static uint32_t offen_crc;
static Art      offen_art = ART_UNBEKANNT;

// Je nach Art: die Karten im Format der Seiten
static Karte         *kk_karten;
static uint16_t      *kk_reihenfolge;
static uint8_t       *kk_gewusst;
static char           kk_name[12];
static Stapel         kk_stapel;
static Thema         *lk_themen;
static Schnittstelle *lk_sst;           // nur bei Karten mit "verbindung:"
static Lernstapel     lk_stapel;
static Bauteil       *bt_bauteile;

static void offen_freigeben()
{
    if (offen.puffer == nullptr) return;

    // Stelle merken
    int stelle = 0;
    if (offen_art == ART_KARTEIKARTEN) stelle = kk_stapel.current;
    if (offen_art == ART_LERNKARTEN)   stelle = lk_stapel.current;
    stelle_merken(offen_crc, stelle);

    free(kk_karten);      kk_karten = nullptr;
    free(kk_reihenfolge); kk_reihenfolge = nullptr;
    free(kk_gewusst);     kk_gewusst = nullptr;
    free(lk_themen);      lk_themen = nullptr;
    free(lk_sst);         lk_sst = nullptr;
    free(bt_bauteile);    bt_bauteile = nullptr;
    bauteile_setzen(nullptr, 0);
    datei_frei(offen);
    offen_pfad[0] = '\0';
    offen_art = ART_UNBEKANNT;
}

// Bild einer Schnittstelle: Die Lernkarte ruft es ohne Nummer auf,
// die aktuelle Karte steht aber im Stapel.
static void schnittstellen_bild(lv_obj_t *f)
{
    zeichnung_verschieben(0, 0);
    schnittstelle_zeichnen(f, lk_sst[lk_stapel.current]);
}

// Zerlegt "TX > RX" in eine Leitung. Die Teile zeigen in die Datei
// (deshalb wird der Text dort zerschnitten).
static void leitung_lesen(char *zeile, Leitung &l)
{
    l.links = zeile;
    l.rechts = nullptr;
    l.richtung = '-';
    for (const char *zeichen = "><=-"; *zeichen; zeichen++)
    {
        char muster[4] = { ' ', *zeichen, ' ', '\0' };
        char *t = strstr(zeile, muster);
        if (t != nullptr)
        {
            *t = '\0';
            l.richtung = *zeichen;
            l.rechts = t + 3;
            return;
        }
    }
}

static Bild verbindung_von(const char *s)
{
    if (strcmp(s, "punkt") == 0) return Bild::Punkt;
    if (strcmp(s, "bus") == 0)   return Bild::Bus;
    if (strcmp(s, "busr") == 0)  return Bild::BusR;
    if (strcmp(s, "funk") == 0)  return Bild::Funk;
    return Bild::Keins;
}

// Macht aus den Karten der Datei die Daten für die Seiten
static bool offen_vorbereiten()
{
    const int n = offen.anzahl;
    if (n == 0) return false;

    if (offen_art == ART_KARTEIKARTEN)
    {
        kk_karten      = (Karte *)calloc(n, sizeof(Karte));
        kk_reihenfolge = (uint16_t *)calloc(n, sizeof(uint16_t));
        kk_gewusst     = (uint8_t *)calloc((n + 7) / 8, 1);
        if (!kk_karten || !kk_reihenfolge || !kk_gewusst) return false;
        for (int i = 0; i < n; i++)
        {
            const SdKarte &k = offen.karten[i];
            kk_karten[i] = Karte{ k.titel, k.feld[F_TEXT] ? k.feld[F_TEXT] : "" };
        }
        snprintf(kk_name, sizeof(kk_name), "g%08lx", (unsigned long)offen_crc);
        kk_stapel = Stapel{ kopf(offen, K_TITEL), kk_karten, n, kk_reihenfolge, kk_gewusst, kk_name,
                            ist_ja(offen.kopf[K_UMKEHRBAR]), ist_ja(offen.kopf[K_VORNE_CODE]),
                            stelle_holen(offen_crc) % n, false, false, false };
        return true;
    }

    if (offen_art == ART_LERNKARTEN)
    {
        lk_themen = (Thema *)calloc(n, sizeof(Thema));
        if (!lk_themen) return false;
        bool mit_sst = false;
        for (int i = 0; i < n; i++) if (offen.karten[i].feld[F_VERBINDUNG]) mit_sst = true;
        if (mit_sst)
        {
            lk_sst = (Schnittstelle *)calloc(n, sizeof(Schnittstelle));
            if (!lk_sst) return false;
        }
        for (int i = 0; i < n; i++)
        {
            SdKarte &k = offen.karten[i];
            BildFunktion bild = bild_suchen(k.feld[F_BILD]);
            if (k.feld[F_VERBINDUNG] && lk_sst)
            {
                Schnittstelle &s = lk_sst[i];
                s.name = k.titel;
                s.bild = verbindung_von(k.feld[F_VERBINDUNG]);
                // Geräte: "µC | Modul | Display"
                const char **geraete[3] = { &s.geraet_links, &s.geraet_rechts, &s.geraet_drei };
                char *g = (char *)k.feld[F_GERAETE];
                for (int j = 0; j < 3 && g != nullptr; j++)
                {
                    char *trenner = strstr(g, " | ");
                    if (trenner) *trenner = '\0';
                    *geraete[j] = g;
                    g = trenner ? trenner + 3 : nullptr;
                }
                // Leitungen: eine pro Zeile, höchstens 4
                char *z = (char *)k.feld[F_LEITUNG];
                for (int j = 0; j < 4 && z != nullptr; j++)
                {
                    char *nl = strchr(z, '\n');
                    if (nl) *nl = '\0';
                    leitung_lesen(z, s.leitungen[j]);
                    z = nl ? nl + 1 : nullptr;
                }
                s.text = k.feld[F_TEXT];
                bild = schnittstellen_bild;
            }
            lk_themen[i] = Thema{ k.titel, bild, k.feld[F_CODE], k.feld[F_TEXT], k.feld[F_LOESUNG] };
        }
        lk_stapel = Lernstapel{ kopf(offen, K_TITEL), n, nullptr, nullptr, 0,
                                kopf(offen, K_AUFDECKEN, "Tippen für die Lösung"),
                                stelle_holen(offen_crc) % n, lk_themen };
        return true;
    }

    if (offen_art == ART_BAUTEILE)
    {
        bt_bauteile = (Bauteil *)calloc(n, sizeof(Bauteil));
        if (!bt_bauteile) return false;
        for (int i = 0; i < n; i++)
        {
            const SdKarte &k = offen.karten[i];
            Symbol symbol = Symbol::Widerstand;
            if (k.feld[F_SYMBOL]) symbol_aus_name(k.feld[F_SYMBOL], &symbol);
            auto oder_strich = [](const char *s) { return s ? s : "-"; };
            bt_bauteile[i] = Bauteil{ k.titel, symbol, oder_strich(k.feld[F_FORMELZEICHEN]),
                                      oder_strich(k.feld[F_EINHEIT]), oder_strich(k.feld[F_FORMEL]),
                                      k.feld[F_TEXT] ? k.feld[F_TEXT] : "" };
        }
        bauteile_setzen(bt_bauteile, n);
        return true;
    }
    return false;
}

// Datei öffnen (wenn sie nicht schon offen ist)
static bool offen_laden(const char *pfad)
{
    if (offen.puffer != nullptr && strcmp(pfad, offen_pfad) == 0) return true;
    offen_freigeben();

    hw_sd_start();
    bool ok = datei_laden(offen, pfad);
    hw_sd_ende();
    if (!ok) return false;

    strncpy(offen_pfad, pfad, PFAD_MAX - 1);
    offen_crc = crc32(pfad);
    offen_art = art_von(offen);
    if (!offen_vorbereiten())
    {
        offen_freigeben();
        return false;
    }
    return true;
}


// --- Vokabel-Quiz (bei Karteikarten mit "quiz:") --------------

static bool kk_umgedreht()
{
    return kk_stapel.umkehrbar && einstellungen.deutsch_zuerst;
}

static void kk_frage(lv_obj_t *bereich, int i)
{
    lv_obj_t *label = lv_label_create(bereich);
    const char *frage = kk_umgedreht() ? kk_karten[i].hinten : kk_karten[i].vorne;
    lv_label_set_text(label, frage);
    // Kurze Fragen (Wörter, Abkürzungen) groß, lange Fragen normal
    const lv_font_t *schrift = strlen(frage) <= 20 ? FONT_GROSS : FONT_NORMAL;
    lv_obj_set_style_text_font(label, kk_stapel.vorne_code && !kk_umgedreht() ? FONT_CODE : schrift, 0);
    lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(label, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(label, lv_pct(100));
    lv_obj_center(label);
}

static const char *kk_antwort(int i)
{
    return kk_umgedreht() ? kk_karten[i].vorne : kk_karten[i].hinten;
}

static AuswahlQuiz kk_quiz = { "QUIZ", 0, kk_frage, kk_antwort, 0, 0 };


// ============================================================
// TEIL 4: MENÜS
// ============================================================

// Ein Knopf in einem Menü
struct Eintrag
{
    char name[48];             // Datei- oder Ordnername
    bool ordner;
    bool quiz;                 // Quiz zu einer Datei
    char text[TITEL_MAX + 8];  // Beschriftung des Knopfs
};

// Das zuletzt gebaute Menü (wird wiederverwendet, wenn man zurückkommt)
static char    menue_pfad[PFAD_MAX] = "";
static char    menue_titel[TITEL_MAX];
static Eintrag menue[EINTRAEGE_MAX];
static int     menue_anzahl = 0;
static bool    menue_hat_dateien = false;

static void show_ordner(const char *pfad);


// Liest "titel:" und "knopf:" aus _titel.txt eines Ordners
static void ordner_name(const char *ordner, char *titel, char *knopf)
{
    char pfad[PFAD_MAX];
    pfad_dazu(pfad, ordner, "_titel.txt");
    Datei d;
    const char *name = strrchr(ordner, '/');
    name = name ? name + 1 : ordner;
    // Ohne _titel.txt: Ordnername ohne Nummer, groß geschrieben
    const char *ohne_nummer = name;
    while (*ohne_nummer >= '0' && *ohne_nummer <= '9') ohne_nummer++;
    if (*ohne_nummer == '_') ohne_nummer++;
    int i = 0;
    for (; ohne_nummer[i] && i < TITEL_MAX - 1; i++)
    {
        char c = ohne_nummer[i];
        titel[i] = (c >= 'a' && c <= 'z') ? c - 32 : (c == '_' ? ' ' : c);
    }
    titel[i] = '\0';
    strcpy(knopf, titel);

    if (datei_laden(d, pfad))
    {
        if (d.kopf[K_TITEL]) snprintf(titel, TITEL_MAX, "%s", d.kopf[K_TITEL]);
        snprintf(knopf, TITEL_MAX, "%s", kopf(d, K_KNOPF, titel));
        datei_frei(d);
    }
}

// Sammelt die Namen in einem Ordner (für hw_ordner_lesen)
struct Sammlung
{
    Eintrag *liste;
    int      anzahl;
    bool     nur_ordner;
};

static void name_gefunden(const char *name, bool ist_ordner, void *daten)
{
    Sammlung &s = *(Sammlung *)daten;
    if (s.anzahl >= EINTRAEGE_MAX) return;
    if (name[0] == '_' || name[0] == '.') return;
    if (!ist_ordner)
    {
        if (s.nur_ordner) return;
        int l = strlen(name);
        if (l < 5 || strcmp(name + l - 4, ".txt") != 0) return;
    }
    Eintrag &e = s.liste[s.anzahl++];
    memset(&e, 0, sizeof(e));
    snprintf(e.name, sizeof(e.name), "%s", name);
    e.ordner = ist_ordner;
}

static int nach_name(const void *a, const void *b)
{
    return strcmp(((const Eintrag *)a)->name, ((const Eintrag *)b)->name);
}

// Baut die Einträge für einen Ordner
static void menue_lesen(const char *pfad, bool nur_ordner)
{
    if (strcmp(pfad, menue_pfad) == 0) return;   // schon da
    hw_sd_start();

    Eintrag gefunden[EINTRAEGE_MAX];
    Sammlung s = { gefunden, 0, nur_ordner };
    hw_ordner_lesen(pfad, name_gefunden, &s);
    qsort(gefunden, s.anzahl, sizeof(Eintrag), nach_name);

    char knopf[TITEL_MAX];
    ordner_name(pfad, menue_titel, knopf);

    menue_anzahl = 0;
    menue_hat_dateien = false;
    for (int i = 0; i < s.anzahl && menue_anzahl < EINTRAEGE_MAX; i++)
    {
        Eintrag e = gefunden[i];
        char voll[PFAD_MAX];
        pfad_dazu(voll, pfad, e.name);
        if (e.ordner)
        {
            char titel[TITEL_MAX];
            ordner_name(voll, titel, knopf);
            snprintf(e.text, sizeof(e.text), "%s", nur_ordner ? knopf : titel);
            menue[menue_anzahl++] = e;
            continue;
        }
        Datei d;
        if (!datei_laden(d, voll)) continue;
        snprintf(e.text, sizeof(e.text), "%.36s (%d)", kopf(d, K_TITEL, e.name), d.anzahl);
        menue[menue_anzahl++] = e;
        menue_hat_dateien = true;
        Art art = art_von(d);
        if (d.kopf[K_QUIZ] && (art == ART_KARTEIKARTEN || art == ART_BAUTEILE) &&
            menue_anzahl < EINTRAEGE_MAX)
        {
            Eintrag &q = menue[menue_anzahl++];
            q = e;
            q.quiz = true;
            snprintf(q.text, sizeof(q.text), "%s", d.kopf[K_QUIZ]);
        }
        datei_frei(d);
    }
    snprintf(menue_pfad, sizeof(menue_pfad), "%s", pfad);
    hw_sd_ende();
}


// --- Öffnen ----------------------------------------------------

static char zurueck_ordner[PFAD_MAX] = "/";

static void back_to_ordner(lv_event_t *event) { show_ordner(zurueck_ordner); }

// Öffnet eine Datei bei Karte "karte" (-1 = wo man zuletzt war)
static void datei_zeigen(const char *pfad, int karte, bool quiz, lv_event_cb_t zurueck)
{
    if (!offen_laden(pfad))
    {
        show_menu();
        return;
    }
    switch (offen_art)
    {
        case ART_KARTEIKARTEN:
            if (quiz)
            {
                kk_quiz.titel = kopf(offen, K_QUIZ, "QUIZ");
                kk_quiz.anzahl = offen.anzahl;
                kk_quiz.richtige = 0;
                kk_quiz.gestellt = 0;
                show_auswahl_quiz(kk_quiz, zurueck);
            }
            else if (karte >= 0) show_karten_bei(kk_stapel, karte, zurueck);
            else                 show_karten(kk_stapel, zurueck);
            break;
        case ART_LERNKARTEN:
            if (karte >= 0) lk_stapel.current = karte;
            show_lernkarten(lk_stapel, zurueck);
            break;
        case ART_BAUTEILE:
            if (quiz) show_bauteil_quiz(kopf(offen, K_QUIZ, "QUIZ"), zurueck);
            else      show_bauteile_bei(karte >= 0 ? karte : stelle_holen(offen_crc), zurueck);
            break;
        default:
            break;
    }
}

static void eintrag_clicked(lv_event_t *event)
{
    int nr = menu_nummer(event);
    if (nr < 0 || nr >= menue_anzahl) return;
    char pfad[PFAD_MAX];
    pfad_dazu(pfad, menue_pfad, menue[nr].name);
    if (menue[nr].ordner)
    {
        show_ordner(pfad);
        return;
    }
    snprintf(zurueck_ordner, sizeof(zurueck_ordner), "%s", menue_pfad);
    datei_zeigen(pfad, -1, menue[nr].quiz, back_to_ordner);
}


// ============================================================
// TEIL 5: SUCHE ÜBER EINEN ORDNER
// ============================================================
//
// Beim Öffnen der Suche werden alle Dateien im Ordner (auch in
// Unterordnern) gelesen. Von jeder Karte werden nur die Texte für
// die Liste behalten.

struct Fund
{
    uint16_t    datei;
    uint16_t    karte;
    const char *links;
    const char *rechts;
};

static char  (*such_dateien)[PFAD_MAX] = nullptr;
static int     such_dateien_anzahl = 0;
static Fund   *funde = nullptr;
static int     funde_anzahl = 0;
static int     funde_platz = 0;
static char  **such_bloecke = nullptr;   // Speicher für die Texte
static int     such_bloecke_anzahl = 0;
static size_t  such_frei = 0;            // Platz im letzten Block

static void suche_freigeben()
{
    for (int i = 0; i < such_bloecke_anzahl; i++) free(such_bloecke[i]);
    free(such_bloecke);
    free(funde);
    free(such_dateien);
    such_bloecke = nullptr; such_bloecke_anzahl = 0; such_frei = 0;
    funde = nullptr; funde_anzahl = 0; funde_platz = 0;
    such_dateien = nullptr; such_dateien_anzahl = 0;
}

// Kopiert eine Zeile (bis "\n", höchstens 60 Zeichen) in den Speicher
static const char *such_text(const char *s)
{
    if (s == nullptr) return "";
    int n = 0;
    while (s[n] && s[n] != '\n' && n < 60) n++;
    if ((size_t)n + 1 > such_frei)
    {
        constexpr size_t BLOCK = 8192;
        char **neu = (char **)realloc(such_bloecke, (such_bloecke_anzahl + 1) * sizeof(char *));
        if (neu == nullptr) return "";
        such_bloecke = neu;
        such_bloecke[such_bloecke_anzahl] = (char *)malloc(BLOCK);
        if (such_bloecke[such_bloecke_anzahl] == nullptr) return "";
        such_bloecke_anzahl++;
        such_frei = BLOCK;
    }
    char *ziel = such_bloecke[such_bloecke_anzahl - 1] + (8192 - such_frei);
    memcpy(ziel, s, n);
    ziel[n] = '\0';
    such_frei -= n + 1;
    return ziel;
}

static void suche_datei(const char *pfad)
{
    Datei d;
    if (!datei_laden(d, pfad)) return;
    char (*neu)[PFAD_MAX] = (char (*)[PFAD_MAX])realloc(such_dateien, (such_dateien_anzahl + 1) * PFAD_MAX);
    if (neu == nullptr) { datei_frei(d); return; }
    such_dateien = neu;
    snprintf(such_dateien[such_dateien_anzahl], PFAD_MAX, "%s", pfad);
    int nr = such_dateien_anzahl++;

    Art art = art_von(d);
    bool code_als_titel = strcmp(kopf(d, K_SUCHE), "code") == 0;
    const char *rechts = such_text(kopf(d, K_TITEL));
    for (int i = 0; i < d.anzahl; i++)
    {
        if (funde_anzahl >= funde_platz)
        {
            int platz = funde_platz ? funde_platz * 2 : 256;
            Fund *f = (Fund *)realloc(funde, platz * sizeof(Fund));
            if (f == nullptr) break;
            funde = f;
            funde_platz = platz;
        }
        const SdKarte &k = d.karten[i];
        Fund &f = funde[funde_anzahl++];
        f.datei = nr;
        f.karte = i;
        f.links = such_text(code_als_titel && k.feld[F_CODE] ? k.feld[F_CODE] : k.titel);
        f.rechts = art == ART_KARTEIKARTEN ? such_text(k.feld[F_TEXT]) : rechts;
    }
    datei_frei(d);
}

static void suche_ordner(const char *pfad, int tiefe)
{
    Eintrag namen[EINTRAEGE_MAX];
    Sammlung s = { namen, 0, false };
    hw_ordner_lesen(pfad, name_gefunden, &s);
    qsort(namen, s.anzahl, sizeof(Eintrag), nach_name);
    for (int i = 0; i < s.anzahl; i++)
    {
        char voll[PFAD_MAX];
        pfad_dazu(voll, pfad, namen[i].name);
        if (namen[i].ordner)
        {
            if (tiefe < 4) suche_ordner(voll, tiefe + 1);
        }
        else
        {
            suche_datei(voll);
        }
    }
}

static int  fund_anzahl() { return funde_anzahl; }
static void fund_text(int i, const char **a, const char **b) { *a = funde[i].links; *b = funde[i].rechts; }

static void suche_zurueck(lv_event_t *event);

static void fund_oeffnen(int i, lv_event_cb_t zurueck)
{
    datei_zeigen(such_dateien[funde[i].datei], funde[i].karte, false, zurueck);
}

static const ListenQuelle FUND_QUELLE[] = { { fund_anzahl, fund_text, fund_oeffnen } };
static Liste such_liste = { "", FUND_QUELLE, 1, suche_zurueck, "", 0 };
static char  such_pfad[PFAD_MAX] = "";
static char  such_titel[TITEL_MAX];

static void suche_zurueck(lv_event_t *event)
{
    show_ordner(such_pfad);
}

static void suche_clicked(lv_event_t *event)
{
    if (strcmp(such_pfad, menue_pfad) != 0)
    {
        // Anderer Ordner als beim letzten Mal: neu einlesen
        suche_freigeben();
        snprintf(such_pfad, sizeof(such_pfad), "%s", menue_pfad);
        snprintf(such_titel, sizeof(such_titel), "%s", menue_titel);
        such_liste.titel = such_titel;
        such_liste.suche[0] = '\0';
        such_liste.seite = 0;
        hw_sd_start();
        suche_ordner(such_pfad, 0);
        hw_sd_ende();
    }
    show_liste(such_liste);
}


// ============================================================
// TEIL 6: SEITEN
// ============================================================

static void back_from_ordner(lv_event_t *event)
{
    char hoch[PFAD_MAX];
    eltern(hoch, menue_pfad);
    if (strcmp(hoch, "/") == 0) show_menu();
    else show_ordner(hoch);
}

static void show_ordner(const char *pfad)
{
    menue_lesen(pfad, false);

    lv_obj_t *screen = create_page(menue_titel, back_from_ordner);

    MenuEintrag eintraege[EINTRAEGE_MAX];
    for (int i = 0; i < menue_anzahl; i++)
    {
        eintraege[i] = MenuEintrag{ menue[i].text, eintrag_clicked };
    }
    create_menu_buttons(screen, eintraege, menue_anzahl);
    if (menue_hat_dateien) create_such_button(screen, suche_clicked);

    show_screen(screen);
}


// --- Hauptmenü --------------------------------------------------

static Eintrag haupt[EINTRAEGE_MAX];
static int     haupt_anzahl = 0;

static void bereich_clicked(lv_event_t *event)
{
    int nr = (int)(intptr_t)lv_obj_get_user_data((lv_obj_t *)lv_event_get_current_target(event));
    if (nr < 0 || nr >= haupt_anzahl) return;
    char pfad[PFAD_MAX];
    pfad_dazu(pfad, "/", haupt[nr].name);
    show_ordner(pfad);
}

static void einstellungen_clicked(lv_event_t *event) { show_einstellungen(); }

static void nochmal_clicked(lv_event_t *event)
{
    menue_pfad[0] = '\0';
    show_menu();
}

// Liest die Ordner auf der obersten Ebene
static bool haupt_lesen()
{
    if (!hw_sd_start())
    {
        hw_sd_ende();
        haupt_anzahl = 0;
        return false;
    }
    menue_pfad[0] = '\0';
    menue_lesen("/", true);
    haupt_anzahl = menue_anzahl;
    memcpy(haupt, menue, sizeof(Eintrag) * menue_anzahl);
    menue_pfad[0] = '\0';   // "/" ist kein normales Untermenü
    hw_sd_ende();
    return true;
}

// Aufteilung (CYD 320 x 240, Waveshare 400 x 240 Punkte):
//
//   +--------------------------------+
//   |          MECHATRONIK           |
//   |  +-----------+ +-----------+   |
//   |  | SPANISCH  | | ENGLISCH  |   |    <- ein Knopf pro Ordner
//   |  +-----------+ +-----------+   |       auf der SD-Karte
//   |  |   ...     | |   ...     |   |
//   |  +-----------+ +-----------+   |
//   |  |  ...      | |EINSTELLUNG|   |    <- immer als Letztes
//   |  +-----------+ +-----------+   |
//   +--------------------------------+
//
// Sind es mehr als 8 Knöpfe, kann man die Liste schieben.
void show_menu()
{
    offen_freigeben();
    suche_freigeben();
    such_pfad[0] = '\0';
    bool karte_da = haupt_lesen();

    lv_obj_t *screen = lv_obj_create(nullptr);
    lv_obj_set_style_bg_color(screen, lv_color_hex(COLOR_BACKGROUND), 0);
    lv_obj_set_style_text_color(screen, lv_color_white(), 0);
    lv_obj_set_style_text_font(screen, FONT_NORMAL, 0);
    lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

    lv_obj_t *title = lv_label_create(screen);
    lv_label_set_text(title, "MECHATRONIK");
    lv_obj_set_style_text_font(title, FONT_GROSS, 0);
    setze_ausrichtung(title, LV_ALIGN_TOP_MID, 0, 12);

    constexpr int MARGIN = 10;
    constexpr int GAP    = 6;
    constexpr int BTN_W  = (BREITE - 2 * MARGIN - GAP) / 2;
    constexpr int BTN_H  = 44;

    if (!karte_da || haupt_anzahl == 0)
    {
        lv_obj_t *hinweis = lv_label_create(screen);
        lv_label_set_text(hinweis, karte_da
            ? "Auf der SD-Karte sind keine Inhalte. Kopiere den Inhalt des Ordners "
              "SD-Karte aus dem Projekt auf die Karte."
            : "Keine SD-Karte gefunden. Karte (FAT32) einstecken und NOCHMAL tippen.");
        lv_label_set_long_mode(hinweis, LV_LABEL_LONG_WRAP);
        setze_breite(hinweis, BREITE - 30);
        setze_pos(hinweis, 15, 56);
        create_button(screen, "NOCHMAL", MARGIN, HOEHE - 56, BTN_W, BTN_H, nochmal_clicked);
        create_button(screen, "EINSTELLUNGEN", MARGIN + BTN_W + GAP, HOEHE - 56, BTN_W, BTN_H,
                      einstellungen_clicked);
        create_akku_anzeige(screen);
        show_screen(screen);
        return;
    }

    // Knöpfe in einem Raster, das man bei Bedarf schieben kann
    lv_obj_t *raster = lv_obj_create(screen);
    lv_obj_remove_style_all(raster);
    setze_pos(raster, 0, 42);
    setze_groesse(raster, BREITE, HOEHE - 42);
    lv_obj_set_flex_flow(raster, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_hor(raster, px(MARGIN), 0);
    lv_obj_set_style_pad_bottom(raster, px(6), 0);
    lv_obj_set_style_pad_row(raster, px(GAP), 0);
    lv_obj_set_style_pad_column(raster, px(GAP), 0);
    lv_obj_set_scroll_dir(raster, LV_DIR_VER);
    lv_obj_set_style_bg_color(raster, lv_color_hex(COLOR_HINT), LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(raster, LV_OPA_COVER, LV_PART_SCROLLBAR);
    lv_obj_set_style_width(raster, px(3), LV_PART_SCROLLBAR);

    for (int i = 0; i < haupt_anzahl; i++)
    {
        lv_obj_t *b = create_button(raster, haupt[i].text, 0, 0, BTN_W, BTN_H, bereich_clicked);
        lv_obj_set_user_data(b, (void *)(intptr_t)i);
    }
    create_button(raster, "EINSTELLUNGEN", 0, 0, BTN_W, BTN_H, einstellungen_clicked);

    create_akku_anzeige(screen);
    show_screen(screen);
}


// ============================================================
// FÜR DIE EINSTELLUNGEN
// ============================================================

void inhalt_fortschritt_zuruecksetzen()
{
    memset(stellen, 0, sizeof(stellen));
    if (offen_art == ART_KARTEIKARTEN) stapel_zuruecksetzen(kk_stapel);
    if (offen_art == ART_LERNKARTEN)   lk_stapel.current = 0;
}

void inhalt_gewusst_loeschen()
{
    if (offen_art == ART_KARTEIKARTEN) stapel_gewusst_loeschen(kk_stapel);
    hw_gewusst_alle_loeschen();
}

int inhalt_anzahl_bereiche()
{
    return haupt_anzahl;
}


// ============================================================
// FÜR DEN TEST AUF DEM PC
// ============================================================
//
// Gibt alle Karten einer Datei so aus, wie sie gelesen wurden.
// Damit wird geprüft, dass das Programm die Dateien genauso liest
// wie das Werkzeug kartenformat.py.

void inhalt_test_ausgeben(const char *pfad, FILE *aus)
{
    Datei d;
    if (!datei_laden(d, pfad))
    {
        fprintf(aus, "FEHLER %s\n", pfad);
        return;
    }
    auto schreiben = [aus](const char *name, const char *wert) {
        if (wert == nullptr) return;
        fprintf(aus, "%s=", name);
        for (const char *p = wert; *p; p++)
        {
            if (*p == '\n') fputs("\\n", aus);
            else if (*p == '\\') fputs("\\\\", aus);
            else fputc(*p, aus);
        }
        fputc('\n', aus);
    };
    fprintf(aus, "# %s\n", pfad);
    for (int k = 0; k < K_ANZAHL; k++) schreiben(KOPF_NAMEN[k], d.kopf[k]);
    for (int i = 0; i < d.anzahl; i++)
    {
        fprintf(aus, "--- %d\n", i);
        schreiben("titel", d.karten[i].titel);
        for (int f = 0; f < F_ANZAHL; f++) schreiben(FELD_NAMEN[f], d.karten[i].feld[f]);
    }
    datei_frei(d);
}
