// ============================================================
// ELEKTROTECHNIK: OSZILLOSKOP
//
// Untermenü mit zwei Bereichen:
//
//   +--------------------------------+
//   | <        OSZILLOSKOP           |
//   |   +------------------------+   |
//   |   |    GRUNDLAGEN (33)     |   |
//   |   +------------------------+   |
//   |   |  BAUTEILE MESSEN (25)  |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// GRUNDLAGEN: Bedienung, Einstellungen, Messwerte ablesen
// MESSEN:     Welche Bauteile und Signale man messen kann und wie
//
// Viele Karten zeigen einen Oszi-Bildschirm mit Raster und Kurve
// (oszi_raster und kurve in zeichnen.h). Die Fläche ist
// BILD_W x BILD_H = 280 x 110 Punkte groß.
// ============================================================

#include <math.h>
#include <stdio.h>
#include "screens.h"
#include "zeichnen.h"

static Punkt P(int x, int y) { return Punkt{ (int16_t)x, (int16_t)y }; }

static const float PI_F = 3.14159265f;


// ------------------------------------------------------------
// Bilder
// ------------------------------------------------------------

// INHALT-BILDER-ANFANG

// --- Hilfen für alle Bilder ----------------------------------

static const uint32_t GELB = 0xFFD166;   // Kanal 1
static const uint32_t BLAU = 0x4CC9F0;   // Kanal 2
static const uint32_t ROT  = 0xE53935;

// Großer Schirm: 10 x 8 DIV, ein DIV ist 20 x 13 Punkte.
// Rechts daneben (ab x = 208) ist Platz für 5 Zeilen Text.
static const int SX = 0, SY = 3, SW = 200, SH = 104;

// Kleiner Schirm rechts neben einem Schaltplan: 10 x 8 DIV,
// ein DIV ist 15 x 12 Punkte. Der Schaltplan nutzt x = 0..125.
static const int KX = 130, KY = 7, KW = 150, KH = 96;

// kurve() gibt t = 0..1 (10 DIV breit) und will -1..+1 (8 DIV hoch).
// Damit man in DIV rechnen kann:
static float div_x(float t) { return 10 * t; }     // t → DIV nach rechts
static float wert(float div) { return div / 4; }   // DIV nach oben → Wert

// Punkt auf dem großen Schirm (DIV ab links, DIV ab Mitte)
static int gx(float div) { return SX + (int)lroundf(div * SW / 10); }
static int gy(float div) { return SY + SH / 2 - (int)lroundf(div * SH / 8); }

static void schirm(lv_obj_t *f) { oszi_raster(f, SX, SY, SW, SH); }

static void spur(lv_obj_t *f, float (*fn)(float), uint32_t farbe = GELB, int punkte = 201)
{
    kurve(f, SX, SY, SW, SH, fn, punkte, farbe);
}

static void kschirm(lv_obj_t *f) { oszi_raster(f, KX, KY, KW, KH); }

static void kspur(lv_obj_t *f, float (*fn)(float), uint32_t farbe = GELB)
{
    kurve(f, KX, KY, KW, KH, fn, 151, farbe);
}

// Text rechts neben dem großen Schirm, Zeile 0..4
static void info(lv_obj_t *f, int zeile, const char *text, uint32_t farbe = 0xFFFFFF)
{
    beschriftung(f, text, 208, 4 + 20 * zeile, farbe);
}

// Zwei kleine Schirme nebeneinander (je 130 x 88), Text darunter
static void zwei_schirme(lv_obj_t *f, float (*links)(float), float (*rechts)(float),
                         const char *text_links, const char *text_rechts)
{
    oszi_raster(f, 0, 0, 130, 88);
    oszi_raster(f, 150, 0, 130, 88);
    kurve(f, 0, 0, 130, 88, links, 151, GELB);
    kurve(f, 150, 0, 130, 88, rechts, 151, GELB);
    beschriftung(f, text_links, 0, 92);
    beschriftung(f, text_rechts, 150, 92);
}

// Messpunkt im Schaltplan: Punkt (x, y), Name bei (tx, ty) und
// ein Pfeil von (ax, ay) zum Punkt
static void sonde(lv_obj_t *f, int x, int y, int tx, int ty, int ax, int ay,
                  const char *name, uint32_t farbe)
{
    punkt(f, x, y);
    beschriftung(f, name, tx, ty, farbe);
    pfeil(f, P(ax, ay), P(x, y), 1);
}

// Sinus mit Periode und Startpunkt in DIV
static float sinus(float d, float periode, float start = 0)
{
    return sinf(2 * PI_F * (d - start) / periode);
}

// Digitales Signal: "kanten" sind die Zeitpunkte (DIV), an denen
// der Pegel wechselt. lo/hi = Pegel in DIV. tau_auf/tau_ab runden
// die steigenden/fallenden Flanken ab (in DIV).
static float digital(float d, const float *kanten, int n, bool hoch, float lo, float hi,
                     float tau_auf = 0.02f, float tau_ab = 0.02f)
{
    float seit = -1;
    for (int i = 0; i < n && d >= kanten[i]; i++)
    {
        hoch = !hoch;
        seit = d - kanten[i];
    }
    float ziel = hoch ? hi : lo;
    if (seit < 0) return wert(ziel);
    float vorher = hoch ? lo : hi;
    float tau = hoch ? tau_auf : tau_ab;
    return wert(ziel + (vorher - ziel) * expf(-seit / tau));
}

// UART-Pegel (1 oder 0) eines Zeichens im Format 8N1
static int uart_bit(float d, float start, float bitzeit, int byte)
{
    if (d < start) return 1;
    int i = (int)((d - start) / bitzeit);
    if (i == 0) return 0;                          // Startbit
    if (i >= 1 && i <= 8) return (byte >> (i - 1)) & 1;  // LSB zuerst
    return 1;                                      // Stoppbit, Ruhe
}

// Pseudo-Zufall -0,5..+0,5 (für Rauschen), immer gleich für dasselbe t
static float zufall(float t)
{
    float s = sinf(t * 1234.567f) * 43758.547f;
    return s - floorf(s) - 0.5f;
}


// --- GRUNDLAGEN ------------------------------------------------

// Sinus: 3 DIV hoch, Periode 5 DIV
static float f_sinus(float t) { return wert(3 * sinus(div_x(t), 5)); }
// Sinus: 3 DIV hoch, Periode 4 DIV
static float f_sinus4(float t) { return wert(3 * sinus(div_x(t), 4)); }

static void b_was(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_sinus);
    info(f, 0, "↑ U (V)");
    info(f, 4, "→ t (s)");
}

// Blockbild eines digitalen Speicheroszis
static void b_digital(lv_obj_t *f)
{
    beschriftung(f, "Digitales Speicheroszi", 0, 0);
    beschriftung(f, "U", 2, 30);
    pfeil(f, P(0, 50), P(18, 50));
    rechteck(f, 18, 34, 58, 32);
    beschriftung(f, "Verst.", 22, 42);
    pfeil(f, P(76, 50), P(92, 50));
    rechteck(f, 92, 34, 52, 32);
    beschriftung(f, "ADC", 102, 42);
    pfeil(f, P(144, 50), P(160, 50));
    rechteck(f, 160, 34, 76, 32);
    beschriftung(f, "Speicher", 164, 42);
    pfeil(f, P(236, 50), P(248, 50));
    oszi_raster(f, 248, 36, 32, 28, 3, 2);
    kurve(f, 248, 36, 32, 28, f_sinus, 32);

    beschriftung(f, "anpassen", 0, 70);
    beschriftung(f, "abtasten", 86, 70);
    beschriftung(f, "merken", 172, 70);
    beschriftung(f, "zeigen", 232, 70);
    beschriftung(f, "Analog-Oszi: ohne ADC/Speicher", 0, 92, COLOR_HINT);
}

// Vorderseite mit den wichtigsten Knöpfen
static void knopf(lv_obj_t *f, int cx, const char *oben, int ox, const char *unten, int ux)
{
    beschriftung(f, oben, ox, 0);
    kreis(f, cx, 30, 10);
    linie(f, { P(cx, 30), P(cx + 5, 22) });
    beschriftung(f, unten, ux, 46);
}

static void b_bedienung(lv_obj_t *f)
{
    oszi_raster(f, 0, 0, 120, 80);
    kurve(f, 0, 0, 120, 80, f_sinus);
    rechteck(f, 0, 88, 52, 20, 1);
    beschriftung(f, "Auto", 10, 90);
    rechteck(f, 64, 88, 56, 20, 1);
    beschriftung(f, "Stop", 76, 90);

    knopf(f, 155, "VERT", 139, "V/DIV", 135);
    knopf(f, 205, "HOR", 193, "s/DIV", 185);
    knopf(f, 255, "TRIG", 239, "Level", 235);

    kreis(f, 150, 88, 7);
    kreis(f, 150, 88, 2);
    beschriftung(f, "CH1", 162, 80, GELB);
    kreis(f, 222, 88, 7);
    kreis(f, 222, 88, 2);
    beschriftung(f, "CH2", 234, 80, BLAU);
}

static void b_voltdiv(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_sinus);
    pfeil(f, P(gx(1.25f), gy(0)), P(gx(1.25f), gy(3) + 1));
    info(f, 0, "CH1", GELB);
    info(f, 1, "1 V/DIV");
}

static void b_timediv(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_sinus4);
    info(f, 0, "CH1", GELB);
    info(f, 1, "1 ms/DIV");
}

// Kosinus nach unten: Spitze bei 2,5 DIV, Tal bei 5 DIV
static float f_kosinus(float t) { return wert(-3 * cosf(2 * PI_F * div_x(t) / 5)); }

static void b_werte(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_kosinus);
    // Û: Mitte bis Spitze
    pfeil(f, P(gx(2.5f), gy(0)), P(gx(2.5f), gy(3) + 1));
    // Uss: Tal bis Höhe der Spitze
    gestrichelt(f, P(gx(2.5f), gy(3)), P(gx(5.3f), gy(3)), 1);
    pfeil(f, P(gx(5), gy(0)), P(gx(5), gy(3) + 1));
    pfeil(f, P(gx(5), gy(0)), P(gx(5), gy(-3) - 1));
    info(f, 0, "1 V/DIV");
    info(f, 1, "Û = 3 V");
    info(f, 2, "Uss = 6 V");
    info(f, 3, "Ueff =");
    info(f, 4, "2,12 V");
}

static void b_aufgabe_spannung(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_sinus4);
    info(f, 0, "CH1", GELB);
    info(f, 1, "2 V/DIV");
    info(f, 2, "DC");
}

// Sinus 2,5 DIV hoch, Periode 4 DIV
static float f_periode(float t) { return wert(2.5f * sinus(div_x(t), 4)); }

static void b_periode(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_periode);
    gestrichelt(f, P(gx(4), 8), P(gx(4), gy(0)), 1);
    gestrichelt(f, P(gx(8), 8), P(gx(8), gy(0)), 1);
    pfeil(f, P(gx(6), 10), P(gx(4) + 1, 10));
    pfeil(f, P(gx(6), 10), P(gx(8) - 1, 10));
    info(f, 0, "1 ms/DIV");
    info(f, 1, "T = 4 DIV");
}

// 4 Schwingungen auf 10 DIV
static float f_vier(float t) { return wert(3 * sinus(div_x(t), 2.5f)); }

static void b_aufgabe_frequenz(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_vier);
    info(f, 0, "CH1", GELB);
    info(f, 1, "50 µs/DIV");
}

// Kreuzt +1 DIV in der Mitte (5 DIV) steigend bzw. fallend
static float f_trig_auf(float t) { return wert(3 * sinus(div_x(t), 4, 4.78365f)); }
static float f_trig_ab(float t)  { return wert(3 * sinus(div_x(t), 4, 3.21635f)); }

static void trigger_bild(lv_obj_t *f, float (*fn)(float), const char *flanke)
{
    schirm(f);
    gestrichelt(f, P(SX, gy(1)), P(SX + SW, gy(1)), 1);
    spur(f, fn);
    punkt(f, gx(5), gy(1));
    info(f, 0, "Trigger:");
    info(f, 1, flanke);
    info(f, 2, "Level 1 V");
    info(f, 3, "1 V/DIV");
}

