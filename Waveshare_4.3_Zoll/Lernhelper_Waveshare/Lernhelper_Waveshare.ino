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
// Einrichtung: siehe ../DOKUMENTATION.md
//
// Diese Datei kümmert sich nur um die Hardware.
// Die Seiten stehen in menu.cpp, spanisch.cpp und
// elektrotechnik.cpp.
//
// Welches Board verwendet wird, steht in
// esp_panel_board_supported_conf.h (im selben Ordner).
// ============================================================

#include <Arduino.h>
#include <lvgl.h>
#include <esp_display_panel.hpp>  // Display, Touch, Hintergrundlicht

#include "screens.h"              // Menü, Spanisch, Elektrotechnik

using namespace esp_panel::board;
using namespace esp_panel::drivers;


// ------------------------------------------------------------
// 1. HARDWARE-OBJEKTE
// ------------------------------------------------------------

// Das Board-Objekt kennt alle Bauteile des Waveshare-Boards.
// Pins, Display-Timing und Touch-Controller kommen aus der
// Board-Konfiguration der Bibliothek, wir müssen sie nicht
// selbst eintragen.
static Board *board = nullptr;
static LCD   *lcd   = nullptr;
static Touch *touch = nullptr;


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
    if (touch != nullptr && touch->readPoints(&point, 1, 0) > 0)
    {
        data->point.x = point.x;
        data->point.y = point.y;
        data->state = LV_INDEV_STATE_PRESSED;
    }
    else
    {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}


// ============================================================
// 5. SETUP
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

    lcd   = board->getLCD();
    touch = board->getTouch();

    if (lcd == nullptr)
    {
        stop_with_error("Kein Display gefunden.");
    }

    if (touch == nullptr)
    {
        Serial.println("WARNUNG: Kein Touch gefunden, nur Anzeige.");
    }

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

    lv_indev_t *touch_indev = lv_indev_create();
    lv_indev_set_type(touch_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(touch_indev, touch_read);

    // --- Oberfläche ------------------------------------------
    show_menu();

    Serial.println("GUI wurde gestartet.");
}


// ============================================================
// 6. LOOP
// ============================================================

void loop()
{
    // LVGL verarbeitet Touch, Buttons und Neuzeichnen und sagt
    // uns, wie lange es bis zum nächsten Mal Zeit hat.
    uint32_t wait_ms = lv_timer_handler();

    delay(wait_ms < 5 ? wait_ms : 5);
}
