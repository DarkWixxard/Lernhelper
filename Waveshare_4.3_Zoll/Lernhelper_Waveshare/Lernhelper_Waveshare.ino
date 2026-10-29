// ============================================================
// MEIN LERNGERÄT
// Waveshare ESP32-S3-Touch-LCD-4.3
//
// Display: 4,3", ST7262, 800 x 480 Pixel, RGB-Schnittstelle
// Touch:   kapazitiv, GT911
// Chip:    ESP32-S3 mit 8 MB PSRAM
//
// GUI: LVGL 9
// Benötigte Bibliotheken: lvgl (9.x), ESP32_Display_Panel (1.x)
// (Preferences ist beim ESP32 schon eingebaut)
// Einrichtung: siehe ../DOKUMENTATION.md
//
// Diese Datei kümmert sich nur um die Hardware.
// Die Seiten stehen in den .cpp-Dateien (menu.cpp, spanisch.cpp,
// elektrotechnik.cpp, python.cpp, einstellungen.cpp, ...).
// Diese .cpp-Dateien sind beim CYD-Projekt genau gleich,
// nur board.h und diese .ino-Datei sind anders.
//
// Welches Board verwendet wird, steht in
// esp_panel_board_supported_conf.h (im selben Ordner).
// ============================================================

#include <Arduino.h>
#include <lvgl.h>
#include <esp_display_panel.hpp>  // Display, Touch, Hintergrundlicht
#include <Preferences.h>          // Einstellungen im Flash speichern (eingebaut)
#include <esp_ota_ops.h>          // Größe des Programmbereichs (eingebaut)

#include "screens.h"              // alle Seiten

using namespace esp_panel::board;
using namespace esp_panel::drivers;


// ------------------------------------------------------------
// 1. HARDWARE-OBJEKTE
// ------------------------------------------------------------

// Das Board-Objekt kennt alle Bauteile des Waveshare-Boards.
// Pins, Display-Timing und Touch-Controller kommen aus der
// Board-Konfiguration der Bibliothek, wir müssen sie nicht
// selbst eintragen.
static Board     *board     = nullptr;
static LCD       *lcd       = nullptr;
static Touch     *touch     = nullptr;
static Backlight *backlight = nullptr;

// Speicher für die Einstellungen im Flash
Preferences preferences;

// Bildschirm wegen Timeout abgeschaltet?
static bool bildschirm_aus = false;

// Nach dem Aufwecken den Finger ignorieren, bis er losgelassen
// wird. Sonst würde das Aufwecken gleich einen Button drücken.
static bool beruehrung_ignorieren = false;


// ------------------------------------------------------------
// 2. DISPLAY-BUFFER
// ------------------------------------------------------------

// LVGL zeichnet zuerst in diesen Buffer und schickt ihn dann
// streifenweise ans Display. 40 Zeilen = 800 * 40 * 2 Byte = 64 KB.
//
// In LVGL 9 ist der Buffer ein Byte-Array: Bei 16 Bit Farbtiefe
// (RGB565) braucht jeder Pixel 2 Byte.
constexpr int BUF_LINES = 40;
static uint8_t display_buffer[SCREEN_W * BUF_LINES * 2];


// ============================================================
// 3. DISPLAY AUSGABE
// ============================================================
//
// LVGL ruft diese Funktion auf, wenn ein Bereich des
// Bildschirms neu gezeichnet werden muss.
//
// ============================================================

void display_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    int w = area->x2 - area->x1 + 1;
    int h = area->y2 - area->y1 + 1;

    // Beim RGB-Display kopiert drawBitmap die Pixel direkt in den
    // Bildspeicher im PSRAM. Danach ist der Buffer sofort wieder frei.
    //
    // Anders als beim CYD müssen hier keine Bytes getauscht werden:
    // LVGL und das RGB-Display benutzen dieselbe Reihenfolge.
    lcd->drawBitmap(area->x1, area->y1, w, h, px_map);

    // LVGL mitteilen, dass der Buffer wieder frei ist.
    // Ohne diesen Aufruf wartet LVGL für immer.
    lv_display_flush_ready(disp);
}


// ============================================================
// 4. TOUCHSCREEN
// ============================================================
//
// LVGL fragt regelmäßig: "Wird gerade berührt, und wo?"
//
// Der kapazitive Touch liefert direkt Pixel-Koordinaten.
// Eine Kalibrierung wie beim CYD ist nicht nötig.
//
// ============================================================