static void b_trigger(lv_obj_t *f)        { trigger_bild(f, f_trig_auf, "Flanke ↑"); }
static void b_trigger_flanke(lv_obj_t *f) { trigger_bild(f, f_trig_ab, "Flanke ?"); }

// Ein einzelner kurzer Puls
static const float K_EINMAL[] = { 5.0f, 5.5f };
static float f_einmal(float t) { return digital(div_x(t), K_EINMAL, 2, false, -2, 2); }

static void b_modus(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_einmal, GELB, 301);
    info(f, 0, "Single");
    info(f, 1, "STOP", ROT);
    info(f, 2, "Flanke ↑");
}

// 3 V Gleichspannung + 1 V Sinus: DC bei 2 V/DIV, AC bei 0,5 V/DIV
static float f_kopplung_dc(float t) { return wert((3 + sinus(div_x(t), 5)) / 2); }
static float f_kopplung_ac(float t) { return wert(sinus(div_x(t), 5) / 0.5f); }

static void b_kopplung(lv_obj_t *f)
{
    zwei_schirme(f, f_kopplung_dc, f_kopplung_ac, "DC 2 V/DIV", "AC 0,5 V/DIV");
}

// Tastkopf 10:1 als Spannungsteiler
static void b_tastkopf(lv_obj_t *f)
{
    beschriftung(f, "Spitze", 0, 4);
    punkt(f, 4, 48);
    linie(f, { P(4, 48), P(46, 48) });
    rechteck(f, 36, 26, 62, 52, 1);
    bt_widerstand(f, 66, 48, false, nullptr);
    beschriftung(f, "9 MΩ", 50, 56);
    beschriftung(f, "Tastkopf", 36, 82);

    linie(f, { P(86, 48), P(200, 48), P(200, 50) });
    beschriftung(f, "Kabel", 120, 28);

    rechteck(f, 170, 26, 108, 82, 1);
    beschriftung(f, "Oszi", 236, 30);
    bt_widerstand(f, 200, 70, true, nullptr);
    beschriftung(f, "1 MΩ", 212, 62);
    bt_masse(f, 200, 90);
}

// Rechteck mit falsch oder richtig abgeglichenem Tastkopf.
// k = 1: richtig, k > 1: überkompensiert, k < 1: unterkompensiert
static float abgleich(float t, float k)
{
    float p = fmodf(t, 0.5f);
    float s = (p < 0.25f) ? 1.0f : -1.0f;
    float x = (p < 0.25f) ? p : p - 0.25f;
    return 0.6f * s * (1 + 2 * (k - 1) * expf(-x / 0.03f));
}

static float f_richtig(float t) { return abgleich(t, 1.0f); }
static float f_ueber(float t)   { return abgleich(t, 1.25f); }
static float f_unter(float t)   { return abgleich(t, 0.75f); }

static void b_abgleich(lv_obj_t *f)
{
    oszi_raster(f, 0, 0, 86, 80, 4, 4);
    oszi_raster(f, 97, 0, 86, 80, 4, 4);
    oszi_raster(f, 194, 0, 86, 80, 4, 4);
    kurve(f, 0, 0, 86, 80, f_richtig, 151);
    kurve(f, 97, 0, 86, 80, f_ueber, 151);
    kurve(f, 194, 0, 86, 80, f_unter, 151);
    beschriftung(f, "richtig", 0, 86);
    beschriftung(f, "überkomp.", 97, 86);
    beschriftung(f, "unterkomp.", 194, 86);
}

// Unterkompensiert, 1 kHz bei 0,2 ms/DIV (Periode 5 DIV)
static float f_abgleich_aufgabe(float t)
{
    float d = div_x(t);
    float p = fmodf(d, 5);
    float s = (p < 2.5f) ? 1.0f : -1.0f;
    float x = (p < 2.5f) ? p : p - 2.5f;
    return wert(2 * s * (1 - 0.6f * expf(-x / 0.4f)));
}

static void b_abgleich_aufgabe(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_abgleich_aufgabe);
    info(f, 0, "CAL 1 kHz");
    info(f, 1, "0,2ms/DIV");
}

static void b_masse(lv_obj_t *f)
{
    rechteck(f, 0, 20, 92, 70, 1);
    beschriftung(f, "Schaltung", 4, 24);
    beschriftung(f, "Signal", 30, 42);
    beschriftung(f, "GND", 52, 62);

    linie(f, { P(92, 45), P(208, 45) });
    beschriftung(f, "Spitze", 116, 27);
    linie(f, { P(92, 80), P(208, 80) });
    beschriftung(f, "Masseklemme", 94, 84);
    punkt(f, 92, 45);
    punkt(f, 92, 80);

    rechteck(f, 208, 10, 68, 78, 1);
    beschriftung(f, "Oszi", 226, 14);
    beschriftung(f, "CH1", 214, 37, GELB);
    linie(f, { P(208, 80), P(240, 80), P(240, 88) });
    bt_masse(f, 240, 88);
    beschriftung(f, "PE", 254, 90);
}

static void b_gefahr(lv_obj_t *f)
{
    beschriftung(f, "L", 0, 14);
    beschriftung(f, "N", 0, 54);
    linie(f, { P(12, 22), P(180, 22) });
    linie(f, { P(12, 62), P(100, 62) });
    bt_lampe(f, 100, 42, true, nullptr);
    beschriftung(f, "230 V", 30, 34);
    punkt(f, 140, 22);
    beschriftung(f, "Klemme", 106, 0);

    rechteck(f, 180, 10, 96, 70, 1);
    beschriftung(f, "Oszi", 190, 50);
    linie(f, { P(180, 22), P(230, 22), P(230, 84) });
    bt_masse(f, 230, 84);
    beschriftung(f, "PE", 244, 84);
    beschriftung(f, "KURZSCHLUSS!", 0, 88, ROT);
}

// CH1 oben: Rechteck 0..5 V bei 2 V/DIV, CH2 unten: Sinus
static float f_kanal1(float t)
{
    float p = fmodf(div_x(t), 4);
    return wert(p < 2 ? 3.0f : 0.5f);
}
static float f_kanal2(float t) { return wert(-2 + 1.5f * sinus(div_x(t), 4)); }

static void b_kanaele(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_kanal1, GELB, 401);
    spur(f, f_kanal2, BLAU);
    info(f, 0, "CH1", GELB);
    info(f, 1, "2 V/DIV", GELB);
    info(f, 2, "CH2", BLAU);
    info(f, 3, "1 V/DIV", BLAU);
}

// CH2 läuft 1 DIV hinter CH1 her, Periode 4 DIV
static float f_phase1(float t) { return wert(3 * sinus(div_x(t), 4, 2)); }
static float f_phase2(float t) { return wert(2 * sinus(div_x(t), 4, 3)); }

static void b_phase(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_phase1);
    spur(f, f_phase2, BLAU);
    info(f, 0, "CH1", GELB);
    info(f, 1, "CH2", BLAU);
    info(f, 2, "1 ms/DIV");
}

// XY-Modus: Kreis (1:1, 90°) und liegende Acht (1:2)
static void b_xy(lv_obj_t *f)
{
    oszi_raster(f, 20, 0, 88, 88, 8, 8);
    oszi_raster(f, 172, 0, 88, 88, 8, 8);

    lv_point_precise_t ring[65];
    lv_point_precise_t acht[65];
    for (int i = 0; i < 65; i++)
    {
        float s = 2 * PI_F * i / 64;
        ring[i].x = (lv_value_precise_t)lroundf(64 + 36 * cosf(s));
        ring[i].y = (lv_value_precise_t)lroundf(44 - 36 * sinf(s));
        acht[i].x = (lv_value_precise_t)lroundf(216 + 36 * sinf(s));
        acht[i].y = (lv_value_precise_t)lroundf(44 - 36 * sinf(2 * s));
    }
    linie(f, ring, 65, 2);
    linie(f, acht, 65, 2);
    beschriftung(f, "1:1, 90°", 32, 92);
    beschriftung(f, "1:2", 204, 92);
}

static void b_cursor(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_sinus);
    gestrichelt(f, P(SX, gy(3)), P(SX + SW, gy(3)), 1);
    gestrichelt(f, P(SX, gy(-3)), P(SX + SW, gy(-3)), 1);
    info(f, 0, "1 V/DIV");
    info(f, 1, "Y1: +3 V");
    info(f, 2, "Y2: -3 V");
    info(f, 3, "ΔY: 6 V");
}

static void b_messungen(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_sinus);
    info(f, 0, "Vpp=6,0V");
    info(f, 1, "Vrms=2,1V");
    info(f, 2, "f=1,0kHz");
    info(f, 3, "1 V/DIV");
    info(f, 4, "0,2ms/DIV");
}

// FFT eines Rechtecks: f, 3f, 5f ... mit 1, 1/3, 1/5 ...
static void b_fft(lv_obj_t *f)
{
    oszi_raster(f, 0, 0, 200, 84, 10, 6);
    const char *namen[] = { "f", "3f", "5f", "7f", "9f" };
    for (int i = 0; i < 5; i++)
    {
        int x = 20 + 40 * i;
        int hoehe = (int)lroundf(78.0f / (2 * i + 1));
        linie(f, { P(x, 84), P(x, 84 - hoehe) }, 3);
        beschriftung(f, namen[i], x - (i == 0 ? 4 : 8), 88);
    }
    info(f, 0, "FFT");
    info(f, 1, "Rechteck");
}

// Aliasing: 9 Schwingungen, aber nur 11 Messpunkte
static float f_schnell(float t) { return wert(3 * sinf(2 * PI_F * 0.9f * div_x(t))); }
static float f_alias(float t)   { return wert(-3 * sinf(2 * PI_F * 0.1f * div_x(t))); }

static void b_abtastung(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_schnell, GELB, 401);
    spur(f, f_alias, BLAU);
    for (int k = 0; k <= 10; k++)
    {
        punkt(f, gx(k), gy(3 * sinf(2 * PI_F * 0.9f * k)));
    }
    info(f, 0, "Signal", GELB);
    info(f, 1, "• Punkte");
    info(f, 2, "Aliasing", BLAU);
}

// Rechteck: echt (scharf) und mit zu kleiner Bandbreite (rund)
static float rechteck_rund(float t, float tau)
{
    float d = div_x(t);
    float p = fmodf(d + 1, 5);
    float s = (p < 2.5f) ? 1.0f : -1.0f;
    float x = (p < 2.5f) ? p : p - 2.5f;
    if (tau <= 0) return wert(2 * s);
    return wert(2 * s * (1 - 2 * expf(-x / tau)));
}
static float f_echt(float t)      { return rechteck_rund(t, 0); }
static float f_angezeigt(float t) { return rechteck_rund(t, 0.5f); }

static void b_bandbreite(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_echt, BLAU, 401);
    spur(f, f_angezeigt);
    info(f, 0, "echt", BLAU);
    info(f, 1, "angezeigt", GELB);
}

// Sinus mit Rauschen, links ohne, rechts mit Mittelwert über 16
static float f_rauschen(float t)  { return wert(2 * sinus(div_x(t), 5) + 1.2f * zufall(t)); }
static float f_gemittelt(float t) { return wert(2 * sinus(div_x(t), 5) + 0.3f * zufall(t)); }

static void b_rauschen(lv_obj_t *f)
{
    zwei_schirme(f, f_rauschen, f_gemittelt, "normal", "Mittelwert 16");
}

// Rechteck 0..5 V bei 2 V/DIV, Nulllinie 2 DIV unter der Mitte
static const float K_TASTGRAD[] = { 1, 3, 6, 8 };
static float f_tastgrad(float t) { return digital(div_x(t), K_TASTGRAD, 4, false, -2, 0.5f); }

static void b_tastgrad(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_tastgrad, GELB, 401);
    info(f, 0, "CH1", GELB);
    info(f, 1, "2 V/DIV");
    info(f, 2, "0,2ms/DIV");
}

