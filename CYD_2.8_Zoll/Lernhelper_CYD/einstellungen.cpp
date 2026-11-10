// ============================================================
// EINSTELLUNGEN
//
//   +--------------------------------+
//   | <        EINSTELLUNGEN         |
//   |   +------------------------+   |
//   |   |        LERNEN          |   |
//   |   +------------------------+   |
//   |   |        GERÄT           |   |
//   |   +------------------------+   |
//   +--------------------------------+
//
// LERNEN: Abfragerichtung, zufällige Reihenfolge, gewusste
//         überspringen, auf Karte 1, Gewusst löschen
// GERÄT:  Helligkeit, Bildschirm-Timeout, Button-Farbe,
//         Touch kalibrieren, Info
//
// Helligkeit und Touch kalibrieren gibt es nur, wenn das Board
// es kann (HAT_HELLIGKEIT_REGLER, HAT_TOUCH_KALIBRIERUNG in board.h).
//
// Jede Änderung wird sofort im Flash gespeichert
// (hw_einstellungen_speichern in der .ino-Datei).
// ============================================================

#include <stdio.h>
#include <string.h>
#include <lvgl.h>
#include "screens.h"


// ------------------------------------------------------------
// Standardwerte und Auswahllisten
// ------------------------------------------------------------

// So ist das Gerät eingestellt, solange noch nichts gespeichert
// wurde. Die Touch-Werte passen für die meisten CYD-Boards
// (beim Waveshare werden sie nicht gebraucht).
Einstellungen einstellungen =
{
    EINSTELLUNGEN_VERSION,
    false,      // deutsch_zuerst
    false,      // zufall
    100,        // helligkeit
    0,          // timeout_minuten (0 = nie)
    0,          // button_farbe (Rot)
    200, 3700,  // touch_x_min, touch_x_max
    240, 3800,  // touch_y_min, touch_y_max
    false       // gewusste_ueberspringen
};

struct Farbe
{
    const char *name;
    uint32_t    wert;
};

static const Farbe BUTTON_FARBEN[] =
{
    { "Rot",    0xE53935 },
    { "Blau",   0x1E88E5 },
    { "Grün",   0x43A047 },
    { "Orange", 0xFB8C00 },
    { "Lila",   0x8E24AA },
    { "Grau",   0x546E7A },
};

// Bildschirm-Timeout: Text in der Auswahl und Minuten
static const char   *TIMEOUT_TEXTE   = "nie\n1 Minute\n2 Minuten\n5 Minuten\n10 Minuten";
static const uint8_t TIMEOUT_MINUTEN[] = { 0, 1, 2, 5, 10 };


uint32_t button_farbe()
{
    return BUTTON_FARBEN[einstellungen.button_farbe % ANZAHL_VON(BUTTON_FARBEN)].wert;
}


// ------------------------------------------------------------
// Hilfsfunktionen für die Seiten
// ------------------------------------------------------------

static void show_lernen();
static void show_geraet();
static void show_kalibrieren();
static void show_info();

static void back_to_einstellungen(lv_event_t *event) { show_einstellungen(); }
static void back_to_geraet(lv_event_t *event)        { show_geraet(); }


// Text links in einer Zeile
static lv_obj_t *add_text(lv_obj_t *screen, const char *text, int y)
{
    lv_obj_t *label = lv_label_create(screen);
    lv_label_set_text(label, text);
    setze_pos(label, 15, y);
    return label;
}


// Ein-/Aus-Schalter rechts in einer Zeile
static lv_obj_t *add_switch(lv_obj_t *screen, int y, bool an, lv_event_cb_t on_change)
{
    lv_obj_t *sw = lv_switch_create(screen);
    setze_groesse(sw, 50, 26);
    setze_pos(sw, BREITE - 65, y - 4);
    lv_obj_set_style_bg_color(sw, lv_color_hex(button_farbe()),
                              LV_PART_INDICATOR | LV_STATE_CHECKED);
    if (an)
    {
        lv_obj_add_state(sw, LV_STATE_CHECKED);
    }
    lv_obj_add_event_cb(sw, on_change, LV_EVENT_VALUE_CHANGED, nullptr);
    return sw;
}


