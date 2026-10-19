// ============================================================
// AKKUANZEIGE
//
// Rechnet die Akkuspannung (aus hw_akku_millivolt in der .ino)
// in Prozent um und zeigt sie oben rechts im Hauptmenü an.
//
// Ein Li-Ion-Akku hat voll 4,2 V und gilt bei etwa 3,3 V als leer.
// Dazwischen ist die Kurve nicht gerade: Zwischen 3,7 und 4,0 V
// steckt der größte Teil der Ladung. Deshalb gibt es eine Tabelle
// statt einer einfachen Formel.
// ============================================================

#include <stdio.h>
#include "screens.h"


struct Stuetzpunkt
{
    uint16_t millivolt;
    uint8_t  prozent;
};

// Typische Entladekurve eines Li-Ion-Akkus bei kleinem Strom
static const Stuetzpunkt KURVE[] =
{
    { 4200, 100 },
    { 4100,  90 },
    { 4000,  79 },
    { 3900,  62 },
    { 3800,  42 },
    { 3700,  20 },
    { 3600,   8 },
    { 3500,   3 },
    { 3300,   0 },
};

// Unter dieser Spannung ist offenbar kein Akku angeschlossen
constexpr uint32_t KEIN_AKKU_MV = 2500;


int akku_prozent()
{
    uint32_t mv = hw_akku_millivolt();
    if (mv < KEIN_AKKU_MV)
    {
        return -1;
    }

    if (mv >= KURVE[0].millivolt) return 100;

    // Zwischen zwei Stützpunkten gerade verbinden
    for (int i = 1; i < ANZAHL_VON(KURVE); i++)
    {
        const Stuetzpunkt &oben  = KURVE[i - 1];
        const Stuetzpunkt &unten = KURVE[i];
        if (mv >= unten.millivolt)
        {
            return unten.prozent + (int)(mv - unten.millivolt) * (oben.prozent - unten.prozent)
                                   / (oben.millivolt - unten.millivolt);
        }
    }
    return 0;
}


void akku_text(char *text, int laenge)
{
    int p = akku_prozent();
    if (p < 0)
    {
        text[0] = '\0';
        return;
    }

    const char *symbol = p > 85 ? LV_SYMBOL_BATTERY_FULL
                       : p > 60 ? LV_SYMBOL_BATTERY_3
                       : p > 35 ? LV_SYMBOL_BATTERY_2
                       : p > 10 ? LV_SYMBOL_BATTERY_1
                                : LV_SYMBOL_BATTERY_EMPTY;
    snprintf(text, laenge, "%s %d %%", symbol, p);
}


// ------------------------------------------------------------
// Anzeige oben rechts
// ------------------------------------------------------------

static lv_obj_t   *anzeige = nullptr;
static lv_timer_t *timer   = nullptr;

static void anzeige_aktualisieren()
{
    char text[24];
    akku_text(text, sizeof(text));
    lv_label_set_text(anzeige, text);

    // Fast leer: rot
    int p = akku_prozent();
    uint32_t farbe = (p >= 0 && p <= 10) ? COLOR_FALSCH : COLOR_HINT;
    lv_obj_set_style_text_color(anzeige, lv_color_hex(farbe), 0);
}

static void timer_cb(lv_timer_t *t)
{
    anzeige_aktualisieren();
}

// Wird die Seite gelöscht, auch den Timer löschen
static void seite_geloescht(lv_event_t *event)
{
    if (timer != nullptr)
    {
        lv_timer_delete(timer);
        timer = nullptr;
    }
    anzeige = nullptr;
}

void create_akku_anzeige(lv_obj_t *screen)
{
    if (AKKU_PIN < 0)
    {
        return;
    }

    anzeige = lv_label_create(screen);
    setze_ausrichtung(anzeige, LV_ALIGN_TOP_RIGHT, -6, 2);
    anzeige_aktualisieren();

    if (timer != nullptr) lv_timer_delete(timer);
    timer = lv_timer_create(timer_cb, 10000, nullptr);
    lv_obj_add_event_cb(screen, seite_geloescht, LV_EVENT_DELETE, nullptr);
}