// Flanke von -3 auf +3 DIV: 10 % bei 3 DIV, 90 % bei 5 DIV
static float f_anstieg(float t)
{
    float d = div_x(t);
    if (d < 2.904f) return wert(-3);
    return wert(-3 + 6 * (1 - expf(-(d - 2.904f) / 0.9102f)));
}

static void b_anstieg(lv_obj_t *f)
{
    schirm(f);
    gestrichelt(f, P(SX, gy(2.4f)), P(SX + SW, gy(2.4f)), 1);
    gestrichelt(f, P(SX, gy(-2.4f)), P(SX + SW, gy(-2.4f)), 1);
    gestrichelt(f, P(gx(3), gy(2.4f)), P(gx(3), gy(-2.4f)), 1);
    gestrichelt(f, P(gx(5), gy(2.4f)), P(gx(5), gy(-2.4f)), 1);
    spur(f, f_anstieg);
    beschriftung(f, "90 %", 2, 6);
    beschriftung(f, "10 %", 2, 68);
    info(f, 0, "5 ns/DIV");
    info(f, 1, "tr = ?");
}

// UART: Zeichen 'A' (0x41), mit dekodiertem Wert darunter
static float f_uart_a(float t) { return wert(uart_bit(div_x(t), 1, 0.8f, 0x41) ? 3.3f : 0.0f); }

static void b_protokoll(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_uart_a, GELB, 401);
    rechteck(f, gx(1), 70, gx(9) - gx(1), 20, 1);
    beschriftung(f, "0x41 'A'", 70, 72, BLAU);
    info(f, 0, "UART");
    info(f, 1, "8N1");
}

// Ohne Trigger: Kurven an verschiedenen Stellen übereinander
static float f_lauf1(float t) { return wert(3 * sinus(div_x(t), 4, 0)); }
static float f_lauf2(float t) { return wert(3 * sinus(div_x(t), 4, 1.1f)); }
static float f_lauf3(float t) { return wert(3 * sinus(div_x(t), 4, 2.3f)); }

static void b_fehler(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_lauf1);
    spur(f, f_lauf2);
    spur(f, f_lauf3);
    info(f, 0, "Trigger");
    info(f, 1, "falsch:");
    info(f, 2, "Bild läuft");
}

// Warndreieck
static void b_sicherheit(lv_obj_t *f)
{
    linie(f, { P(140, 4), P(186, 82), P(94, 82), P(140, 4) }, 3);
    linie(f, { P(140, 30), P(140, 60) }, 5);
    linie(f, { P(140, 70), P(140, 73) }, 5);
    beschriftung(f, "Erst denken, dann messen", 44, 90);
}


// --- MESSEN ----------------------------------------------------

// Netzteil: DC 5 V bei 2 V/DIV, AC: Sägezahn 100 mVss bei 50 mV/DIV
static float f_netz_dc(float t) { return wert(2.5f); }
static float f_netz_ac(float t)
{
    float p = fmodf(div_x(t) / 5 + 0.3f, 1.0f);
    if (p < 0.2f) return wert(-1 + (1 - cosf(PI_F * p / 0.2f)));
    return wert(1 - 2 * (p - 0.2f) / 0.8f);
}

static void b_netzteil(lv_obj_t *f)
{
    zwei_schirme(f, f_netz_dc, f_netz_ac, "DC 2 V/DIV", "AC 50 mV/DIV");
}

// Funktionsgenerator mit 50 Ω Innenwiderstand
static float f_generator(float t) { return wert(2 * sinus(div_x(t), 5)); }

static void b_generator(lv_obj_t *f)
{
    bt_rund(f, 30, 55, true, "G");
    linie(f, { P(30, 35), P(30, 24), P(40, 24) });
    bt_widerstand(f, 60, 24, false, "50 Ω");
    linie(f, { P(80, 24), P(100, 24) });
    linie(f, { P(30, 75), P(30, 84) });
    bt_masse(f, 30, 84);
    sonde(f, 100, 24, 96, 40, 106, 40, "CH1", GELB);

    kschirm(f);
    kspur(f, f_generator);
}

// PWM 5 V, 1 kHz, 60 % bei 2 V/DIV und 0,2 ms/DIV
static const float K_PWM[] = { 0.5f, 3.5f, 5.5f, 8.5f };
static float f_pwm(float t) { return digital(div_x(t), K_PWM, 4, false, -1.5f, 1); }

static void b_pwm(lv_obj_t *f)
{
    rechteck(f, 0, 20, 50, 60);
    beschriftung(f, "µC", 14, 40);
    linie(f, { P(50, 40), P(100, 40) });
    beschriftung(f, "PWM", 52, 22);
    linie(f, { P(50, 70), P(80, 70) });
    beschriftung(f, "GND", 54, 52);
    bt_masse(f, 80, 70);
    sonde(f, 100, 40, 100, 14, 108, 30, "CH1", GELB);

    kschirm(f);
    kspur(f, f_pwm);
}

// Generator links, Bauteil oben (x 35..75), Bauteil rechts
// (senkrecht bei x = 105). CH1 am Generator, CH2 am Ausgang.
static void reihe_aufbau(lv_obj_t *f)
{
    bt_rund(f, 15, 55, true, "G");
    linie(f, { P(15, 35), P(15, 24), P(35, 24) });
    linie(f, { P(75, 24), P(105, 24), P(105, 35) });
    linie(f, { P(105, 75), P(105, 88), P(15, 88), P(15, 75) });
    bt_masse(f, 60, 88);
    sonde(f, 15, 24, 0, 0, 10, 16, "CH1", GELB);
    sonde(f, 105, 24, 96, 0, 110, 16, "CH2", BLAU);
    kschirm(f);
}

// Einweggleichrichter: Û = 3 V bei 1 V/DIV, Diode 0,7 V
static float f_ew_ein(float t) { return wert(3 * sinus(div_x(t), 5)); }
static float f_ew_aus(float t)
{
    float u = 3 * sinus(div_x(t), 5) - 0.7f;
    return wert(u > 0 ? u : 0);
}

static void b_einweg(lv_obj_t *f)
{
    reihe_aufbau(f);
    bt_diode(f, 55, 24, NACH_RECHTS, nullptr);
    bt_widerstand(f, 105, 55, true, "R");
    kspur(f, f_ew_ein);
    kspur(f, f_ew_aus, BLAU);
}

// Brückengleichrichter: Û = 10 V, 2 V/DIV, Nulllinie 3 DIV unter
// der Mitte, 5 ms/DIV (eine Halbwelle = 10 ms = 2 DIV)
static float gleichgerichtet(float d)
{
    float u = 10 * fabsf(sinf(PI_F * d / 2)) - 1.4f;
    return u > 0 ? u : 0;
}
static float f_bruecke_ohne(float t) { return wert(-3 + gleichgerichtet(div_x(t)) / 2); }
static float f_bruecke_mit(float t)
{
    float d = div_x(t);
    float spitze = 2 * floorf((d - 1) / 2) + 1;   // letzte Spitze
    float elko = 8.6f - 0.75f * (d - spitze);    // Entladung
    float u = gleichgerichtet(d);
    return wert(-3 + (u > elko ? u : elko) / 2);
}

static void b_bruecke(lv_obj_t *f)
{
    zwei_schirme(f, f_bruecke_ohne, f_bruecke_mit, "ohne Elko", "mit Elko");
}

// Rechteck 0..5 V an CH1 (2 V/DIV, Null bei +0,5 DIV), hoch von 1 bis 6
static const float K_RECHTECK[] = { 1, 6 };
static float f_rechteck_ein(float t) { return digital(div_x(t), K_RECHTECK, 2, false, 0.5f, 3); }

// RC: Spannung am Kondensator, τ = 1 DIV (2 V/DIV, Null bei -3,5 DIV)
static float f_rc(float t)
{
    float d = div_x(t);
    float u = 0;
    if (d >= 1 && d < 6) u = 5 * (1 - expf(-(d - 1)));
    if (d >= 6) u = 5 * (1 - expf(-5.0f)) * expf(-(d - 6));
    return wert(-3.5f + u / 2);
}

static void b_rc(lv_obj_t *f)
{
    reihe_aufbau(f);
    bt_widerstand(f, 55, 24, false, "R");
    bt_kondensator(f, 105, 55, true, "C");
    kspur(f, f_rechteck_ein);
    kspur(f, f_rc, BLAU);
}

// Ladekurve: 5 V, τ = 2 DIV, 1 V/DIV, Nulllinie ganz unten
static float f_tau(float t) { return wert(-4 + 5 * (1 - expf(-div_x(t) / 2))); }

static void b_tau(lv_obj_t *f)
{
    schirm(f);
    gestrichelt(f, P(SX, gy(-0.84f)), P(gx(2), gy(-0.84f)), 1);
    gestrichelt(f, P(gx(2), gy(-0.84f)), P(gx(2), SY + SH), 1);
    spur(f, f_tau);
    beschriftung(f, "63 %", 4, 48);
    info(f, 0, "1 V/DIV");
    info(f, 1, "1 ms/DIV");
    info(f, 2, "R = 10 kΩ");
    info(f, 3, "U0 = 5 V");
}

// RL: Spannung an der Spule (5 V/DIV, Null bei -2,5 DIV), τ = 0,8 DIV
static float f_rl(float t)
{
    float d = div_x(t);
    float u = 0;
    if (d >= 1 && d < 6) u = 5 * expf(-(d - 1) / 0.8f);
    if (d >= 6) u = -5 * expf(-(d - 6) / 0.8f);
    return wert(-2.5f + u / 5);
}

static void b_rl(lv_obj_t *f)
{
    reihe_aufbau(f);
    bt_widerstand(f, 55, 24, false, "R");
    bt_spule(f, 105, 55, true, "L");
    kspur(f, f_rechteck_ein);
    kspur(f, f_rl, BLAU);
}

// Gedämpfte Schwingung nach einer Flanke, Periode 4 DIV
static float f_schwingkreis(float t)
{
    float x = div_x(t) - 1;
    if (x < 0) return 0;
    return wert(3 * expf(-x / 3) * sinf(2 * PI_F * x / 4));
}

static void b_schwingkreis(lv_obj_t *f)
{
    bt_rund(f, 12, 55, true, "G");
    linie(f, { P(12, 35), P(12, 24), P(25, 24) });
    bt_widerstand(f, 45, 24, false, "10 kΩ");
    linie(f, { P(65, 24), P(104, 24), P(104, 35) });
    linie(f, { P(68, 24), P(68, 35) });
    bt_spule(f, 68, 55, true, "L");
    bt_kondensator(f, 104, 55, true, "C");
    linie(f, { P(12, 75), P(12, 88), P(104, 88), P(104, 75) });
    linie(f, { P(68, 75), P(68, 88) });
    punkt(f, 68, 24);
    punkt(f, 68, 88);
    bt_masse(f, 40, 88);
    sonde(f, 104, 24, 92, 0, 106, 16, "CH1", GELB);

    kschirm(f);
    kspur(f, f_schwingkreis);
}

// Takt 10 MHz: Periode 5 DIV bei 20 ns/DIV, 3,3 V bei 1 V/DIV
static const float K_QUARZ[] = { 0.5f, 3, 5.5f, 8 };
static float f_quarz(float t) { return digital(div_x(t), K_QUARZ, 4, false, -2, 1.3f, 0.25f, 0.25f); }

static void b_quarz(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_quarz);
    info(f, 0, "1 V/DIV");
    info(f, 1, "20 ns/DIV");
    info(f, 2, "10:1");
}

// Schalter mit NPN oder MOSFET: Eingang links, Last oben
static void schalter_aufbau(lv_obj_t *f, bool mosfet, const char *spannung)
{
    linie(f, { P(4, 66), P(15, 66) });
    beschriftung(f, mosfet ? "IN" : "GPIO", 0, 74);
    bt_widerstand(f, 35, 66, false, mosfet ? "Rg" : "Rb");
    linie(f, { P(55, 66), P(60, 66) });
    if (mosfet) bt_mosfet(f, 80, 66, false, false, nullptr);
    else        bt_npn(f, 80, 66, nullptr);
    bt_masse(f, 90, 86);
    bt_widerstand(f, 90, 26, true, "R");
    linie(f, { P(82, 6), P(98, 6) });
    beschriftung(f, spannung, 44, 0);
    kschirm(f);
}