// Auswahlliste rechts in einer Zeile
static lv_obj_t *add_dropdown(lv_obj_t *screen, int y, const char *optionen,
                              int ausgewaehlt, lv_event_cb_t on_change)
{
    lv_obj_t *dd = lv_dropdown_create(screen);
    lv_dropdown_set_options(dd, optionen);
    lv_dropdown_set_selected(dd, ausgewaehlt);
    setze_breite(dd, 130);
    setze_pos(dd, BREITE - 145, y - 8);
    lv_obj_add_event_cb(dd, on_change, LV_EVENT_VALUE_CHANGED, nullptr);

    // Die aufgeklappte Liste bekommt dieselbe Schrift wie die Seite,
    // der ausgewählte Eintrag die Button-Farbe
    lv_obj_t *liste = lv_dropdown_get_list(dd);
    lv_obj_set_style_text_font(liste, FONT_NORMAL, 0);
    lv_obj_set_style_bg_color(liste, lv_color_hex(button_farbe()),
                              LV_PART_SELECTED | LV_STATE_CHECKED);
    return dd;
}


static bool ist_an(lv_event_t *event)
{
    lv_obj_t *sw = (lv_obj_t *)lv_event_get_target(event);
    return lv_obj_has_state(sw, LV_STATE_CHECKED);
}


// ============================================================
// UNTERMENÜ
// ============================================================

static void lernen_clicked(lv_event_t *event) { show_lernen(); }
static void geraet_clicked(lv_event_t *event) { show_geraet(); }

void show_einstellungen()
{
    lv_obj_t *screen = create_page("EINSTELLUNGEN");

    const MenuEintrag eintraege[] =
    {
        { "LERNEN", lernen_clicked },
        { "GERÄT",  geraet_clicked },
    };
    create_menu_buttons(screen, eintraege, ANZAHL_VON(eintraege));

    show_screen(screen);
}


// ============================================================
// LERNEN
// ============================================================
//
//   +--------------------------------+
//   | <           LERNEN             |
//   |  Zuerst Deutsch zeigen   [ o]  |
//   |  Zufällige Reihenfolge   [ o]  |
//   |  Gewusste überspringen   [ o]  |
//   |  (Erklärung)                   |
//   |  [Auf Karte 1] [Gewusst löschen]|
//   +--------------------------------+

static void deutsch_zuerst_changed(lv_event_t *event)
{
    einstellungen.deutsch_zuerst = ist_an(event);
    hw_einstellungen_speichern();
}

static void zufall_changed(lv_event_t *event)
{
    // Die Stapel werden beim nächsten Öffnen neu gemischt bzw.
    // wieder sortiert (siehe stapel_vorbereiten in karten.cpp)
    einstellungen.zufall = ist_an(event);
    hw_einstellungen_speichern();
}

static void ueberspringen_changed(lv_event_t *event)
{
    einstellungen.gewusste_ueberspringen = ist_an(event);
    hw_einstellungen_speichern();
}

static void zuruecksetzen_clicked(lv_event_t *event)
{
    spanisch_fortschritt_zuruecksetzen();
    englisch_fortschritt_zuruecksetzen();
    elektro_fortschritt_zuruecksetzen();
    informatik_fortschritt_zuruecksetzen();
    python_fortschritt_zuruecksetzen();
    bash_fortschritt_zuruecksetzen();
    mikro_fortschritt_zuruecksetzen();
    java_fortschritt_zuruecksetzen();

    // Rückmeldung direkt auf dem Button
    lv_obj_t *button = (lv_obj_t *)lv_event_get_target(event);
    lv_label_set_text(lv_obj_get_child(button, 0), LV_SYMBOL_OK " Erledigt");
}

// Gewusst löschen braucht zwei Klicks, damit man den
// Lernfortschritt nicht aus Versehen verliert
static bool loeschen_gefragt = false;

static void gewusst_loeschen_clicked(lv_event_t *event)
{
    lv_obj_t *button = (lv_obj_t *)lv_event_get_target(event);
    lv_obj_t *text = lv_obj_get_child(button, 0);

    if (!loeschen_gefragt)
    {
        loeschen_gefragt = true;
        lv_label_set_text(text, "Wirklich?");
        lv_obj_set_style_bg_color(button, lv_color_hex(COLOR_FALSCH), 0);
        return;
    }

    spanisch_gewusst_loeschen();
    englisch_gewusst_loeschen();
    python_gewusst_loeschen();
    bash_gewusst_loeschen();
    java_gewusst_loeschen();
    loeschen_gefragt = false;
    lv_label_set_text(text, LV_SYMBOL_OK " Gelöscht");
}