void touch_read(lv_indev_t *indev, lv_indev_data_t *data)
{
    TouchPoint point;

    // readPoints(Ziel, maximale Anzahl, Wartezeit)
    // Rückgabe: Anzahl der erkannten Finger
    if (touch == nullptr || touch->readPoints(&point, 1, 0) <= 0)
    {
        beruehrung_ignorieren = false;
        data->state = LV_INDEV_STATE_RELEASED;
        return;
    }

    // Bildschirm war aus: nur aufwecken, nichts antippen
    if (bildschirm_aus)
    {
        bildschirm_aus = false;
        beruehrung_ignorieren = true;
        hw_helligkeit(einstellungen.helligkeit);
        lv_display_trigger_activity(nullptr);  // Timeout neu starten
    }

    if (beruehrung_ignorieren)
    {
        data->state = LV_INDEV_STATE_RELEASED;
        return;
    }

    data->point.x = point.x;
    data->point.y = point.y;
    data->state = LV_INDEV_STATE_PRESSED;
}


// ============================================================
// 5. HARDWARE-FUNKTIONEN FÜR DIE SEITEN
// ============================================================
//
// Die Seiten (z. B. einstellungen.cpp) kennen die Hardware
// nicht. Sie rufen diese Funktionen auf (deklariert in screens.h).

// Das Hintergrundlicht hängt am IO-Expander und kann nur an
// oder aus. Alles über 0 % heißt also: an.
void hw_helligkeit(uint8_t prozent)
{
    if (backlight == nullptr)
    {
        return;
    }

    if (prozent > 0)
    {
        backlight->on();
    }
    else
    {
        backlight->off();
    }
}


// Den Rohwert-Touch gibt es nur beim CYD (für die Kalibrierung)
bool hw_touch_roh(int &x, int &y)
{
    return false;
}


// Akkuspannung in Millivolt. Gemessen wird über den Spannungsteiler
// an AKKU_PIN (siehe board.h), deshalb mal AKKU_TEILER.
// 16 Messungen werden gemittelt, sonst springt die Anzeige.
// analogReadMilliVolts rechnet die Kalibrierung des ESP32 schon ein.
uint32_t hw_akku_millivolt()
{
    if (AKKU_PIN < 0)
    {
        return 0;
    }

    uint32_t summe = 0;
    for (int i = 0; i < 16; i++)
    {
        summe += analogReadMilliVolts(AKKU_PIN);
    }
    return (uint32_t)(summe / 16 * AKKU_TEILER);
}


uint32_t hw_freier_speicher()
{
    return ESP.getFreeHeap();
}


// Wie groß ist das Programm, und wie viel Platz hat es im Flash?
// Der Platz ist die Größe der Partition, in der das Programm läuft
// (hängt vom Partition Scheme in der Arduino IDE ab).
uint32_t hw_programm_groesse()
{
    return ESP.getSketchSize();
}

uint32_t hw_programm_platz()
{
    const esp_partition_t *partition = esp_ota_get_running_partition();
    return partition != nullptr ? partition->size : 0;
}


// Einstellungen als ein Block im Flash ("NVS") speichern
void hw_einstellungen_speichern()
{
    preferences.begin("lernhelper", false);
    preferences.putBytes("einst", &einstellungen, sizeof(einstellungen));
    preferences.end();
}


// Beliebige Daten (z. B. welche Karten gewusst sind) unter einem
// Namen speichern. Die Namen dürfen höchstens 15 Zeichen lang sein.
void hw_daten_speichern(const char *name, const void *daten, size_t laenge)
{
    preferences.begin("lernhelper", false);
    preferences.putBytes(name, daten, laenge);
    preferences.end();
}

// Sind seit dem Speichern neue Karten HINTEN dazugekommen, ist
// das Gespeicherte kürzer: Dann wird es geladen und der Rest mit
// 0 (nicht gewusst) aufgefüllt. So bleibt der Lernfortschritt
// nach einem Update erhalten. Ist das Gespeicherte länger oder
// fehlt es, wird false zurückgegeben.
bool hw_daten_laden(const char *name, void *daten, size_t laenge)
{
    preferences.begin("lernhelper", true);  // true = nur lesen
    size_t gespeichert = preferences.getBytesLength(name);
    bool ok = gespeichert > 0 && gespeichert <= laenge &&
              preferences.getBytes(name, daten, gespeichert) == gespeichert;
    preferences.end();
    if (ok)
    {
        memset((uint8_t *)daten + gespeichert, 0, laenge - gespeichert);
    }
    return ok;
}