// Transistor: CH1 Eingang, CH2 Kollektor (umgedreht, verzögert)
static const float K_TR_EIN[] = { 2, 6 };
static const float K_TR_AUS[] = { 2.1f, 6.8f };
static float f_tr_ein(float t) { return digital(div_x(t), K_TR_EIN, 2, false, 0.5f, 3); }
static float f_tr_aus(float t) { return digital(div_x(t), K_TR_AUS, 2, true, -3.4f, -1, 0.3f, 0.05f); }

static void b_transistor(lv_obj_t *f)
{
    schalter_aufbau(f, false, "+5V");
    sonde(f, 8, 66, 0, 24, 10, 40, "CH1", GELB);
    sonde(f, 90, 46, 98, 52, 98, 58, "CH2", BLAU);
    kspur(f, f_tr_ein);
    kspur(f, f_tr_aus, BLAU);
}

// MOSFET: Gate (2 V/DIV, Null bei -4) mit Miller-Plateau bei 4,5 V,
// Drain (5 V/DIV, Null bei +1,5) fällt während des Plateaus
static float f_gate(float t)
{
    float d = div_x(t);
    const float d1 = 1.478f, d2 = 4.478f;
    float u;
    if (d < 1)       u = 0;
    else if (d < d1) u = 10 * (1 - expf(-(d - 1) / 0.8f));
    else if (d < d2) u = 4.5f;
    else             u = 10 - 5.5f * expf(-(d - d2) / 0.8f);
    return wert(-4 + u / 2);
}
static float f_drain(float t)
{
    float d = div_x(t);
    const float d1 = 1.478f, d2 = 4.478f;
    float u;
    if (d < d1)      u = 12;
    else if (d < d2) u = 12 - 11.8f * (d - d1) / (d2 - d1);
    else             u = 0.2f;
    return wert(1.5f + u / 5);
}

static void b_mosfet(lv_obj_t *f)
{
    schalter_aufbau(f, true, "+12V");
    sonde(f, 58, 66, 44, 80, 54, 80, "CH1", GELB);
    sonde(f, 90, 46, 98, 52, 98, 58, "CH2", BLAU);
    kspur(f, f_gate);
    kspur(f, f_drain, BLAU);
}

// Relais am Transistor, mit oder ohne Freilaufdiode
static void relais_aufbau(lv_obj_t *f, bool diode)
{
    linie(f, { P(4, 66), P(15, 66) });
    beschriftung(f, "GPIO", 0, 74);
    bt_widerstand(f, 35, 66, false, "Rb");
    linie(f, { P(55, 66), P(60, 66) });
    bt_npn(f, 80, 66, nullptr);
    bt_masse(f, 90, 86);
    bt_relais(f, 90, 26, true, nullptr);
    beschriftung(f, "+12V", 22, 0);
    if (diode)
    {
        linie(f, { P(66, 4), P(115, 4), P(115, 6) });
        bt_diode(f, 115, 26, NACH_OBEN, nullptr);
        linie(f, { P(90, 46), P(115, 46) });
        punkt(f, 90, 4);
    }
    else
    {
        linie(f, { P(66, 4), P(90, 4) });
    }
    linie(f, { P(90, 4), P(90, 6) });
    sonde(f, 90, 46, 98, 54, 98, 60, "CH1", GELB);
    kschirm(f);
}

// Ohne Diode: 20 V/DIV, Null bei -3 DIV, Spitze bis ca. 80 V
static float f_relais_ohne(float t)
{
    float x = div_x(t) - 3;
    float u;
    if (x < 0)          u = 0.1f;
    else if (x < 0.15f) u = 80;
    else                u = 12 + 68 * expf(-(x - 0.15f) / 0.1f);
    return wert(-3 + u / 20);
}

// Mit Diode: 5 V/DIV, Null bei -3 DIV, nur bis 12,7 V
static float f_relais_mit(float t)
{
    float x = div_x(t) - 3;
    float u;
    if (x < 0)      u = 0.1f;
    else if (x < 2) u = 12.7f;
    else            u = 12 + 0.7f * expf(-(x - 2) / 0.2f);
    return wert(-3 + u / 5);
}

static void b_relais_ohne(lv_obj_t *f)
{
    relais_aufbau(f, false);
    kspur(f, f_relais_ohne);
}

static void b_relais_mit(lv_obj_t *f)
{
    relais_aufbau(f, true);
    kspur(f, f_relais_mit);
}

// Z-Diode 5,1 V: Sinus Û = 7 V bei 2 V/DIV wird begrenzt
static float f_z_ein(float t) { return wert(3.5f * sinus(div_x(t), 5)); }
static float f_z_aus(float t)
{
    float u = 7 * sinus(div_x(t), 5);
    if (u > 5.1f)  u = 5.1f;
    if (u < -0.7f) u = -0.7f;
    return wert(u / 2);
}

static void b_zdiode(lv_obj_t *f)
{
    reihe_aufbau(f);
    bt_widerstand(f, 55, 24, false, "R");
    bt_zdiode(f, 105, 55, NACH_OBEN, nullptr);
    kspur(f, f_z_ein);
    kspur(f, f_z_aus, BLAU);
}

// Motorstrom über Shunt: 50 mV/DIV, Null bei -3 DIV
static float f_shunt(float t)
{
    float d = div_x(t);
    if (d < 1) return wert(-3);
    return wert(-3 + 1 + 2 * expf(-(d - 1) / 1.2f) + 0.08f * sinf(2 * PI_F * 3 * d));
}

static void b_shunt(lv_obj_t *f)
{
    linie(f, { P(50, 4), P(70, 4) });
    linie(f, { P(60, 4), P(60, 6) });
    beschriftung(f, "+12V", 74, 0);
    bt_rund(f, 60, 26, true, "M");
    linie(f, { P(60, 46), P(60, 50) });
    bt_widerstand(f, 60, 70, true, "0,1 Ω");
    bt_masse(f, 60, 90);
    sonde(f, 60, 48, 0, 40, 32, 48, "CH1", GELB);

    kschirm(f);
    kspur(f, f_shunt);
}

// LED an PWM, Tastgrad 25 %: CH1 GPIO 5 V, CH2 LED 2 V (2 V/DIV)
static const float K_LED[] = { 0.5f, 1.5f, 4.5f, 5.5f, 8.5f, 9.5f };
static float f_led_gpio(float t)  { return digital(div_x(t), K_LED, 6, false, 0.5f, 3); }
static float f_led_anode(float t) { return digital(div_x(t), K_LED, 6, false, -3.5f, -2.5f); }

static void b_led(lv_obj_t *f)
{
    linie(f, { P(4, 30), P(20, 30) });
    beschriftung(f, "GPIO", 0, 36);
    bt_widerstand(f, 40, 30, false, "Rv");
    linie(f, { P(60, 30), P(90, 30), P(90, 35) });
    bt_led(f, 90, 55, NACH_UNTEN, nullptr);
    linie(f, { P(90, 75), P(90, 80) });
    bt_masse(f, 90, 80);
    sonde(f, 8, 30, 0, 6, 12, 22, "CH1", GELB);
    sonde(f, 90, 30, 94, 8, 100, 24, "CH2", BLAU);

    kschirm(f);
    kspur(f, f_led_gpio);
    kspur(f, f_led_anode, BLAU);
}

// Sprache: Gemisch aus Tönen, lauter und leiser
static float f_audio(float t)
{
    float d = div_x(t);
    float a = (d - 3) / 1.2f;
    float b = (d - 7) / 1.0f;
    float huelle = expf(-a * a) + 0.7f * expf(-b * b);
    float ton = 0.6f * sinf(2 * PI_F * 23 * t) + 0.3f * sinf(2 * PI_F * 41 * t + 1)
              + 0.25f * sinf(2 * PI_F * 67 * t + 2);
    return wert(3 * huelle * ton);
}

static void b_audio(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_audio, GELB, 401);
    info(f, 0, "AC");
    info(f, 1, "0,2 V/DIV");
    info(f, 2, "5 ms/DIV");
}

// Taster prellt beim Drücken (2 V/DIV, 0,5 ms/DIV)
static const float K_PRELLEN[] = { 2.0f, 2.3f, 2.7f, 2.9f, 3.6f, 3.75f, 4.6f, 4.7f, 5.0f };
static float f_prellen(float t)
{
    return digital(div_x(t), K_PRELLEN, ANZAHL_VON(K_PRELLEN), true, -2, 0.5f, 0.04f, 0.01f);
}

// Pull-up-Widerstand (oder LDR) oben, Bauteil unten, CH1 in der Mitte
static void teiler_aufbau(lv_obj_t *f)
{
    beschriftung(f, "+5V", 0, 0);
    linie(f, { P(36, 6), P(50, 6) });
    linie(f, { P(50, 46), P(50, 50) });
    bt_masse(f, 50, 90);
    sonde(f, 50, 48, 84, 40, 82, 48, "CH1", GELB);
    kschirm(f);
}

static void b_prellen(lv_obj_t *f)
{
    teiler_aufbau(f);
    bt_widerstand(f, 50, 26, true, "10 kΩ");
    bt_taster(f, 50, 70, true, nullptr);
    kspur(f, f_prellen);
}

// 555: Ausgang (2 V/DIV, Null +0,5) und Kondensator (1 V/DIV, Null -4)
// high 4 DIV (laden), low 2 DIV (entladen), 5 V Versorgung
static float f_555_aus(float t)
{
    float d = div_x(t);
    bool hoch = (d >= 1 && d < 5) || d >= 7;
    return wert(hoch ? 3.0f : 0.5f);
}
static float f_555_c(float t)
{
    float d = div_x(t);
    const float tau_laden = 5.771f, tau_entladen = 2.885f;
    float u;
    if (d < 1)      u = 5 * 2.0f / 3 * expf(-(d + 1) / tau_entladen);
    else if (d < 5) u = 5 * (1 - 2.0f / 3 * expf(-(d - 1) / tau_laden));
    else if (d < 7) u = 5 * 2.0f / 3 * expf(-(d - 5) / tau_entladen);
    else            u = 5 * (1 - 2.0f / 3 * expf(-(d - 7) / tau_laden));
    return wert(-4 + u);
}

static void b_555(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_555_aus, GELB, 401);
    spur(f, f_555_c, BLAU);
    info(f, 0, "CH1 Pin 3", GELB);
    info(f, 1, "CH2 Pin 6", BLAU);
    info(f, 2, "0,5ms/DIV");
}

// UART 115200 Baud, Zeichen 'K' (0x4B): Bit = 0,868 DIV bei 10 µs/DIV
static float f_uart_k(float t) { return wert(uart_bit(div_x(t), 0.6f, 0.868f, 0x4B) ? 1.3f : -2.0f); }

static void uart_bild(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_uart_k, GELB, 401);
    info(f, 0, "1 V/DIV");
    info(f, 1, "10 µs/DIV");
    info(f, 2, "TX");
}

static void b_uart(lv_obj_t *f)
{
    uart_bild(f);
    beschriftung(f, "Start", gx(0.6f) - 4, 6);
    beschriftung(f, "Stop", gx(0.6f + 9 * 0.868f) - 4, 6);
}

static void b_uart_aufgabe(lv_obj_t *f) { uart_bild(f); }

// I2C: Start, Adresse 0x3C, Schreiben, ACK, Stopp
static const float K_SCL[] = { 0.8f, 1.25f, 1.7f, 2.15f, 2.6f, 3.05f, 3.5f, 3.95f, 4.4f, 4.85f,
                               5.3f, 5.75f, 6.2f, 6.65f, 7.1f, 7.55f, 8.0f, 8.45f, 8.9f, 9.35f };
static const float K_SDA[] = { 0.5f, 1.925f, 5.525f, 9.65f };
static float f_scl(float t) { return digital(div_x(t), K_SCL, ANZAHL_VON(K_SCL), true, 1, 2.65f, 0.06f, 0.01f); }
static float f_sda(float t) { return digital(div_x(t), K_SDA, ANZAHL_VON(K_SDA), true, -3, -1.35f, 0.06f, 0.01f); }

