// ============================================================
// MEIN LERNGERÄT
// ESP32-2432S028R ("Cheap Yellow Display")
//
// Display: 2,8" ILI9341, 320 x 240 Pixel (quer), SPI
// Touch:   resistiv, XPT2046, eigener SPI-Bus
// Chip:    ESP32 (ohne PSRAM)
//
// GUI: LVGL 9
// Benötigte Bibliotheken: lvgl (9.x), TFT_eSPI, XPT2046_Touchscreen
// Einrichtung: siehe README.md
//
// Diese Datei kümmert sich nur um die Hardware.
// Die Seiten stehen in menu.cpp, spanisch.cpp und
// elektrotechnik.cpp.
// ============================================================

#include <Arduino.h>
#include <SPI.h>
#include <lvgl.h>
#include <TFT_eSPI.h>             // Display (Pins stehen in User_Setup.h)
#include <XPT2046_Touchscreen.h>  // Touch-Controller

#include "screens.h"               // Menü, Spanisch, Elektrotechnik


// ------------------------------------------------------------
// 1. KONSTANTEN
// ------------------------------------------------------------

// SCREEN_W und SCREEN_H stehen in screens.h

// Pins des Touch-Controllers (fest auf der Platine verdrahtet)
constexpr int TOUCH_CS   = 33;
constexpr int TOUCH_IRQ  = 36;
constexpr int TOUCH_MOSI = 32;
constexpr int TOUCH_MISO = 39;
constexpr int TOUCH_CLK  = 25;

// Hintergrundbeleuchtung
constexpr int BACKLIGHT_PIN = 21;

// Farben umkehren.
//
// Manche CYD-Boards zeigen ab Werk alle Farben invertiert an:
// Der dunkle Hintergrund erscheint weiß, weiße Schrift schwarz
// und rote Buttons türkis. Dann hier true eintragen.
// Ist danach alles invertiert (weißer Hintergrund), auf false stellen.
constexpr bool DISPLAY_INVERTIEREN = true;

// Kalibrierung des resistiven Touchscreens.
//
// Der XPT2046 liefert Rohwerte von ungefähr 0 bis 4095,
// nicht direkt Pixel. Diese Grenzen rechnen wir auf
// 0..319 bzw. 0..239 um.
//
// Wenn Berührungen versetzt ankommen: TOUCH_DEBUG auf true
// setzen, die Ecken antippen und die Rohwerte im seriellen
// Monitor ablesen. Ist eine Achse gespiegelt, einfach MIN
// und MAX dieser Achse vertauschen.
constexpr int TOUCH_X_MIN = 200;
constexpr int TOUCH_X_MAX = 3700;
constexpr int TOUCH_Y_MIN = 240;
constexpr int TOUCH_Y_MAX = 3800;
constexpr bool TOUCH_DEBUG = false;


// ------------------------------------------------------------
// 2. HARDWARE-OBJEKTE
// ------------------------------------------------------------

TFT_eSPI tft;

// Der Touch-Controller hängt an einem eigenen SPI-Bus (VSPI),
// das Display am anderen (HSPI).
SPIClass touch_spi(VSPI);
XPT2046_Touchscreen touchscreen(TOUCH_CS, TOUCH_IRQ);


// ------------------------------------------------------------
// 3. DISPLAY-BUFFER
// ------------------------------------------------------------

// LVGL zeichnet zuerst in diesen Buffer und schickt ihn dann
// stückweise ans Display. 1/10 des Bildschirms reicht völlig.
//
// In LVGL 9 ist der Buffer ein Byte-Array: Bei 16 Bit Farbtiefe
// (RGB565) braucht jeder Pixel 2 Byte.
constexpr int BUF_LINES = SCREEN_H / 10;
static uint8_t display_buffer[SCREEN_W * BUF_LINES * 2];


// ============================================================
// 4. DISPLAY AUSGABE
// ============================================================
//
// LVGL ruft diese Funktion auf, wenn ein Bereich des
// Bildschirms neu gezeichnet werden muss.
//
// ============================================================

void display_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    uint32_t w = area->x2 - area->x1 + 1;
    uint32_t h = area->y2 - area->y1 + 1;

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);

    // LVGL speichert die Pixel im Little-Endian-Format,
    // der ILI9341 erwartet Big-Endian. "true" tauscht die Bytes.
    tft.pushColors((uint16_t *)px_map, w * h, true);

    tft.endWrite();

    // LVGL mitteilen, dass der Buffer wieder frei ist.
    // Ohne diesen Aufruf wartet LVGL für immer.
    lv_display_flush_ready(disp);
}


// ============================================================
// 5. TOUCHSCREEN
// ============================================================
//
// LVGL fragt regelmäßig: "Wird gerade gedrückt, und wo?"
//
// ============================================================

void touch_read(lv_indev_t *indev, lv_indev_data_t *data)
{
    if (!touchscreen.tirqTouched() || !touchscreen.touched())
    {
        data->state = LV_INDEV_STATE_RELEASED;
        return;
    }

    TS_Point p = touchscreen.getPoint();

    if (TOUCH_DEBUG)
    {
        Serial.printf("Touch roh: x=%d y=%d druck=%d\n", p.x, p.y, p.z);
    }

    // Rohwerte in Pixel umrechnen und auf den Bildschirm begrenzen.
    int x = map(p.x, TOUCH_X_MIN, TOUCH_X_MAX, 0, SCREEN_W - 1);
    int y = map(p.y, TOUCH_Y_MIN, TOUCH_Y_MAX, 0, SCREEN_H - 1);

    data->point.x = constrain(x, 0, SCREEN_W - 1);
    data->point.y = constrain(y, 0, SCREEN_H - 1);
    data->state = LV_INDEV_STATE_PRESSED;
}


// ============================================================
// 6. SETUP
// ============================================================

void setup()
{
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("================================");
    Serial.println("MEIN LERNGERAET");
    Serial.println("ESP32 startet...");
    Serial.println("================================");

    // --- Display ---------------------------------------------
    tft.init();
    tft.setRotation(1);  // Querformat: 320 x 240
    tft.invertDisplay(DISPLAY_INVERTIEREN);

    pinMode(BACKLIGHT_PIN, OUTPUT);
    digitalWrite(BACKLIGHT_PIN, HIGH);

    // --- Touch -----------------------------------------------
    touch_spi.begin(TOUCH_CLK, TOUCH_MISO, TOUCH_MOSI, TOUCH_CS);
    touchscreen.begin(touch_spi);
    touchscreen.setRotation(1);  // gleiche Ausrichtung wie das Display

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

    lv_indev_t *touch = lv_indev_create();
    lv_indev_set_type(touch, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(touch, touch_read);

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

    delay(wait_ms < 5 ? wait_ms : 5);
}