static void show_lernen()
{
    lv_obj_t *screen = create_page("LERNEN", back_to_einstellungen);
    loeschen_gefragt = false;

    add_text(screen, "Zuerst Deutsch zeigen", 54);
    add_switch(screen, 54, einstellungen.deutsch_zuerst, deutsch_zuerst_changed);

    add_text(screen, "Zufällige Reihenfolge", 88);
    add_switch(screen, 88, einstellungen.zufall, zufall_changed);

    add_text(screen, "Gewusste überspringen", 122);
    add_switch(screen, 122, einstellungen.gewusste_ueberspringen, ueberspringen_changed);

    lv_obj_t *hinweis = add_text(screen,
        "Gilt für alle Karteikarten.", 152);
    setze_breite(hinweis, BREITE - 30);
    lv_label_set_long_mode(hinweis, LV_LABEL_LONG_WRAP);
    lv_obj_set_style_text_color(hinweis, lv_color_hex(COLOR_HINT), 0);

    constexpr int W = (BREITE - 30) / 2;
    create_button(screen, "Auf Karte 1", 10, HOEHE - 52, W, 42, zuruecksetzen_clicked);
    create_button(screen, "Gewusst löschen", 20 + W, HOEHE - 52, W, 42, gewusst_loeschen_clicked);

    show_screen(screen);
}


// ============================================================
// GERÄT
// ============================================================
//
//   +--------------------------------+
//   | <           GERÄT              |
//   |  Helligkeit     [=====o----]   |
//   |  Bildschirm aus    [nie    v]  |
//   |  Button-Farbe      [Rot    v]  |
//   |  [Touch kalibrieren]  [ Info ] |
//   +--------------------------------+

static void helligkeit_changed(lv_event_t *event)
{
    // Während des Ziehens sofort anzeigen ...
    lv_obj_t *slider = (lv_obj_t *)lv_event_get_target(event);
    einstellungen.helligkeit = (uint8_t)lv_slider_get_value(slider);
    hw_helligkeit(einstellungen.helligkeit);
}

static void helligkeit_released(lv_event_t *event)
{
    // ... aber erst beim Loslassen speichern. Der Flash verträgt
    // nicht beliebig viele Schreibvorgänge.
    hw_einstellungen_speichern();
}

static void timeout_changed(lv_event_t *event)
{
    lv_obj_t *dd = (lv_obj_t *)lv_event_get_target(event);
    einstellungen.timeout_minuten = TIMEOUT_MINUTEN[lv_dropdown_get_selected(dd)];
    hw_einstellungen_speichern();
}

static void farbe_changed(lv_event_t *event)
{
    lv_obj_t *dd = (lv_obj_t *)lv_event_get_target(event);
    einstellungen.button_farbe = (uint8_t)lv_dropdown_get_selected(dd);
    hw_einstellungen_speichern();

    // Seite neu aufbauen, damit die Buttons gleich die neue Farbe haben
    show_geraet();
}

static void kalibrieren_clicked(lv_event_t *event) { show_kalibrieren(); }
static void info_clicked(lv_event_t *event)        { show_info(); }