static void b_i2c(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_scl, GELB, 401);
    spur(f, f_sda, BLAU, 401);
    beschriftung(f, "S", gx(0.5f) - 4, 50);
    beschriftung(f, "P", gx(9.65f) - 4, 50);
    info(f, 0, "CH1 SCL", GELB);
    info(f, 1, "CH2 SDA", BLAU);
    info(f, 2, "2 V/DIV");
}

// Spannungsregler: Eingang 12 V (5 V/DIV, Null in der Mitte),
// Ausgang 5 V (2 V/DIV, Null bei -3,5 DIV), Dropout 2 V
static float regler_ein(float d)
{
    if (d < 1) return 0;
    return 12 * (1 - expf(-(d - 1)));
}
static float f_regler_ein(float t) { return wert(regler_ein(div_x(t)) / 5); }
static float f_regler_aus(float t)
{
    float u = regler_ein(div_x(t)) - 2;
    if (u < 0) u = 0;
    if (u > 5) u = 5;
    return wert(-3.5f + u / 2);
}

static void b_regler(lv_obj_t *f)
{
    schirm(f);
    spur(f, f_regler_ein);
    spur(f, f_regler_aus, BLAU);
    info(f, 0, "IN", GELB);
    info(f, 1, "OUT", BLAU);
    info(f, 2, "2 ms/DIV");
    info(f, 3, "Single");
}

// LDR-Teiler: hell 3,5 V, Hand darüber 1 V (1 V/DIV, Null bei -3)
static const float K_LDR[] = { 3, 6.5f };
static float f_ldr(float t)
{
    float d = div_x(t);
    float u = digital(d, K_LDR, 2, true, 1, 3.5f, 0.1f, 0.25f) * 4;
    return wert(-3 + u + 0.1f * zufall(t));
}

static void b_ldr(lv_obj_t *f)
{
    teiler_aufbau(f);
    bt_ldr(f, 50, 26, true, nullptr);
    bt_widerstand(f, 50, 70, true, "10 kΩ");
    kspur(f, f_ldr);
}
// INHALT-BILDER-ENDE


// ------------------------------------------------------------
// Inhalte
// ------------------------------------------------------------

