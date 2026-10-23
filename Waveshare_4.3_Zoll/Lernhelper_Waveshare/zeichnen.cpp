// ============================================================
// ZEICHNEN (Erklärung siehe zeichnen.h)
// ============================================================

#include <math.h>
#include "screens.h"
#include "zeichnen.h"


// ------------------------------------------------------------
// Punkte-Speicher
// ------------------------------------------------------------
//
// LVGL merkt sich bei einer Linie nur einen Zeiger auf die
// Punkte. Die Punkte müssen also so lange im Speicher bleiben,
// wie die Linie angezeigt wird. Deshalb kommen sie alle in
// diesen Speicher, schon in Pixel umgerechnet (mal SKALIERUNG).
// Beim nächsten Bild wird er wieder von vorne benutzt.

constexpr int PUNKTE_MAX = 1200;

static lv_point_precise_t speicher[PUNKTE_MAX];
static int belegt = 0;

// Verschiebung für alle Angaben (zeichnung_verschieben)
static int ver_x = 0;
static int ver_y = 0;


// Reserviert Platz für "anzahl" Punkte. nullptr = voll.
static lv_point_precise_t *platz(int anzahl)
{
    if (belegt + anzahl > PUNKTE_MAX)
    {
        LV_LOG_WARN("Punkte-Speicher voll, PUNKTE_MAX erhöhen");
        return nullptr;
    }
    lv_point_precise_t *p = &speicher[belegt];
    belegt += anzahl;
    return p;
}

static void setze(lv_point_precise_t &p, float x, float y)
{
    p.x = (lv_value_precise_t)lroundf((x + ver_x) * SKALIERUNG);
    p.y = (lv_value_precise_t)lroundf((y + ver_y) * SKALIERUNG);
}


// ------------------------------------------------------------
// Zeichenfläche
// ------------------------------------------------------------