// Gespeicherte Einstellungen laden. Passt die Größe oder die
// Version nicht (z. B. nach einem Update), bleiben die
// Standardwerte aus einstellungen.cpp.
static void einstellungen_laden()
{
    Einstellungen gelesen;

    preferences.begin("lernhelper", true);  // true = nur lesen
    bool ok = preferences.getBytesLength("einst") == sizeof(gelesen) &&
              preferences.getBytes("einst", &gelesen, sizeof(gelesen)) == sizeof(gelesen) &&
              gelesen.version == EINSTELLUNGEN_VERSION;
    preferences.end();

    if (ok)
    {
        einstellungen = gelesen;
        Serial.println("Einstellungen geladen.");
    }
    else
    {
        Serial.println("Keine gespeicherten Einstellungen, nehme Standardwerte.");
    }
}


// ============================================================
// 6. SETUP
// ============================================================

static void stop_with_error(const char *message)
{
    Serial.print("FEHLER: ");
    Serial.println(message);

    while (true)
    {
        delay(1000);
    }
}


void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("================================");
    Serial.println("MEIN LERNGERAET");
    Serial.println("ESP32-S3 startet...");
    Serial.println("================================");

    // --- Einstellungen ---------------------------------------
    einstellungen_laden();

    // Zufallsgenerator mit echtem Zufall starten, sonst wären
    // die gemischten Karten nach jedem Start gleich
    srand(esp_random());

    // --- Board -----------------------------------------------
    // init() liest die Konfiguration, begin() startet Display,
    // Touch und Hintergrundlicht.
    board = new Board();

    if (!board->init())
    {
        stop_with_error("Board-Konfiguration ungueltig. "
                        "esp_panel_board_supported_conf.h pruefen.");
    }

    if (!board->begin())
    {
        stop_with_error("Board konnte nicht gestartet werden. "
                        "PSRAM auf 'OPI PSRAM' gestellt?");
    }

    lcd       = board->getLCD();
    touch     = board->getTouch();
    backlight = board->getBacklight();

    if (lcd == nullptr)
    {
        stop_with_error("Kein Display gefunden.");
    }

    if (touch == nullptr)
    {
        Serial.println("WARNUNG: Kein Touch gefunden, nur Anzeige.");
    }

    hw_helligkeit(100);

    // --- LVGL ------------------------------------------------
    lv_init();

    // LVGL braucht eine Zeitquelle für Timer, Animationen und
    // die Touch-Abfrage. millis() liefert die Millisekunden
    // seit dem Start.
    lv_tick_set_cb([]() -> uint32_t { return millis(); });

    lv_display_t *display = lv_display_create(SCREEN_W, SCREEN_H);
    lv_display_set_buffers(
        display,
        display_buffer,
        nullptr,  // kein zweiter Buffer
        sizeof(display_buffer),
        LV_DISPLAY_RENDER_MODE_PARTIAL
    );
    lv_display_set_flush_cb(display, display_flush);

    // Alles ist hier doppelt so groß gezeichnet wie beim CYD
    // (SKALIERUNG in board.h). Damit auch Abstände, Schalter und
    // Schieberegler von LVGL mitwachsen, bekommt das Display die
    // doppelte Punktdichte, und das Aussehen (Theme) wird damit
    // neu berechnet.
    lv_display_set_dpi(display, LV_DPI_DEF * SKALIERUNG);
    lv_display_set_theme(display, lv_theme_default_init(
        display,
        lv_palette_main(LV_PALETTE_BLUE),
        lv_palette_main(LV_PALETTE_RED),
        false,          // helles Theme, wie beim CYD
        FONT_NORMAL));

    lv_indev_t *touch_indev = lv_indev_create();
    lv_indev_set_type(touch_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(touch_indev, touch_read);

    // --- Oberfläche ------------------------------------------
    show_menu();

    Serial.println("GUI wurde gestartet.");
}


// ============================================================
// 7. LOOP
// ============================================================

void loop()
{
    // LVGL verarbeitet Touch, Buttons und Neuzeichnen und sagt
    // uns, wie lange es bis zum nächsten Mal Zeit hat.
    uint32_t wait_ms = lv_timer_handler();

    // Bildschirm-Timeout: LVGL weiß, wie lange niemand mehr
    // getippt hat. Ist das länger als eingestellt, Licht aus.
    // Aufgeweckt wird in touch_read().
    uint32_t timeout_ms = (uint32_t)einstellungen.timeout_minuten * 60UL * 1000UL;
    if (timeout_ms > 0 && !bildschirm_aus &&
        lv_display_get_inactive_time(nullptr) > timeout_ms)
    {
        bildschirm_aus = true;
        hw_helligkeit(0);
    }

    delay(wait_ms < 5 ? wait_ms : 5);
}