// Titel, Bild, Code, Text, Lösung
static const Thema GRUNDLAGEN[] =
{
// INHALT-GRUNDLAGEN-ANFANG
    {
        "Was zeigt ein Oszi?", b_was, nullptr,
        "Ein Oszilloskop (kurz Oszi) zeichnet eine Spannung über der Zeit. "
        "Nach rechts läuft die Zeit, nach oben geht die Spannung.\n"
        "Ein Multimeter zeigt nur eine Zahl. Das Oszi zeigt dir die Form "
        "des Signals: Höhe, Frequenz, Flanken und Störungen.",
        nullptr
    },
    {
        "Analog und digital", b_digital, nullptr,
        "Analog-Oszi: Ein Elektronenstrahl in einer Bildröhre wird direkt "
        "vom Signal abgelenkt. Das Bild bleibt nur, solange sich das Signal "
        "wiederholt.\n"
        "Digitales Speicheroszi (DSO): Ein Verstärker passt das Signal an, "
        "ein ADC (Analog-Digital-Wandler) misst viele Punkte, sie kommen in "
        "einen Speicher und werden angezeigt. So kann man auch einmalige "
        "Vorgänge festhalten, ausmessen und speichern. Heute sind fast alle "
        "Oszis digital.",
        nullptr
    },
    {
        "Bedienelemente", b_bedienung, nullptr,
        "VERTICAL: V/DIV (Höhe) und Position für jeden Kanal.\n"
        "HORIZONTAL: s/DIV (Zeit pro Kästchen) und Position.\n"
        "TRIGGER: Level (Schwelle), Flanke und Modus.\n"
        "Eingänge: BNC-Buchsen CH1, CH2 ... für die Tastköpfe.\n"
        "Auto stellt alles automatisch ein (guter Start). Run/Stop hält das "
        "Bild an.",
        nullptr
    },
    {
        "Volt/DIV", b_voltdiv, nullptr,
        "Volt/DIV sagt, wie viele Volt ein Kästchen (DIV) nach oben ist. "
        "Der Schirm ist 8 DIV hoch.\n"
        "Im Bild: 1 V/DIV, die Spitze liegt 3 DIV über der Mitte (Pfeil), "
        "also 3 V.\n"
        "Stell V/DIV so ein, dass die Kurve groß ist, aber nicht oben oder "
        "unten abgeschnitten wird.\n"
        "Frage: Wie viele DIV hoch wäre die Spitze bei 0,5 V/DIV? Und bei "
        "2 V/DIV?",
        "3 V / 0,5 V/DIV = 6 DIV (die Kurve wird größer).\n"
        "3 V / 2 V/DIV = 1,5 DIV (die Kurve wird kleiner)."
    },
    {
        "Time/DIV", b_timediv, nullptr,
        "Time/DIV (oder s/DIV) sagt, wie viel Zeit ein Kästchen nach rechts "
        "ist. Der Schirm ist 10 DIV breit.\n"
        "Im Bild: 1 ms/DIV, der ganze Schirm zeigt also 10 ms.\n"
        "Größerer Wert: mehr Zeit sichtbar, die Kurve wird zusammengeschoben. "
        "Kleinerer Wert: die Kurve wird auseinandergezogen.\n"
        "Frage: Wie viel Zeit zeigt der ganze Schirm bei 50 µs/DIV?",
        "10 DIV × 50 µs = 500 µs = 0,5 ms."
    },
    {
        "Uss, Û und Ueff", b_werte, nullptr,
        "Û (Amplitude, Spitzenwert): von der Mitte bis zur Spitze "
        "(linker Pfeil).\n"
        "Uss (Spitze-Spitze): von ganz unten bis ganz oben (rechter Pfeil). "
        "Uss = 2 × Û.\n"
        "Ueff (Effektivwert): Ueff = Û / √2 ≈ 0,707 × Û. Das gilt nur für "
        "Sinus. Ein Multimeter zeigt meist Ueff.\n"
        "Beispiel Steckdose: Ueff = 230 V, also Û ≈ 325 V.",
        nullptr
    },
    {
        "Aufgabe: Spannung", b_aufgabe_spannung, nullptr,
        "Die Mittellinie ist 0 V. Lies ab: Wie groß sind Uss, Û und Ueff?",
        "Von ganz unten bis ganz oben: 6 DIV.\n"
        "Uss = 6 DIV × 2 V/DIV = 12 V\n"
        "Û = Uss / 2 = 6 V\n"
        "Ueff = 6 V / 1,414 ≈ 4,24 V"
    },
    {
        "Periode, Frequenz", b_periode, nullptr,
        "Die Periode T ist die Zeit für eine ganze Schwingung, z. B. von "
        "einem Nulldurchgang nach oben bis zum nächsten (Pfeil).\n"
        "Die Frequenz ist f = 1 / T.\n"
        "Im Bild: T = 4 DIV × 1 ms = 4 ms, f = 1 / 4 ms = 250 Hz.\n"
        "Tipp: Bei vielen Schwingungen mehrere Perioden messen und teilen, "
        "das ist genauer.\n"
        "Frage: Welche Frequenz wäre es bei 0,5 ms/DIV?",
        "T = 4 DIV × 0,5 ms = 2 ms → f = 1 / 2 ms = 500 Hz."
    },
    {
        "Aufgabe: Frequenz", b_aufgabe_frequenz, nullptr,
        "Zähle die Schwingungen auf dem ganzen Schirm (10 DIV). Wie groß "
        "sind die Periode T und die Frequenz f?",
        "4 Schwingungen auf 10 DIV → T = 2,5 DIV.\n"
        "T = 2,5 × 50 µs = 125 µs\n"
        "f = 1 / 125 µs = 8000 Hz = 8 kHz"
    },
    {
        "Trigger", b_trigger, nullptr,
        "Ohne Trigger beginnt jedes neue Bild an einer zufälligen Stelle – "
        "die Kurve läuft durch.\n"
        "Der Trigger startet das Bild immer an derselben Stelle: wenn das "
        "Signal den Level (gestrichelte Linie) in der gewählten Richtung "
        "kreuzt (Flanke). Dieser Triggerpunkt (Punkt) liegt meist in der "
        "Mitte des Schirms.\n"
        "Frage: Was passiert, wenn der Level höher liegt als die Spitze der "
        "Kurve?",
        "Das Signal kreuzt den Level nie, also gibt es keinen Trigger. Im "
        "Modus Auto läuft die Kurve durch, im Modus Normal bleibt das alte "
        "Bild stehen."
    },
    {
        "Trigger-Flanke", b_trigger_flanke, nullptr,
        "Flanke ↑ (steigend): Das Bild startet, wenn das Signal von unten "
        "nach oben durch den Level geht. Flanke ↓ (fallend): von oben nach "
        "unten.\n"
        "Bei Rechtecksignalen wählst du so, ob du das Einschalten oder das "
        "Ausschalten sehen willst.\n"
        "Frage: Auf welche Flanke ist hier getriggert?",
        "Fallende Flanke ↓: Im Triggerpunkt (Mitte) läuft die Kurve von oben "
        "nach unten durch den Level."
    },
    {
        "Trigger-Modus", b_modus, nullptr,
        "Auto: Das Oszi zeichnet immer, auch ohne Trigger. Gut zum Suchen "
        "und für Gleichspannung.\n"
        "Normal: Es zeichnet nur, wenn der Trigger kommt. Sonst bleibt das "
        "letzte Bild stehen.\n"
        "Single: Es wartet auf ein einziges Trigger-Ereignis, nimmt es auf "
        "und stoppt (STOP). Ideal für Vorgänge, die nur einmal passieren, "
        "z. B. Einschalten oder Taster drücken (Bild: ein kurzer Puls).",
        nullptr
    },
    {
        "Kopplung DC/AC/GND", b_kopplung, nullptr,
        "Signal hier: 3 V Gleichspannung plus ein Sinus mit Û = 1 V.\n"
        "DC: Das Oszi zeigt alles, auch den Gleichanteil (links). Meist die "
        "richtige Wahl.\n"
        "AC: Ein Kondensator im Eingang trennt den Gleichanteil ab. Nur der "
        "Wechselanteil bleibt, und du kannst ihn groß einstellen (rechts).\n"
        "GND: Der Eingang liegt auf Masse. Du siehst eine gerade Linie und "
        "kannst die 0-V-Lage einstellen.\n"
        "Achtung: AC verfälscht sehr langsame Signale (unter ca. 10 Hz).",
        nullptr
    },
    {
        "Tastkopf 1:1, 10:1", b_tastkopf, nullptr,
        "Ein Tastkopf 10:1 hat innen einen Widerstand von 9 MΩ. Mit dem "
        "Eingang des Oszis (1 MΩ) bildet er einen Spannungsteiler: Am Oszi "
        "kommt nur 1/10 der Spannung an.\n"
        "Vorteile: Die Schaltung wird kaum belastet (10 MΩ statt 1 MΩ), und "
        "schnelle Signale werden viel besser gezeigt. 1:1 nur für kleine, "
        "langsame Signale.\n"
        "Wichtig: Am Oszi den Tastkopf-Faktor (10x) einstellen!\n"
        "Frage: Tastkopf auf 10:1, Oszi auf 1x. Es zeigt 0,5 V. Wie groß ist "
        "die Spannung wirklich?",
        "Das Oszi weiß nichts vom Teiler und zeigt 10-mal zu wenig. Wirklich "
        "sind es 0,5 V × 10 = 5 V."
    },
    {
        "Tastkopf abgleichen", b_abgleich, nullptr,
        "Jeder Tastkopf 10:1 hat einen kleinen Trimmer (Schraube). Damit "
        "gleichst du ihn an dein Oszi an:\n"
        "1. Tastkopf an den Ausgang „CAL“ oder „Probe Comp“ (Rechteck, meist "
        "1 kHz), Masseklemme an die Masse daneben.\n"
        "2. Mit einem Plastik-Schraubendreher drehen, bis die Ecken gerade "
        "sind (links).\n"
        "Überkompensiert: Spitzen an den Ecken (Mitte).\n"
        "Unterkompensiert: runde Ecken (rechts).",
        nullptr
    },
    {
        "Aufgabe: Abgleich", b_abgleich_aufgabe, nullptr,
        "Du hast den Tastkopf an den Abgleich-Ausgang gehängt und siehst "
        "dieses Bild. Ist der Tastkopf richtig abgeglichen? Was tust du?",
        "Nein, er ist unterkompensiert: Die Ecken sind rund, das Dach steigt "
        "erst langsam an. Drehe am Trimmer, bis das Dach gerade ist. Sonst "
        "zeigt das Oszi schnelle Signale zu klein und Flanken zu langsam."
    },
    {
        "Masseklemme", b_masse, nullptr,
        "Die Masseklemme ist im Oszi mit dem Gehäuse verbunden und über das "
        "Netzkabel mit dem Schutzleiter (PE, Erde).\n"
        "Darum: Klemme sie immer an die Masse (GND) deiner Schaltung.\n"
        "Alle Kanäle haben dieselbe Masse – die Masseklemmen von CH1 und CH2 "
        "sind innen verbunden.\n"
        "Halte die Masseleitung kurz. Lange Leitungen fangen Störungen ein "
        "und machen an schnellen Flanken Schwingungen (Klingeln).",
        nullptr
    },
    {
        "Gefahr: Masse", b_gefahr, nullptr,
        "Gefahr! Der Außenleiter L der Steckdose hat 230 V gegen Erde. Die "
        "Masseklemme ist über das Oszi mit der Erde verbunden.\n"
        "Klemmst du sie an L (oder an eine Stelle, die mit dem Netz "
        "verbunden ist), gibt es einen Kurzschluss: Funken, verbrannter "
        "Tastkopf, kaputtes Oszi – und Lebensgefahr.\n"
        "Auch Schaltungen ohne Trafo am Netz (z. B. Primärseite von "
        "Netzteilen) sind tabu.\n"
        "Netzspannung misst nur eine Fachkraft mit Differenztastkopf.",
        nullptr
    },
    {
        "Mehrere Kanäle", b_kanaele, nullptr,
        "Die meisten Oszis haben 2 oder 4 Kanäle (CH1, CH2 ...), jeder in "
        "einer eigenen Farbe. Jeder Kanal hat eigene Einstellungen für V/DIV "
        "und Position (Höhe auf dem Schirm).\n"
        "So siehst du z. B. Eingang und Ausgang einer Schaltung gleichzeitig.\n"
        "Zeitachse und Trigger gelten für alle Kanäle gleich.\n"
        "Wichtig: Alle Masseklemmen sind innen verbunden!",
        nullptr
    },
    {
        "Phasenverschiebung", b_phase, nullptr,
        "Zwei Signale mit gleicher Frequenz können gegeneinander verschoben "
        "sein. Miss den Zeitabstand Δt zwischen zwei gleichen Stellen "
        "(z. B. Nulldurchgang nach oben) und die Periode T.\n"
        "φ = Δt / T × 360°\n"
        "Frage: Wie groß sind T, f und φ? Welches Signal eilt nach?",
        "Nulldurchgang nach oben: CH1 bei 2 DIV, CH2 bei 3 DIV → "
        "Δt = 1 DIV = 1 ms.\n"
        "T = 4 DIV = 4 ms → f = 250 Hz.\n"
        "φ = 1 ms / 4 ms × 360° = 90°.\n"
        "CH2 kommt später: CH2 eilt nach."
    },
    {
        "XY-Modus, Lissajous", b_xy, nullptr,
        "Im XY-Modus gibt es keine Zeitachse: CH1 bewegt den Punkt nach "
        "rechts und links, CH2 nach oben und unten. Es entstehen "
        "Lissajous-Figuren.\n"
        "Gleiche Frequenz: eine Ellipse. Bei 0° eine schräge Linie, bei 90° "
        "und gleicher Höhe ein Kreis (links).\n"
        "Frequenzen 1:2: eine Acht (rechts).\n"
        "So vergleicht man Frequenzen und Phasen oder zeichnet Kennlinien "
        "(z. B. einer Diode).",
        nullptr
    },
    {
        "Cursor", b_cursor, nullptr,
        "Cursor sind Messlinien, die du mit einem Drehknopf verschiebst. Das "
        "Oszi zeigt ihre Werte und den Abstand an.\n"
        "Y-Cursor (waagrecht): Spannung, ΔY = Unterschied.\n"
        "X-Cursor (senkrecht): Zeit, ΔX = Zeitabstand, 1/ΔX = Frequenz.\n"
        "Das ist genauer als Kästchen zählen. Im Bild: Cursor auf Spitze und "
        "Tal, also Uss = 6 V.",
        nullptr
    },
    {
        "Auto-Messungen", b_messungen, nullptr,
        "Moderne Oszis rechnen Messwerte selbst aus (Taste „Measure“): z. B. "
        "Vpp (Spitze-Spitze), Vmax, Vmin, Vrms (Effektivwert), Mittelwert, "
        "Frequenz, Periode, Tastgrad und Anstiegszeit.\n"
        "Die Werte stimmen nur, wenn die Kurve groß genug ist, nicht "
        "abgeschnitten ist und mehrere Perioden zu sehen sind. Kontrolliere "
        "sie mit einem Blick auf das Raster.",
        nullptr
    },
    {
        "Mathe und FFT", b_fft, nullptr,
        "Mathe: Das Oszi rechnet mit den Kanälen, z. B. CH1 - CH2. So misst "
        "du die Spannung an einem Bauteil, das nicht an Masse hängt. "
        "CH1 × CH2 kann z. B. eine Leistung zeigen.\n"
        "FFT: zeigt, welche Frequenzen in einem Signal stecken. Waagrecht die "
        "Frequenz, senkrecht die Stärke (hier linear).\n"
        "Ein Rechteck besteht aus der Grundfrequenz f und den ungeraden "
        "Oberwellen 3f, 5f, 7f ... mit 1/3, 1/5, 1/7 ... der Stärke.",
        nullptr
    },
    {
        "Abtastrate", b_abtastung, nullptr,
        "Ein digitales Oszi misst nur einzelne Punkte. Die Abtastrate "
        "(Sa/s = Samples pro Sekunde) sagt, wie viele pro Sekunde.\n"
        "Sie muss mehr als doppelt so hoch sein wie die höchste Frequenz im "
        "Signal, besser 5- bis 10-mal. Sonst entsteht eine falsche, langsame "
        "Kurve (Aliasing): Im Bild liegen die Punkte (weiß) auf dem schnellen "
        "Signal (gelb), ergeben aber die blaue Kurve.\n"
        "Tipp: Sieht die Kurve komisch aus, stell Time/DIV kleiner.",
        nullptr
    },
    {
        "Bandbreite", b_bandbreite, nullptr,
        "Die Bandbreite (in MHz) sagt, bis zu welcher Frequenz das Oszi "
        "richtig misst. Bei dieser Frequenz zeigt es einen Sinus nur noch "
        "mit ca. 70 % der Höhe (-3 dB).\n"
        "Ist die Bandbreite zu klein, werden schnelle Flanken rund und "
        "langsam (Bild).\n"
        "Faustregel: Bandbreite mindestens 5-mal so hoch wie die "
        "Signalfrequenz. Kürzeste Anstiegszeit: tr ≈ 0,35 / Bandbreite.\n"
        "Frage: Welche Anstiegszeit schafft ein 100-MHz-Oszi?",
        "tr ≈ 0,35 / 100 MHz = 0,0000000035 s = 3,5 ns."
    },
    {
        "Speichertiefe", nullptr, nullptr,
        "Die Speichertiefe ist die Zahl der Messpunkte pro Aufnahme, z. B. "
        "10 kpts oder 10 Mpts (Millionen Punkte).\n"
        "Das Oszi verteilt diese Punkte auf die Zeit, die der Schirm zeigt:\n"
        "Abtastrate = Speichertiefe / Zeit auf dem Schirm\n"
        "Viel Speicher heißt: auch bei langen Zeiten noch eine hohe "
        "Abtastrate, und du kannst in Details hineinzoomen.\n"
        "Frage: 1 Mpts Speicher, 10 ms/DIV. Wie hoch ist die Abtastrate "
        "höchstens?",
        "Schirm: 10 DIV × 10 ms = 100 ms = 0,1 s.\n"
        "Abtastrate = 1 000 000 / 0,1 s = 10 MSa/s – auch wenn das Oszi "
        "eigentlich 1 GSa/s könnte."
    },
    {
        "Rauschen, Mittelwert", b_rauschen, nullptr,
        "Jedes Signal hat etwas Rauschen: kleine, zufällige Zacken (links).\n"
        "Mittelwert (Average): Das Oszi rechnet z. B. 16 Aufnahmen zusammen. "
        "Das Rauschen mittelt sich weg, das Signal bleibt (rechts). Bei 16 "
        "Aufnahmen wird zufälliges Rauschen etwa 4-mal kleiner (√16 = 4).\n"
        "Das geht nur bei sich wiederholenden, sauber getriggerten Signalen.\n"
        "Weitere Hilfen: Bandbreite begrenzen (BW Limit 20 MHz), kurze "
        "Masseleitung.",
        nullptr
    },
    {
        "Rechteck, Tastgrad", b_tastgrad, nullptr,
        "Ein Rechtecksignal ist abwechselnd an und aus. Der Tastgrad (Duty "
        "Cycle) sagt, wie viel Prozent der Zeit es an ist:\n"
        "Tastgrad = Einschaltzeit / Periode × 100 %\n"
        "Der untere Pegel im Bild ist 0 V (2 DIV unter der Mitte).\n"
        "Frage: Wie groß sind Spannung, Periode T, Frequenz f, Tastgrad und "
        "Mittelwert?",
        "Höhe: 2,5 DIV × 2 V = 5 V.\n"
        "T = 5 DIV × 0,2 ms = 1 ms → f = 1 kHz.\n"
        "An: 2 DIV = 0,4 ms → Tastgrad = 0,4 / 1 = 40 %.\n"
        "Mittelwert = 40 % × 5 V = 2 V."
    },
    {
        "Anstiegszeit", b_anstieg, nullptr,
        "Die Anstiegszeit tr ist die Zeit, in der eine Flanke von 10 % auf "
        "90 % ihrer Höhe steigt (gestrichelte Linien). Sie zeigt, wie "
        "schnell ein Signal schaltet.\n"
        "Frage: Wie groß ist tr im Bild? Welche Bandbreite braucht das Oszi "
        "dafür mindestens?",
        "Von 3 DIV bis 5 DIV: tr = 2 DIV × 5 ns = 10 ns.\n"
        "Bandbreite ≈ 0,35 / 10 ns = 35 MHz. Besser 3- bis 5-mal mehr, sonst "
        "misst du die Anstiegszeit des Oszis mit."
    },
    {
        "Protokolle", b_protokoll, nullptr,
        "Viele Oszis können Datenleitungen dekodieren: Sie erkennen die Bits "
        "und zeigen die Bytes als Zahl oder Text an (Bild: UART, Byte "
        "0x41 = 'A').\n"
        "Einstellen musst du: Protokoll, Kanäle, Schwelle (Level) und z. B. "
        "die Baudrate.\n"
        "UART: 1 Leitung (TX). I2C: 2 Leitungen (SDA, SCL). SPI: 3 bis 4 "
        "Leitungen (SCK, MOSI, MISO, CS).\n"
        "Oft ist das eine Zusatzfunktion (Option).",
        nullptr
    },
    {
        "Häufige Fehler", b_fehler, nullptr,
        "• Trigger falsch: Das Bild läuft durch (Bild).\n"
        "• Tastkopf-Faktor falsch: Werte 10-mal zu groß oder zu klein.\n"
        "• AC-Kopplung statt DC: Der Gleichanteil fehlt.\n"
        "• Kurve oben oder unten abgeschnitten: Messwerte falsch.\n"
        "• Time/DIV zu groß: Aliasing, falsche Frequenz.\n"
        "• Tastkopf nicht abgeglichen: Ecken rund oder spitz.\n"
        "• Lange Masseleitung: Klingeln an den Flanken.",
        nullptr
    },
    {
        "Sicherheit", b_sicherheit, nullptr,
        "• Nie direkt an Netzspannung (230 V) messen: Die Masseklemme macht "
        "einen Kurzschluss, und es besteht Lebensgefahr.\n"
        "• Höchstspannung von Oszi-Eingang und Tastkopf beachten (steht "
        "darauf, mit Messkategorie CAT).\n"
        "• Den Schutzleiter des Oszis nie abklemmen.\n"
        "• Große Kondensatoren vorher entladen.\n"
        "• Erst die Masseklemme anklemmen, dann die Spitze.\n"
        "• Zum Üben: Kleinspannung (z. B. bis 24 V) aus Netzteil oder "
        "Funktionsgenerator.",
        nullptr
    },
// INHALT-GRUNDLAGEN-ENDE
};