lv_obj_t *zeichenflaeche_erstellen(lv_obj_t *parent, int w, int h)
{
    lv_obj_t *flaeche = lv_obj_create(parent);
    lv_obj_remove_style_all(flaeche);
    setze_groesse(flaeche, w, h);
    lv_obj_remove_flag(flaeche, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(flaeche, LV_OBJ_FLAG_CLICKABLE);

    // Es ist immer nur eine Zeichnung zu sehen, deshalb kann der
    // Speicher wieder von vorne benutzt werden
    belegt = 0;
    ver_x = ver_y = 0;
    return flaeche;
}

void zeichnung_leeren(lv_obj_t *flaeche)
{
    lv_obj_clean(flaeche);
    belegt = 0;
    ver_x = ver_y = 0;
}

void zeichnung_verschieben(int dx, int dy)
{
    ver_x = dx;
    ver_y = dy;
}


// ------------------------------------------------------------
// Grundformen
// ------------------------------------------------------------

static lv_obj_t *linie_erstellen(lv_obj_t *f, lv_point_precise_t *p, int anzahl, int breite,
                                 uint32_t farbe = 0xFFFFFF)
{
    lv_obj_t *line = lv_line_create(f);
    lv_line_set_points(line, p, anzahl);
    lv_obj_set_style_line_width(line, px(breite), 0);
    lv_obj_set_style_line_color(line, lv_color_hex(farbe), 0);
    lv_obj_set_style_line_rounded(line, true, 0);
    lv_obj_remove_flag(line, LV_OBJ_FLAG_CLICKABLE);
    return line;
}

void linie(lv_obj_t *f, std::initializer_list<Punkt> punkte, int breite)
{
    lv_point_precise_t *p = platz(punkte.size());
    if (p == nullptr) return;

    int i = 0;
    for (const Punkt &q : punkte)
    {
        setze(p[i++], q.x, q.y);
    }
    linie_erstellen(f, p, punkte.size(), breite);
}

void linie(lv_obj_t *f, const lv_point_precise_t *punkte, int anzahl, int breite)
{
    lv_point_precise_t *p = platz(anzahl);
    if (p == nullptr) return;

    for (int i = 0; i < anzahl; i++)
    {
        setze(p[i], punkte[i].x, punkte[i].y);
    }
    linie_erstellen(f, p, anzahl, breite);
}

void gestrichelt(lv_obj_t *f, Punkt a, Punkt b, int breite)
{
    lv_point_precise_t *p = platz(2);
    if (p == nullptr) return;

    setze(p[0], a.x, a.y);
    setze(p[1], b.x, b.y);

    lv_obj_t *line = lv_line_create(f);
    lv_line_set_points(line, p, 2);
    lv_obj_set_style_line_width(line, px(breite), 0);
    lv_obj_set_style_line_color(line, lv_color_white(), 0);
    lv_obj_set_style_line_dash_width(line, px(4), 0);
    lv_obj_set_style_line_dash_gap(line, px(3), 0);
    lv_obj_remove_flag(line, LV_OBJ_FLAG_CLICKABLE);
}

void pfeil(lv_obj_t *f, Punkt von, Punkt nach, int breite)
{
    // Richtung der Linie, auf Länge 1 gebracht
    float dx = nach.x - von.x;
    float dy = nach.y - von.y;
    float laenge = sqrtf(dx * dx + dy * dy);
    if (laenge < 1) return;
    dx /= laenge;
    dy /= laenge;

    // Pfeilspitze: 5 Punkte zurück, 3 Punkte zur Seite
    lv_point_precise_t *p = platz(5);
    if (p == nullptr) return;

    setze(p[0], von.x, von.y);
    setze(p[1], nach.x, nach.y);
    setze(p[2], nach.x - 5 * dx - 3 * dy, nach.y - 5 * dy + 3 * dx);
    setze(p[3], nach.x, nach.y);
    setze(p[4], nach.x - 5 * dx + 3 * dy, nach.y - 5 * dy - 3 * dx);

    linie_erstellen(f, &p[0], 2, breite);
    linie_erstellen(f, &p[2], 3, breite);
}

void rechteck(lv_obj_t *f, int x, int y, int w, int h, int rand, bool gefuellt)
{
    lv_obj_t *rect = lv_obj_create(f);
    lv_obj_remove_style_all(rect);
    setze_groesse(rect, w, h);
    setze_pos(rect, x + ver_x, y + ver_y);
    lv_obj_set_style_border_width(rect, px(rand), 0);
    lv_obj_set_style_border_color(rect, lv_color_white(), 0);
    if (gefuellt)
    {
        lv_obj_set_style_bg_color(rect, lv_color_white(), 0);
        lv_obj_set_style_bg_opa(rect, LV_OPA_COVER, 0);
    }
    lv_obj_remove_flag(rect, LV_OBJ_FLAG_CLICKABLE);
}

void kreis(lv_obj_t *f, int cx, int cy, int radius, const char *text, int rand)
{
    lv_obj_t *circle = lv_obj_create(f);
    lv_obj_remove_style_all(circle);
    setze_groesse(circle, 2 * radius, 2 * radius);
    setze_pos(circle, cx - radius + ver_x, cy - radius + ver_y);
    lv_obj_set_style_radius(circle, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(circle, px(rand), 0);
    lv_obj_set_style_border_color(circle, lv_color_white(), 0);
    lv_obj_remove_flag(circle, LV_OBJ_FLAG_CLICKABLE);

    if (text != nullptr)
    {
        lv_obj_t *label = lv_label_create(circle);
        lv_label_set_text(label, text);
        lv_obj_set_style_text_font(label, radius >= 16 ? FONT_GROSS : FONT_NORMAL, 0);
        lv_obj_center(label);
    }
}

void punkt(lv_obj_t *f, int x, int y)
{
    lv_obj_t *dot = lv_obj_create(f);
    lv_obj_remove_style_all(dot);
    lv_obj_set_size(dot, px(6), px(6));
    lv_obj_set_pos(dot, px(x + ver_x) - px(3), px(y + ver_y) - px(3));
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(dot, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
    lv_obj_remove_flag(dot, LV_OBJ_FLAG_CLICKABLE);
}

lv_obj_t *beschriftung(lv_obj_t *f, const char *text, int x, int y, uint32_t farbe)
{
    lv_obj_t *label = lv_label_create(f);
    lv_label_set_text(label, text);
    setze_pos(label, x + ver_x, y + ver_y);
    lv_obj_set_style_text_color(label, lv_color_hex(farbe), 0);
    return label;
}

void boegen(lv_obj_t *f, int x, int y, int radius, int anzahl, bool senkrecht, bool umgedreht)
{
    // Jeder Halbkreis besteht aus 9 Punkten
    lv_point_precise_t *p = platz(anzahl * 9);
    if (p == nullptr) return;

    int i = 0;
    for (int bogen = 0; bogen < anzahl; bogen++)
    {
        float mitte = radius + 2 * radius * bogen;
        for (int schritt = 0; schritt <= 8; schritt++)
        {
            float winkel = 3.14159265f * schritt / 8;
            float entlang = mitte - radius * cosf(winkel);
            float quer    = -radius * sinf(winkel);
            if (umgedreht) quer = -quer;
            if (senkrecht)
                setze(p[i++], x - quer, y + entlang);
            else
                setze(p[i++], x + entlang, y + quer);
        }
    }
    linie_erstellen(f, p, anzahl * 9, 2);
}


// ------------------------------------------------------------
// Schaltzeichen für Schaltungen
// ------------------------------------------------------------
//
// Jedes Bauteil wird "waagrecht" beschrieben: u läuft entlang
// der Leitung, v quer dazu. Die Achse rechnet das auf die echte
// Lage um, so braucht jedes Bauteil nur eine Beschreibung.

struct Achse
{
    int  x, y;
    bool senkrecht;
    int  vorzeichen;   // -1 dreht die Richtung um (Dioden)

    Punkt operator()(int u, int v) const
    {
        u *= vorzeichen;
        if (senkrecht)
            return Punkt{ (int16_t)(x - v), (int16_t)(y + u) };
        return Punkt{ (int16_t)(x + u), (int16_t)(y + v) };
    }
};

static Achse achse(int x, int y, bool senkrecht)
{
    return Achse{ x, y, senkrecht, 1 };
}

static Achse achse(int x, int y, Richtung r)
{
    bool senkrecht = (r == NACH_OBEN || r == NACH_UNTEN);
    int  vorzeichen = (r == NACH_LINKS || r == NACH_OBEN) ? -1 : 1;
    return Achse{ x, y, senkrecht, vorzeichen };
}

// Rechteck um die Mitte, u = halbe Länge, v = halbe Breite
static void koerper(lv_obj_t *f, const Achse &a, int u, int v)
{
    if (a.senkrecht)
        rechteck(f, a.x - v, a.y - u, 2 * v, 2 * u);
    else
        rechteck(f, a.x - u, a.y - v, 2 * u, 2 * v);
}

// Anschlussleitungen von +-20 bis zum Bauteil (+-innen)
static void anschluesse(lv_obj_t *f, const Achse &a, int innen)
{
    linie(f, { a(-20, 0), a(-innen, 0) });
    linie(f, { a(innen, 0), a(20, 0) });
}

// Name: waagrecht über dem Bauteil (mittig), senkrecht rechts daneben
static void name_setzen(lv_obj_t *f, const char *name, const Achse &a, int abstand)
{
    if (name == nullptr) return;

    lv_obj_t *label = beschriftung(f, name, a.x, a.y);
    if (a.senkrecht)
    {
        setze_pos(label, a.x + abstand + 3 + ver_x, a.y + ver_y);
        lv_obj_set_style_translate_y(label, lv_pct(-50), 0);
    }
    else
    {
        setze_pos(label, a.x + ver_x, a.y - abstand - 18 + ver_y);
        lv_obj_set_style_translate_x(label, lv_pct(-50), 0);
    }
}


void bt_widerstand(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 12);
    koerper(f, a, 12, 5);
    name_setzen(f, name, a, 6);
}

void bt_poti(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 12);
    koerper(f, a, 12, 5);
    // Schleifer von der anderen Seite (Anschluss bei v = 20)
    pfeil(f, a(0, 20), a(0, 6));
    name_setzen(f, name, a, 6);
}

void bt_ldr(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 12);
    koerper(f, a, 12, 5);
    // Zwei Lichtpfeile von schräg unten (bzw. links) auf den Körper
    pfeil(f, a(-10, 18), a(-4, 8), 1);
    pfeil(f, a(-2, 18), a(4, 8), 1);
    name_setzen(f, name, a, 6);
}

