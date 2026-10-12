// ============================================================
// TFT_eSPI-Konfiguration für das ESP32-2432S028R
// ("Cheap Yellow Display", 2,8", ILI9341)
//
// Diese Datei ersetzt die User_Setup.h im Ordner der
// TFT_eSPI-Bibliothek:
//
//   Arduino/libraries/TFT_eSPI/User_Setup.h
//
// TFT_eSPI liest NICHT die Datei im Sketch-Ordner.
// Nach einem Update der Bibliothek muss sie erneut kopiert werden.
// ============================================================

#define USER_SETUP_INFO "ESP32-2432S028R"

// Display-Treiber.
// Die meisten Boards haben einen ILI9341. Die Variante mit ZWEI
// USB-Buchsen hat oft einen ST7789: dann die erste Zeile
// auskommentieren und die zweite aktivieren.
#define ILI9341_2_DRIVER
// #define ST7789_DRIVER

#define TFT_WIDTH  240
#define TFT_HEIGHT 320

// Falls die Farben invertiert sind (Schwarz erscheint weiß):
// #define TFT_INVERSION_ON
// Falls Rot und Blau vertauscht sind:
// #define TFT_RGB_ORDER TFT_BGR

// Display-Pins (HSPI)
#define TFT_MISO 12
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1

#define TFT_BL   21
#define TFT_BACKLIGHT_ON HIGH

// Das Display nutzt HSPI, damit VSPI für den Touch frei bleibt.
#define USE_HSPI_PORT

// Schriften von TFT_eSPI (werden von LVGL nicht gebraucht,
// schaden aber nicht und helfen bei eigenen Tests)
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define SMOOTH_FONT

#define SPI_FREQUENCY       55000000
#define SPI_READ_FREQUENCY  20000000
#define SPI_TOUCH_FREQUENCY  2500000