static const Thema MESSEN[] =
{
// INHALT-MESSEN-ANFANG
    {
        "Netzteil-Welligkeit", b_netzteil, nullptr,
        "Aufbau: Tastkopf an Plus des Netzteils, Masseklemme an Minus (GND).\n"
        "Zuerst DC-Kopplung (links): Du siehst die Gleichspannung, hier 5 V "
        "(2,5 DIV). Die Welligkeit ist viel zu klein, um sie zu sehen.\n"
        "Dann AC-Kopplung und kleines V/DIV (rechts): Jetzt siehst du die "
        "Restwelligkeit. Bei Trafo + Gleichrichter ist sie ein Sägezahn mit "
        "100 Hz, bei Schaltnetzteilen viel schneller, oft mit Nadeln.\n"
        "Tipp: BW Limit (20 MHz) und kurze Masse.\n"
        "Frage: Wie groß ist die Restwelligkeit (Uss)?",
        "2 DIV × 50 mV = 100 mV (Spitze-Spitze)."
    },
    {
        "Funktionsgenerator", b_generator, nullptr,
        "Aufbau: Tastkopf an den Ausgang des Generators, Masseklemme an seine "
        "Masse (Außenseite der BNC-Buchse). Sinus 1 kHz, Oszi 1 V/DIV, "
        "0,2 ms/DIV.\n"
        "Viele Generatoren haben innen 50 Ω und zeigen die Spannung für eine "
        "50-Ω-Last an. Das Oszi ist aber hochohmig (1 MΩ), also fällt an den "
        "50 Ω fast nichts ab.\n"
        "Frage: Am Generator stehen 2 Vss. Was zeigt das Oszi?",
        "4 DIV × 1 V = 4 Vss – doppelt so viel! Ohne 50-Ω-Last ist die "
        "Spannung doppelt so hoch. Stell am Generator „High Z“ ein, dann "
        "stimmt die Anzeige."
    },
    {
        "PWM-Signal", b_pwm, nullptr,
        "Aufbau: Tastkopf an den PWM-Pin des Mikrocontrollers (5 V), "
        "Masseklemme an GND. 2 V/DIV, 0,2 ms/DIV, Trigger auf steigende "
        "Flanke. Die Nulllinie liegt 1,5 DIV unter der Mitte.\n"
        "PWM schaltet schnell an und aus. Der Tastgrad bestimmt den "
        "Mittelwert, z. B. für Motoren oder LEDs.\n"
        "Frage: Wie groß sind Spannung, Frequenz und Tastgrad? Welcher "
        "Mittelwert ergibt sich?",
        "Höhe: 2,5 DIV × 2 V = 5 V.\n"
        "T = 5 DIV × 0,2 ms = 1 ms → f = 1 kHz.\n"
        "An: 3 DIV = 0,6 ms → Tastgrad 60 %.\n"
        "Mittelwert = 60 % × 5 V = 3 V."
    },
    {
        "Einweggleichrichter", b_einweg, nullptr,
        "Aufbau: Funktionsgenerator (Sinus, Û = 3 V) → Diode → Widerstand "
        "(z. B. 1 kΩ). CH1 am Generator, CH2 am Widerstand, Masseklemmen an "
        "die gemeinsame Masse. Beide 1 V/DIV, gleiche Nulllinie.\n"
        "Du siehst: Nur die positiven Halbwellen kommen durch, etwa 0,7 V "
        "niedriger (Spannung an der Diode). Die negativen fehlen ganz.\n"
        "Nur mit Kleinspannung üben, nie direkt am Netz!",
        nullptr
    },
    {
        "Brückengleichrichter", b_bruecke, nullptr,
        "Aufbau: Trafo (Kleinspannung, z. B. 7 V~) → Brückengleichrichter → "
        "Last, wahlweise mit Elko. Masseklemme an Minus der Brücke, "
        "Tastkopf an Plus. 2 V/DIV, 5 ms/DIV, DC, Nulllinie 3 DIV unter der "
        "Mitte.\n"
        "Ohne Elko: Beide Halbwellen zeigen nach oben (100 Hz), etwa 1,4 V "
        "niedriger (zwei Dioden).\n"
        "Mit Elko: fast glatte Gleichspannung mit kleiner Welligkeit.\n"
        "Achtung: Keine zweite Masseklemme an die Wechselspannungs-Seite der "
        "Brücke – das schließt eine Diode kurz! Nie direkt am Netz messen.",
        nullptr
    },
    {
        "RC: Ladekurve", b_rc, nullptr,
        "Aufbau: Generator (Rechteck 0 V / 5 V) → R → C nach Masse. CH1 am "
        "Generator, CH2 am Kondensator, beide 2 V/DIV. Die Periode so lang "
        "wählen, dass C ganz voll wird (jede Hälfte mindestens 5 τ).\n"
        "Du siehst: Springt die Spannung hoch, lädt sich C erst schnell, "
        "dann immer langsamer: U = U0 × (1 - e^(-t/τ)). Beim Sprung nach "
        "unten entlädt er sich genauso.\n"
        "τ = R × C. Nach 1 τ ist C zu 63 % geladen, nach 5 τ fast ganz "
        "(99 %).",
        nullptr
    },
    {
        "Aufgabe: τ und C", b_tau, nullptr,
        "Ein Kondensator wird über R = 10 kΩ auf 5 V geladen. Die Nulllinie "
        "ist ganz unten. Die gestrichelte Linie liegt bei 63 % von 5 V.\n"
        "Frage: Wie groß ist τ? Wie groß ist C?",
        "63 % von 5 V ≈ 3,16 V. Die Kurve erreicht das nach 2 DIV.\n"
        "τ = 2 DIV × 1 ms = 2 ms\n"
        "C = τ / R = 2 ms / 10 kΩ = 0,0000002 F = 200 nF"
    },
    {
        "Spule: RL-Kurve", b_rl, nullptr,
        "Aufbau wie beim RC-Glied, aber mit Spule L statt Kondensator. CH1 am "
        "Generator (2 V/DIV), CH2 an der Spule (5 V/DIV).\n"
        "Du siehst: Beim Sprung nach oben springt die Spannung an der Spule "
        "sofort hoch und fällt dann ab, weil der Strom langsam ansteigt. "
        "Beim Sprung nach unten gibt es eine negative Spitze.\n"
        "τ = L / R. Zu R zählen auch der Innenwiderstand des Generators "
        "(oft 50 Ω) und der Draht der Spule. Darum bleibt an einer echten "
        "Spule oft ein kleiner Rest stehen.",
        nullptr
    },
    {
        "Schwingkreis", b_schwingkreis, nullptr,
        "Aufbau: Rechteck-Generator über einen großen Widerstand (10 kΩ) an "
        "Spule und Kondensator parallel. Tastkopf 10:1 am Schwingkreis.\n"
        "Du siehst: Nach jeder Flanke schwingt der Kreis mit seiner "
        "Resonanzfrequenz und klingt langsam ab.\n"
        "f0 = 1 / (2π × √(L × C))\n"
        "Frage: L = 100 µH, C = 100 nF, 5 µs/DIV. Rechne f0 aus und "
        "vergleiche mit dem Bild.",
        "L × C = 0,0001 H × 0,0000001 F = 10^-11, √ ≈ 3,16 × 10^-6.\n"
        "f0 = 1 / (6,28 × 3,16 × 10^-6 s) ≈ 50 kHz.\n"
        "Bild: T = 4 DIV × 5 µs = 20 µs → f = 50 kHz. Passt!"
    },
    {
        "Quarzoszillator", b_quarz, nullptr,
        "Gemessen wird der Ausgang eines Quarzoszillator-Bausteins (Takt für "
        "einen Mikrocontroller). Tastkopf auf 10:1, Masse mit kurzer "
        "Massefeder statt langer Klemme.\n"
        "Du siehst ein Rechteck mit runden Ecken – so schnelle Signale "
        "brauchen viel Bandbreite.\n"
        "Am Quarz selbst (Pins XTAL) besser nicht messen: Der Tastkopf "
        "belastet ihn, er kann sich verstimmen oder aufhören zu schwingen.\n"
        "Frage: Welche Frequenz hat der Takt?",
        "T = 5 DIV × 20 ns = 100 ns → f = 1 / 100 ns = 10 MHz."
    },
    {
        "Transistor-Schalter", b_transistor, nullptr,
        "Aufbau: GPIO → Rb → Basis eines NPN-Transistors, Last R von +5 V "
        "zum Kollektor. CH1 am Eingang, CH2 am Kollektor, Masse an GND. "
        "2 V/DIV, 0,5 µs/DIV.\n"
        "Du siehst: Der Ausgang ist umgedreht (invertiert): Eingang high → "
        "Transistor leitet → Kollektor fast 0 V.\n"
        "Das Ausschalten kommt verzögert (Speicherzeit, oft einige 100 ns), "
        "weil der gesättigte Transistor noch Ladung in der Basis hat. Die "
        "steigende Flanke ist flacher, weil nur R hochzieht.",
        nullptr
    },
    {
        "MOSFET-Gate", b_mosfet, nullptr,
        "Aufbau: Treiber → Rg → Gate eines N-Kanal-MOSFETs, Last von +12 V "
        "zum Drain. CH1 am Gate (2 V/DIV), CH2 am Drain (5 V/DIV).\n"
        "Du siehst: Die Gate-Spannung steigt, bleibt dann eine Weile flach "
        "(Miller-Plateau) und steigt danach weiter. Genau während des "
        "Plateaus fällt die Drain-Spannung: Der Treiber muss jetzt die "
        "Kapazität zwischen Gate und Drain umladen.\n"
        "In dieser Zeit entsteht Schaltverlust (Wärme). Kleineres Rg oder "
        "ein stärkerer Treiber → kürzeres Plateau.",
        nullptr
    },
    {
        "Relais ohne Diode", b_relais_ohne, nullptr,
        "Aufbau: Relaisspule an +12 V, geschaltet von einem NPN-Transistor. "
        "CH1 am Kollektor, Masse an GND. Tastkopf 10:1, 20 V/DIV, Single "
        "auf steigende Flanke.\n"
        "Du siehst: Beim Ausschalten schießt die Spannung weit über 12 V "
        "(hier ca. 80 V), bis der Transistor durchbricht. Grund: Die Spule "
        "will den Strom weiterfließen lassen (Induktion, U = L × ΔI/Δt).\n"
        "Das kann den Transistor zerstören!",
        nullptr
    },
    {
        "Relais mit Diode", b_relais_mit, nullptr,
        "Aufbau wie vorher, aber mit Freilaufdiode parallel zur Spule "
        "(Kathode an +12 V). Einstellung hier: 5 V/DIV.\n"
        "Du siehst: Beim Ausschalten steigt die Kollektorspannung nur auf ca. "
        "12,7 V (12 V + 0,7 V an der Diode). Der Strom der Spule fließt durch "
        "die Diode weiter und klingt ab. Keine gefährliche Spitze mehr.\n"
        "Nachteil: Das Relais fällt etwas langsamer ab.",
        nullptr
    },
    {
        "Z-Diode Begrenzer", b_zdiode, nullptr,
        "Aufbau: Generator (Sinus, Û = 7 V) → R (z. B. 1 kΩ) → Z-Diode 5,1 V "
        "nach Masse (Kathode oben). CH1 am Generator, CH2 an der Z-Diode, "
        "beide 2 V/DIV.\n"
        "Du siehst: Oben wird das Signal bei 5,1 V abgeschnitten "
        "(Z-Spannung), unten bei ca. -0,7 V (dort leitet die Z-Diode wie eine "
        "normale Diode). Dazwischen folgt CH2 dem Eingang.\n"
        "Der Widerstand begrenzt den Strom – ohne ihn geht die Z-Diode "
        "kaputt.",
        nullptr
    },
    {
        "Strom über Shunt", b_shunt, nullptr,
        "Ein Oszi misst nur Spannung. Für den Strom baust du einen kleinen "
        "Widerstand (Shunt) zwischen Last und Masse ein: I = U / R. "
        "Masseklemme an GND, Tastkopf oben am Shunt.\n"
        "Ein Shunt an Plus geht nur mit Differenzmessung (CH1 - CH2), nie "
        "mit der Masseklemme dort!\n"
        "Frage: Shunt 0,1 Ω, 50 mV/DIV, Nulllinie 3 DIV unter der Mitte. Wie "
        "groß ist der Anlaufstrom (Spitze) und der Strom danach?",
        "Spitze: 3 DIV × 50 mV = 150 mV → I = 0,15 V / 0,1 Ω = 1,5 A.\n"
        "Danach: 1 DIV = 50 mV → I = 0,5 A.\n"
        "Der Motor braucht beim Anlaufen 3-mal so viel Strom."
    },
    {
        "LED mit PWM", b_led, nullptr,
        "Aufbau: GPIO (PWM, 5 V) → Rv = 220 Ω → LED → GND. CH1 am GPIO, "
        "CH2 an der LED (Anode), beide 2 V/DIV.\n"
        "Die LED ist nur während der Pulse an. Je größer der Tastgrad, desto "
        "heller wirkt sie. Die Frequenz sollte über ca. 100 Hz liegen, sonst "
        "flackert es.\n"
        "CH1 - CH2 ist die Spannung an Rv, daraus folgt der Strom.\n"
        "Frage: Während der Pulse CH1 = 5 V, CH2 = 2 V. Wie groß ist der "
        "LED-Strom? Wie groß ist der Mittelwert bei 25 % Tastgrad?",
        "URv = 5 V - 2 V = 3 V → I = 3 V / 220 Ω ≈ 13,6 mA.\n"
        "Mittelwert: 25 % × 13,6 mA ≈ 3,4 mA."
    },
    {
        "Audiosignal", b_audio, nullptr,
        "Mikrofon-Modul: Tastkopf an den Ausgang (OUT), Masse an GND. Der "
        "Ausgang hat oft einen Gleichanteil (z. B. halbe Versorgung) – mit "
        "AC-Kopplung siehst du nur das Tonsignal.\n"
        "Pfeifen ergibt fast einen Sinus, Sprache ein unregelmäßiges Signal "
        "(Bild).\n"
        "Lautsprecher: Viele Verstärker (Brückenschaltung, z. B. PAM8403) "
        "haben an keinem Lautsprecher-Anschluss Masse. Masseklemme dort = "
        "Kurzschluss! Dann mit zwei Kanälen messen und CH1 - CH2 anzeigen.",
        nullptr
    },
    {
        "Taster-Prellen", b_prellen, nullptr,
        "Aufbau: Pull-up-Widerstand 10 kΩ an +5 V, Taster nach GND. CH1 "
        "zwischen R und Taster. Trigger: Single, fallende Flanke, 2 V/DIV, "
        "0,5 ms/DIV.\n"
        "Du siehst: Beim Drücken springt das Signal nicht sauber auf 0 V, "
        "sondern hüpft mehrmals hin und her (Prellen). Ein Mikrocontroller "
        "zählt dann mehrere Tastendrücke.\n"
        "Frage: Wie lange prellt der Taster?",
        "Von der ersten fallenden Flanke (2 DIV) bis zur letzten (5 DIV): "
        "3 DIV × 0,5 ms = 1,5 ms.\n"
        "Abhilfe: in Software z. B. 20 ms warten (Entprellen) oder ein "
        "RC-Glied mit Schmitt-Trigger."
    },
    {
        "555-Timer astabil", b_555, nullptr,
        "Der 555 als Taktgeber (astabile Kippstufe), Versorgung 5 V: CH1 am "
        "Ausgang (Pin 3, 2 V/DIV), CH2 am Kondensator (Pin 2/6, 1 V/DIV), "
        "Masse an Pin 1.\n"
        "Du siehst: C lädt sich bis 2/3 der Versorgung auf (Ausgang high) "
        "und entlädt sich bis 1/3 (Ausgang low), also zwischen ca. 1,7 V und "
        "3,3 V.\n"
        "thigh = 0,693 × (R1 + R2) × C, tlow = 0,693 × R2 × C\n"
        "Frage: Wie groß sind f und der Tastgrad?",
        "thigh = 4 DIV × 0,5 ms = 2 ms, tlow = 2 DIV × 0,5 ms = 1 ms.\n"
        "T = 3 ms → f ≈ 333 Hz.\n"
        "Tastgrad = 2 ms / 3 ms ≈ 67 % (hier ist R1 = R2)."
    },
    {
        "UART-Signal", b_uart, nullptr,
        "Aufbau: Tastkopf an TX des Senders, Masse an GND. Trigger auf "
        "fallende Flanke (Startbit).\n"
        "In Ruhe ist die Leitung high (1). Jedes Zeichen beginnt mit einem "
        "Startbit (0), dann kommen 8 Datenbits – das niedrigste Bit (LSB) "
        "zuerst – und am Ende ein Stoppbit (1). Das nennt man 8N1.\n"
        "Alle Bits sind gleich lang: Bitzeit = 1 / Baudrate, z. B. bei "
        "115200 Baud ca. 8,7 µs.",
        nullptr
    },
    {
        "Aufgabe: UART", b_uart_aufgabe, nullptr,
        "Gleiches Signal wie vorher. Ein Zeichen (Startbit bis Ende "
        "Stoppbit, 10 Bits) dauert ca. 8,7 DIV.\n"
        "Frage 1: Wie lange ist ein Bit, welche Baudrate ist das?\n"
        "Frage 2: Welches Byte wird gesendet?",
        "1) 10 Bits = 8,7 DIV × 10 µs = 87 µs → 1 Bit ≈ 8,7 µs. Baudrate = "
        "1 / 8,7 µs ≈ 115 000 → 115200 Baud.\n"
        "2) Bits nach dem Startbit: 1 1 0 1 0 0 1 0 (LSB zuerst). Rückwärts "
        "gelesen: 0100 1011 = 0x4B = 'K'."
    },
    {
        "I2C: SDA und SCL", b_i2c, nullptr,
        "Aufbau: CH1 an SCL (Takt), CH2 an SDA (Daten), Masse an GND. Trigger "
        "auf fallende Flanke von SDA.\n"
        "S = Start: SDA fällt, während SCL high ist. P = Stopp: SDA steigt, "
        "während SCL high ist. Dazwischen ändert sich SDA nur bei SCL low.\n"
        "Die steigenden Flanken sind rund, weil nur Pull-up-Widerstände "
        "hochziehen.\n"
        "Frage: Zuerst kommen 7 Bit Adresse, 1 Bit Lesen/Schreiben und das "
        "ACK. Welche Adresse ist es?",
        "SDA bei den 9 Takten: 0 1 1 1 1 0 0 | 0 | 0\n"
        "Adresse 0111100 = 0x3C (z. B. ein OLED-Display).\n"
        "8. Bit = 0: Schreiben. 9. Bit = 0: ACK, das Gerät hat geantwortet."
    },
    {
        "Regler einschalten", b_regler, nullptr,
        "Aufbau: CH1 am Eingang, CH2 am Ausgang eines 5-V-Reglers (z. B. "
        "7805), Masse an GND. Trigger: Single, steigende Flanke an CH1. "
        "CH1 5 V/DIV, CH2 2 V/DIV.\n"
        "Du siehst: Die Eingangsspannung steigt auf 12 V. Der Ausgang folgt "
        "etwa 2 V darunter (Dropout), bis er 5 V erreicht – dann bleibt er "
        "stabil.\n"
        "Achte auf: Überschwingen beim Einschalten, Einbrüche bei Last und "
        "Schwingen (fehlende Kondensatoren am Regler).",
        nullptr
    },
    {
        "Sensor (LDR)", b_ldr, nullptr,
        "Aufbau: Spannungsteiler aus LDR (Fotowiderstand) und 10 kΩ, CH1 an "
        "der Mitte, Masse an GND. 1 V/DIV, Nulllinie 3 DIV unter der Mitte.\n"
        "Langsame Signale: 500 ms/DIV und Roll-Modus – die Kurve läuft dann "
        "wie bei einem Schreiber durch.\n"
        "Du siehst: Hell ca. 3,5 V. Hältst du die Hand darüber, wird der LDR "
        "hochohmig und die Spannung sinkt (hier auf ca. 1 V).\n"
        "So prüfst du auch andere Sensoren: Ist das Signal ruhig? Gibt es "
        "Störungen (z. B. 50 Hz Brummen)?",
        nullptr
    },
// INHALT-MESSEN-ENDE
};