void bt_ntc(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 12);
    koerper(f, a, 12, 5);
    // Schräger Strich mit Knick (temperaturabhängig)
    linie(f, { a(-16, 9), a(-11, 9), a(11, -9) }, 1);
    name_setzen(f, name, a, 9);
}

void bt_kondensator(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 3);
    linie(f, { a(-3, -9), a(-3, 9) }, 3);
    linie(f, { a(3, -9), a(3, 9) }, 3);
    name_setzen(f, name, a, 10);
}

void bt_spule(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 16);
    Punkt start = a(-16, 0);
    boegen(f, start.x, start.y, 4, 4, senkrecht);
    name_setzen(f, name, a, 6);
}

void bt_diode(lv_obj_t *f, int x, int y, Richtung r, const char *name)
{
    Achse a = achse(x, y, r);
    anschluesse(f, a, 6);
    linie(f, { a(-6, -7), a(-6, 7), a(6, 0), a(-6, -7) });
    linie(f, { a(6, -7), a(6, 7) }, 3);
    name_setzen(f, name, achse(x, y, a.senkrecht), 8);
}

void bt_zdiode(lv_obj_t *f, int x, int y, Richtung r, const char *name)
{
    Achse a = achse(x, y, r);
    anschluesse(f, a, 6);
    linie(f, { a(-6, -7), a(-6, 7), a(6, 0), a(-6, -7) });
    linie(f, { a(3, -9), a(6, -7), a(6, 7), a(9, 9) }, 3);
    name_setzen(f, name, achse(x, y, a.senkrecht), 9);
}