static void show_geraet()
{
    lv_obj_t *screen = create_page("GERÄT", back_to_einstellungen);

    // Zeilen von oben nach unten, je nachdem was das Board kann
    int y = 58;

    // Helligkeit (nur mit PWM am Hintergrundlicht)
    if (HAT_HELLIGKEIT_REGLER)
    {
        add_text(screen, "Helligkeit", y);
        lv_obj_t *slider = lv_slider_create(screen);
        setze_breite(slider, 150);
        setze_pos(slider, BREITE - 170, y + 4);
        lv_slider_set_range(slider, 10, 100);
        lv_slider_set_value(slider, einstellungen.helligkeit, LV_ANIM_OFF);
        lv_obj_set_style_bg_color(slider, lv_color_hex(button_farbe()), LV_PART_INDICATOR);
        lv_obj_set_style_bg_color(slider, lv_color_hex(button_farbe()), LV_PART_KNOB);
        lv_obj_add_event_cb(slider, helligkeit_changed, LV_EVENT_VALUE_CHANGED, nullptr);
        lv_obj_add_event_cb(slider, helligkeit_released, LV_EVENT_RELEASED, nullptr);
        y += 42;
    }

    // Bildschirm-Timeout
    int timeout_index = 0;
    for (int i = 0; i < ANZAHL_VON(TIMEOUT_MINUTEN); i++)
    {
        if (TIMEOUT_MINUTEN[i] == einstellungen.timeout_minuten)
        {
            timeout_index = i;
        }
    }
    add_text(screen, "Bildschirm aus", y);
    add_dropdown(screen, y, TIMEOUT_TEXTE, timeout_index, timeout_changed);
    y += 42;

    // Button-Farbe: Auswahlliste aus den Farbnamen zusammenbauen
    static char farb_texte[100];
    farb_texte[0] = '\0';
    for (int i = 0; i < ANZAHL_VON(BUTTON_FARBEN); i++)
    {
        if (i > 0) strncat(farb_texte, "\n", sizeof(farb_texte) - strlen(farb_texte) - 1);
        strncat(farb_texte, BUTTON_FARBEN[i].name, sizeof(farb_texte) - strlen(farb_texte) - 1);
    }
    add_text(screen, "Button-Farbe", y);
    add_dropdown(screen, y, farb_texte,
                 einstellungen.button_farbe % ANZAHL_VON(BUTTON_FARBEN), farbe_changed);

    // Unten: Touch kalibrieren (nur resistiver Touch) und Info
    if (HAT_TOUCH_KALIBRIERUNG)
    {
        create_button(screen, "Touch kalibrieren", 10, HOEHE - 52, 175, 42, kalibrieren_clicked);
        create_button(screen, "Info", BREITE - 125, HOEHE - 52, 115, 42, info_clicked);
    }
    else
    {
        create_button(screen, "Info", (BREITE - 160) / 2, HOEHE - 52, 160, 42, info_clicked);
    }

    show_screen(screen);
}


// ============================================================
// TOUCH KALIBRIEREN
// ============================================================
//
// Zwei Kreuze nacheinander antippen. Aus den Rohwerten an diesen
// zwei bekannten Stellen wird ausgerechnet, welcher Rohwert zum
// linken/rechten und oberen/unteren Rand gehört.
//
// Das funktioniert auch, wenn der Touch gerade völlig daneben
// liegt, weil die Rohwerte direkt vom Touch-Controller kommen
// (hw_touch_roh) und nicht über die alte Umrechnung.
//
// Nur für den resistiven Touch des CYD. Die Kreuze stehen
// deshalb in echten Pixeln, nicht in Punkten.

static const int ZIEL_X[2] = { 60, 260 };
static const int ZIEL_Y[2] = { 70, 180 };

static lv_timer_t *kal_timer   = nullptr;
static lv_obj_t   *kal_kreuz   = nullptr;
static lv_obj_t   *kal_text    = nullptr;
static int         kal_schritt = 0;      // 0 = erstes Kreuz, 1 = zweites, 2 = fertig
static long        kal_summe_x, kal_summe_y;
static int         kal_anzahl;
static bool        kal_gedrueckt;
static int         kal_roh_x[2], kal_roh_y[2];

static const lv_point_precise_t KREUZ_H[] = { { 0, 15 }, { 30, 15 } };
static const lv_point_precise_t KREUZ_V[] = { { 15, 0 }, { 15, 30 } };


static void kal_kreuz_setzen()
{
    lv_obj_set_pos(kal_kreuz, ZIEL_X[kal_schritt] - 15, ZIEL_Y[kal_schritt] - 15);
}


static void kal_fertig_clicked(lv_event_t *event) { show_geraet(); }