// ------------------------------------------------------------
// Untermenü und Seiten
// ------------------------------------------------------------

static Lernstapel grundlagen_stapel = { "GRUNDLAGEN", ANZAHL_VON(GRUNDLAGEN), nullptr, nullptr, 0,
                                        "Tippen für die Lösung", 0, GRUNDLAGEN };
static Lernstapel messen_stapel     = { "MESSEN", ANZAHL_VON(MESSEN), nullptr, nullptr, 0,
                                        "Tippen für die Lösung", 0, MESSEN };

static void back_to_oszi(lv_event_t *event)    { show_oszi(); }
static void back_to_elektro(lv_event_t *event) { show_elektrotechnik(); }

static void grundlagen_clicked(lv_event_t *event) { show_lernkarten(grundlagen_stapel, back_to_oszi); }
static void messen_clicked(lv_event_t *event)     { show_lernkarten(messen_stapel, back_to_oszi); }

void show_oszi()
{
    lv_obj_t *screen = create_page("OSZILLOSKOP", back_to_elektro);

    char text[2][40];
    snprintf(text[0], sizeof(text[0]), "GRUNDLAGEN (%d)", ANZAHL_VON(GRUNDLAGEN));
    snprintf(text[1], sizeof(text[1]), "BAUTEILE MESSEN (%d)", ANZAHL_VON(MESSEN));

    const MenuEintrag eintraege[] =
    {
        { text[0], grundlagen_clicked },
        { text[1], messen_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));

    show_screen(screen);
}

void oszi_fortschritt_zuruecksetzen()
{
    grundlagen_stapel.current = 0;
    messen_stapel.current = 0;
}

int anzahl_oszi() { return ANZAHL_VON(GRUNDLAGEN) + ANZAHL_VON(MESSEN); }


// Für die Suchliste (elektrotechnik.cpp)
static int  grund_anzahl() { return ANZAHL_VON(GRUNDLAGEN); }
static void grund_text(int i, const char **a, const char **b) { *a = GRUNDLAGEN[i].titel; *b = "Oszi"; }
static void grund_oeffnen(int i, lv_event_cb_t z) { grundlagen_stapel.current = i; show_lernkarten(grundlagen_stapel, z); }

static int  messen_anzahl() { return ANZAHL_VON(MESSEN); }
static void messen_text(int i, const char **a, const char **b) { *a = MESSEN[i].titel; *b = "Messen"; }
static void messen_oeffnen(int i, lv_event_cb_t z) { messen_stapel.current = i; show_lernkarten(messen_stapel, z); }

// "extern", weil "const" in C++ sonst nur in dieser Datei sichtbar wäre
extern const ListenQuelle OSZI_QUELLE   = { grund_anzahl, grund_text, grund_oeffnen };
extern const ListenQuelle MESSEN_QUELLE = { messen_anzahl, messen_text, messen_oeffnen };