void bt_led(lv_obj_t *f, int x, int y, Richtung r, const char *name)
{
    Achse a = achse(x, y, r);
    anschluesse(f, a, 6);
    linie(f, { a(-6, -7), a(-6, 7), a(6, 0), a(-6, -7) });
    linie(f, { a(6, -7), a(6, 7) }, 3);
    // Zwei Pfeile nach außen: Licht
    pfeil(f, a(0, 8), a(6, 16), 1);
    pfeil(f, a(6, 8), a(12, 16), 1);
    name_setzen(f, name, achse(x, y, a.senkrecht), 8);
}

void bt_batterie(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    // Langer Strich = Plus (oben bzw. links), kurzer dicker = Minus
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 3);
    linie(f, { a(-3, -10), a(-3, 10) }, 2);
    linie(f, { a(3, -5), a(3, 5) }, 4);
    name_setzen(f, name, a, 11);
}

void bt_lampe(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 9);
    kreis(f, x, y, 9);
    linie(f, { Punkt{ (int16_t)(x - 6), (int16_t)(y - 6) }, Punkt{ (int16_t)(x + 6), (int16_t)(y + 6) } });
    linie(f, { Punkt{ (int16_t)(x - 6), (int16_t)(y + 6) }, Punkt{ (int16_t)(x + 6), (int16_t)(y - 6) } });
    name_setzen(f, name, a, 10);
}

void bt_rund(lv_obj_t *f, int x, int y, bool senkrecht, const char *buchstabe)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 10);
    kreis(f, x, y, 10, buchstabe);
}

void bt_schalter(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    linie(f, { a(-20, 0), a(-9, 0) });
    linie(f, { a(-9, 0), a(9, -9) });
    linie(f, { a(9, 0), a(20, 0) });
    name_setzen(f, name, a, 11);
}