static void kal_auswerten()
{
    // Rohwerte pro Pixel zwischen den beiden Kreuzen
    float x_pro_pixel = (float)(kal_roh_x[1] - kal_roh_x[0]) / (ZIEL_X[1] - ZIEL_X[0]);
    float y_pro_pixel = (float)(kal_roh_y[1] - kal_roh_y[0]) / (ZIEL_Y[1] - ZIEL_Y[0]);

    // Zu kleiner Unterschied: wahrscheinlich zweimal dieselbe Stelle
    // getroffen oder der Touch reagiert nicht richtig
    if ((x_pro_pixel > -1.0f && x_pro_pixel < 1.0f) ||
        (y_pro_pixel > -1.0f && y_pro_pixel < 1.0f))
    {
        lv_label_set_text(kal_text, "Das hat nicht geklappt.\nBitte noch einmal.");
        kal_schritt = 0;
        kal_kreuz_setzen();
        return;
    }

    // Auf die Bildschirmränder hochrechnen
    einstellungen.touch_x_min = (int16_t)(kal_roh_x[0] - ZIEL_X[0] * x_pro_pixel);
    einstellungen.touch_x_max = (int16_t)(kal_roh_x[0] + (SCREEN_W - 1 - ZIEL_X[0]) * x_pro_pixel);
    einstellungen.touch_y_min = (int16_t)(kal_roh_y[0] - ZIEL_Y[0] * y_pro_pixel);
    einstellungen.touch_y_max = (int16_t)(kal_roh_y[0] + (SCREEN_H - 1 - ZIEL_Y[0]) * y_pro_pixel);
    hw_einstellungen_speichern();

    kal_schritt = 2;
    lv_obj_add_flag(kal_kreuz, LV_OBJ_FLAG_HIDDEN);
    lv_label_set_text(kal_text, "Fertig! Der Touch ist kalibriert.");

    lv_obj_t *screen = lv_obj_get_screen(kal_text);
    create_button(screen, "OK", (BREITE - 120) / 2, HOEHE - 60, 120, 45,
                  kal_fertig_clicked);
}


// Läuft alle 30 ms, solange die Kalibrier-Seite offen ist
static void kal_timer_cb(lv_timer_t *timer)
{
    if (kal_schritt > 1)
    {
        return;
    }

    int x, y;
    if (hw_touch_roh(x, y))
    {
        // Solange der Finger drückt: Werte aufsummieren,
        // daraus wird später der Mittelwert
        kal_summe_x += x;
        kal_summe_y += y;
        kal_anzahl++;
        kal_gedrueckt = true;
        return;
    }

    if (!kal_gedrueckt)
    {
        return;
    }

    // Finger wurde gerade losgelassen
    kal_gedrueckt = false;
    if (kal_anzahl >= 3)
    {
        kal_roh_x[kal_schritt] = kal_summe_x / kal_anzahl;
        kal_roh_y[kal_schritt] = kal_summe_y / kal_anzahl;
        kal_schritt++;

        if (kal_schritt == 1)
        {
            lv_label_set_text(kal_text, "Jetzt das zweite Kreuz antippen.");
            kal_kreuz_setzen();
        }
        else
        {
            kal_auswerten();
        }
    }
    kal_summe_x = kal_summe_y = 0;
    kal_anzahl = 0;
}


// Wenn die Seite verlassen wird, den Timer wieder entfernen
static void kal_screen_deleted(lv_event_t *event)
{
    if (kal_timer != nullptr)
    {
        lv_timer_delete(kal_timer);
        kal_timer = nullptr;
    }
}


