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
// (Preferences ist beim ESP32 schon eingebaut)
// Einrichtung: siehe README.md
//
// Diese Datei kümmert sich nur um die Hardware.
// Die Seiten stehen in den .cpp-Dateien (menu.cpp, spanisch.cpp,
// elektrotechnik.cpp, python.cpp, einstellungen.cpp, ...).
// Diese .cpp-Dateien sind beim Waveshare-Projekt genau gleich,
// nur board.h und diese .ino-Datei sind anders.
// ============================================================

#include <Arduino.h>
#include <SPI.h>
#include <lvgl.h>
#include <TFT_eSPI.h>             // Display (Pins stehen in User_Setup.h)
#include <XPT2046_Touchscreen.h>  // Touch-Controller
#include <Preferences.h>          // Einstellungen im Flash speichern (eingebaut)
#include <esp_ota_ops.h>          // Größe des Programmbereichs (eingebaut)

#include "screens.h"               // alle Seiten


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
// nicht direkt Pixel. Welche Rohwerte zu den Bildschirmrändern
// gehören, steht in den Einstellungen (einstellungen.touch_...)
// und wird unter Einstellungen > Gerät > Touch kalibrieren
// eingemessen.
//
// TOUCH_DEBUG = true gibt die Rohwerte im seriellen Monitor aus.
constexpr bool TOUCH_DEBUG = false;


// ------------------------------------------------------------
// 2. HARDWARE-OBJEKTE
// ------------------------------------------------------------

TFT_eSPI tft;

// Der Touch-Controller hängt an einem eigenen SPI-Bus (VSPI),
// das Display am anderen (HSPI).
SPIClass touch_spi(VSPI);
XPT2046_Touchscreen touchscreen(TOUCH_CS, TOUCH_IRQ);

// Speicher für die Einstellungen im Flash
Preferences preferences;

// Bildschirm wegen Timeout abgeschaltet?
static bool bildschirm_aus = false;

// Nach dem Aufwecken den Finger ignorieren, bis er losgelassen
// wird. Sonst würde das Aufwecken gleich einen Button drücken.
static bool beruehrung_ignorieren = false;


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

    TS_Point p = touchscreen.getPoint();

    if (TOUCH_DEBUG)
    {
        Serial.printf("Touch roh: x=%d y=%d druck=%d\n", p.x, p.y, p.z);
    }

    // Rohwerte in Pixel umrechnen und auf den Bildschirm begrenzen.
    int x = map(p.x, einstellungen.touch_x_min, einstellungen.touch_x_max, 0, SCREEN_W - 1);
    int y = map(p.y, einstellungen.touch_y_min, einstellungen.touch_y_max, 0, SCREEN_H - 1);

    data->point.x = constrain(x, 0, SCREEN_W - 1);
    data->point.y = constrain(y, 0, SCREEN_H - 1);
    data->state = LV_INDEV_STATE_PRESSED;
}


// ============================================================
// 6. HARDWARE-FUNKTIONEN FÜR DIE SEITEN
// ============================================================
//
// Die Seiten (z. B. einstellungen.cpp) kennen die Hardware
// nicht. Sie rufen diese Funktionen auf (deklariert in screens.h).

// Helligkeit per PWM: Das Licht wird sehr schnell an- und
// ausgeschaltet. Je länger es an ist, desto heller wirkt es.
void hw_helligkeit(uint8_t prozent)
{
    uint32_t wert = (uint32_t)prozent * 255 / 100;  // 0..255
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWrite(BACKLIGHT_PIN, wert);
#else
    ledcWrite(0, wert);
#endif
}


bool hw_touch_roh(int &x, int &y)
{
    if (!touchscreen.touched())
    {
        return false;
    }
    TS_Point p = touchscreen.getPoint();
    x = p.x;
    y = p.y;
    return true;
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
// 7. SETUP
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

    // --- Einstellungen ---------------------------------------
    einstellungen_laden();

    // Zufallsgenerator mit echtem Zufall starten, sonst wären
    // die gemischten Karten nach jedem Start gleich
    srand(esp_random());

    // --- Hintergrundlicht per PWM (für die Helligkeit) ------
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(BACKLIGHT_PIN, 5000, 8);  // Pin, 5 kHz, 8 Bit (0..255)
#else
    ledcSetup(0, 5000, 8);               // Kanal 0, 5 kHz, 8 Bit
    ledcAttachPin(BACKLIGHT_PIN, 0);
#endif
    hw_helligkeit(einstellungen.helligkeit);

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
// 8. LOOP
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