void bt_taster(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    linie(f, { a(-20, 0), a(-9, 0) });
    linie(f, { a(-9, 0), a(9, -9) });
    linie(f, { a(9, 0), a(20, 0) });
    gestrichelt(f, a(0, -5), a(0, -14), 1);
    linie(f, { a(-5, -14), a(5, -14) });
    name_setzen(f, name, a, 16);
}

void bt_relais(lv_obj_t *f, int x, int y, bool senkrecht, const char *name)
{
    Achse a = achse(x, y, senkrecht);
    anschluesse(f, a, 6);
    koerper(f, a, 6, 10);
    name_setzen(f, name, a, 11);
}

void bt_masse(lv_obj_t *f, int x, int y)
{
    linie(f, { Punkt{ (int16_t)x, (int16_t)y }, Punkt{ (int16_t)x, (int16_t)(y + 8) } });
    linie(f, { Punkt{ (int16_t)(x - 9), (int16_t)(y + 8) }, Punkt{ (int16_t)(x + 9), (int16_t)(y + 8) } });
    linie(f, { Punkt{ (int16_t)(x - 5), (int16_t)(y + 12) }, Punkt{ (int16_t)(x + 5), (int16_t)(y + 12) } });
    linie(f, { Punkt{ (int16_t)(x - 2), (int16_t)(y + 16) }, Punkt{ (int16_t)(x + 2), (int16_t)(y + 16) } });
}

void bt_npn(lv_obj_t *f, int x, int y, const char *name)
{
    auto P = [x, y](int dx, int dy) { return Punkt{ (int16_t)(x + dx), (int16_t)(y + dy) }; };

    linie(f, { P(-20, 0), P(-4, 0) });
    linie(f, { P(-4, -9), P(-4, 9) }, 3);
    linie(f, { P(-4, -4), P(10, -12), P(10, -20) });
    linie(f, { P(-4, 4), P(10, 12), P(10, 20) });
    linie(f, { P(3, 11), P(9, 11), P(6, 6) });   // Pfeil am Emitter
    if (name != nullptr)
    {
        beschriftung(f, name, x + 13, y - 9);
    }
}

void bt_pnp(lv_obj_t *f, int x, int y, const char *name)
{
    auto P = [x, y](int dx, int dy) { return Punkt{ (int16_t)(x + dx), (int16_t)(y + dy) }; };

    linie(f, { P(-20, 0), P(-4, 0) });
    linie(f, { P(-4, -9), P(-4, 9) }, 3);
    linie(f, { P(-4, -4), P(10, -12), P(10, -20) });
    linie(f, { P(-4, 4), P(10, 12), P(10, 20) });
    linie(f, { P(4, -12), P(-1, -7), P(5, -6) });   // Pfeil am Emitter, zeigt zur Basis
    if (name != nullptr)
    {
        beschriftung(f, name, x + 13, y - 9);
    }
}

void bt_mosfet(lv_obj_t *f, int x, int y, bool p_kanal, bool verarmung, const char *name)
{
    auto P = [x, y](int dx, int dy) { return Punkt{ (int16_t)(x + dx), (int16_t)(y + dy) }; };

    // Gate: Anschluss und Platte, getrennt vom Kanal (isoliert)
    linie(f, { P(-20, 0), P(-7, 0) });
    linie(f, { P(-7, -10), P(-7, 10) }, 2);

    // Kanal: gestrichelt = selbstsperrend, durchgehend = selbstleitend
    if (verarmung)
    {
        linie(f, { P(-2, -12), P(-2, 12) }, 3);
    }
    else
    {
        linie(f, { P(-2, -12), P(-2, -6) }, 3);
        linie(f, { P(-2, -3), P(-2, 3) }, 3);
        linie(f, { P(-2, 6), P(-2, 12) }, 3);
    }

    // Anschlüsse oben und unten
    linie(f, { P(-2, -9), P(10, -9), P(10, -20) });
    linie(f, { P(-2, 9), P(10, 9), P(10, 20) });

    // Substrat (Bulk) in der Mitte, verbunden mit Source
    int s = p_kanal ? -9 : 9;
    linie(f, { P(-2, 0), P(10, 0), P(10, s) });
    if (p_kanal)
        linie(f, { P(4, -4), P(9, 0), P(4, 4) });    // Pfeil vom Kanal weg
    else
        linie(f, { P(4, -4), P(-1, 0), P(4, 4) });   // Pfeil zum Kanal

    if (name != nullptr)
    {
        beschriftung(f, name, x + 14, y - 9);
    }
}