static void show_kalibrieren()
{
    lv_obj_t *screen = create_page("KALIBRIEREN", back_to_geraet);
    lv_obj_add_event_cb(screen, kal_screen_deleted, LV_EVENT_DELETE, nullptr);

    kal_text = lv_label_create(screen);
    lv_label_set_text(kal_text, "Tippe genau auf die Mitte\ndes Kreuzes.");
    lv_obj_set_style_text_align(kal_text, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(kal_text, LV_ALIGN_CENTER, 0, 0);

    // Kreuz: zwei Linien in einem 30 x 30 Feld
    kal_kreuz = lv_obj_create(screen);
    lv_obj_remove_style_all(kal_kreuz);
    lv_obj_set_size(kal_kreuz, 30, 30);
    lv_obj_remove_flag(kal_kreuz, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_t *waagrecht = lv_line_create(kal_kreuz);
    lv_line_set_points(waagrecht, KREUZ_H, 2);
    lv_obj_set_style_line_width(waagrecht, 3, 0);
    lv_obj_set_style_line_color(waagrecht, lv_color_hex(COLOR_HIGHLIGHT), 0);

    lv_obj_t *senkrecht = lv_line_create(kal_kreuz);
    lv_line_set_points(senkrecht, KREUZ_V, 2);
    lv_obj_set_style_line_width(senkrecht, 3, 0);
    lv_obj_set_style_line_color(senkrecht, lv_color_hex(COLOR_HIGHLIGHT), 0);

    kal_schritt   = 0;
    kal_summe_x   = kal_summe_y = 0;
    kal_anzahl    = 0;
    kal_gedrueckt = false;
    kal_kreuz_setzen();

    kal_timer = lv_timer_create(kal_timer_cb, 30, nullptr);

    show_screen(screen);
}


// ============================================================
// INFO
// ============================================================

static void show_info()
{
    lv_obj_t *screen = create_page("INFO", back_to_geraet);

    char akku[64] = "kein Akku";
    if (AKKU_PIN >= 0 && akku_prozent() < 0)
    {
        // Hilft bei der Fehlersuche: Was misst der Pin wirklich?
        // (schon mal AKKU_TEILER gerechnet, wie die echte Akkuspannung)
        uint32_t mv = hw_akku_millivolt();
        snprintf(akku, sizeof(akku), "kein Akku (gemessen %lu,%02lu V)",
                 (unsigned long)(mv / 1000), (unsigned long)(mv % 1000 / 10));
    }
    if (akku_prozent() >= 0)
    {
        uint32_t mv = hw_akku_millivolt();
        snprintf(akku, sizeof(akku), "%d %%  (%lu,%02lu V)", akku_prozent(),
                 (unsigned long)(mv / 1000), (unsigned long)(mv % 1000 / 10));
    }

    // Speicher in MB mit zwei Nachkommastellen (1 MB = 1024 * 1024 Byte)
    uint32_t groesse = hw_programm_groesse();
    uint32_t platz   = hw_programm_platz();
    auto mb_ganz = [](uint32_t b) { return (unsigned long)(b / 1048576); };
    auto mb_rest = [](uint32_t b) { return (unsigned long)(b % 1048576 * 100 / 1048576); };

    char text[820];
    snprintf(text, sizeof(text),
             "Akku: %s\n"
             "Programm: %lu,%02lu / %lu,%02lu MB (%d %%)\n"
             "Freier Arbeitsspeicher: %lu KB\n"
             "Spanisch: %d Vokabeln, %d Sätze,\n"
             "   %d Grammatik-Themen\n"
             "Englisch: %d Vokabeln, %d Sätze,\n"
             "   %d Grammatik-Themen\n"
             "Elektro: %d Bauteile, %d Schnittstellen,\n"
             "   %d Schaltungen, %d OPV, %d MOSFET,\n"
             "   %d Oszi\n"
             "Informatik: %d Karten\n"
             "Python: %d Karten\n"
             "Bash: %d Karten\n"
             "Mikrocontroller: %d Karten\n"
             "Java: %d Karten\n"
             "Gewusst: %d Karteikarten\n"
             "Board: %s\n"
             "LVGL-Version: %d.%d.%d",
             akku,
             mb_ganz(groesse), mb_rest(groesse), mb_ganz(platz), mb_rest(platz),
             platz > 0 ? (int)((uint64_t)groesse * 100 / platz) : 0,
             (unsigned long)(hw_freier_speicher() / 1024),
             anzahl_vokabeln(), anzahl_saetze(), anzahl_grammatik(),
             anzahl_englisch_vokabeln(), anzahl_englisch_saetze(), anzahl_englisch_grammatik(),
             anzahl_bauteile(), anzahl_schnittstellen(), anzahl_schaltungen(),
             anzahl_opv(), anzahl_mosfet(), anzahl_oszi(),
             anzahl_informatik(),
             anzahl_python(),
             anzahl_bash(),
             anzahl_mikrocontroller(),
             anzahl_java(),
             spanisch_anzahl_gewusst() + englisch_anzahl_gewusst() + python_anzahl_gewusst() +
                 bash_anzahl_gewusst() + java_anzahl_gewusst(),
             BOARD_NAME,
             LVGL_VERSION_MAJOR, LVGL_VERSION_MINOR, LVGL_VERSION_PATCH);

    // Der Text ist länger als die Seite: in einen Bereich, den man
    // mit dem Finger nach oben schieben kann
    lv_obj_t *bereich = lv_obj_create(screen);
    lv_obj_remove_style_all(bereich);
    setze_pos(bereich, 15, 44);
    setze_groesse(bereich, BREITE - 20, HOEHE - 48);
    lv_obj_set_scroll_dir(bereich, LV_DIR_VER);
    lv_obj_set_style_bg_color(bereich, lv_color_hex(COLOR_HINT), LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(bereich, LV_OPA_COVER, LV_PART_SCROLLBAR);
    lv_obj_set_style_width(bereich, px(3), LV_PART_SCROLLBAR);

    lv_obj_t *label = lv_label_create(bereich);
    lv_label_set_text(label, text);

    show_screen(screen);
}