void bt_opv(lv_obj_t *f, int x, int y, bool minus_oben, const char *name)
{
    auto P = [x, y](int dx, int dy) { return Punkt{ (int16_t)(x + dx), (int16_t)(y + dy) }; };

    linie(f, { P(-20, -20), P(-20, 20), P(20, 0), P(-20, -20) });
    linie(f, { P(-30, -10), P(-20, -10) });
    linie(f, { P(-30, 10), P(-20, 10) });
    linie(f, { P(20, 0), P(30, 0) });

    // Kleine Zeichen "-" und "+" innen an den Eingängen
    int oben = minus_oben ? -10 : 10;
    linie(f, { P(-16, oben), P(-10, oben) }, 1);
    linie(f, { P(-16, -oben), P(-10, -oben) }, 1);
    linie(f, { P(-13, -oben - 3), P(-13, -oben + 3) }, 1);

    if (name != nullptr)
    {
        beschriftung(f, name, x + 4, y - 30);
    }
}


// ------------------------------------------------------------
// Oszilloskop
// ------------------------------------------------------------

void oszi_raster(lv_obj_t *f, int x, int y, int w, int h, int teile_x, int teile_y)
{
    constexpr uint32_t RASTER = 0x3A4A5A;
    constexpr uint32_t MITTE  = 0x5A6E82;

    for (int i = 1; i < teile_x; i++)
    {
        lv_point_precise_t *p = platz(2);
        if (p == nullptr) return;
        int xx = x + w * i / teile_x;
        setze(p[0], xx, y);
        setze(p[1], xx, y + h);
        lv_obj_t *l = linie_erstellen(f, p, 2, 1, 2 * i == teile_x ? MITTE : RASTER);
        lv_obj_set_style_line_dash_width(l, px(2), 0);
        lv_obj_set_style_line_dash_gap(l, px(2), 0);
    }
    for (int i = 1; i < teile_y; i++)
    {
        lv_point_precise_t *p = platz(2);
        if (p == nullptr) return;
        int yy = y + h * i / teile_y;
        setze(p[0], x, yy);
        setze(p[1], x + w, yy);
        lv_obj_t *l = linie_erstellen(f, p, 2, 1, 2 * i == teile_y ? MITTE : RASTER);
        lv_obj_set_style_line_dash_width(l, px(2), 0);
        lv_obj_set_style_line_dash_gap(l, px(2), 0);
    }

    // Rahmen
    lv_point_precise_t *p = platz(5);
    if (p == nullptr) return;
    setze(p[0], x, y);
    setze(p[1], x + w, y);
    setze(p[2], x + w, y + h);
    setze(p[3], x, y + h);
    setze(p[4], x, y);
    linie_erstellen(f, p, 5, 1, MITTE);
}

void kurve(lv_obj_t *f, int x, int y, int w, int h, float (*fn)(float t), int punkte, uint32_t farbe)
{
    lv_point_precise_t *p = platz(punkte);
    if (p == nullptr || punkte < 2) return;

    for (int i = 0; i < punkte; i++)
    {
        float t = (float)i / (punkte - 1);
        float wert = fn(t);
        if (wert > 1) wert = 1;
        if (wert < -1) wert = -1;
        setze(p[i], x + w * t, y + h / 2.0f - wert * h / 2.0f);
    }
    linie_erstellen(f, p, punkte, 2, farbe);
}
