# Lernhelper

Ein Lerngerät mit Touch-Menü auf dem **ESP32-2432S028R** („Cheap Yellow Display“).

**Ausführliche Dokumentation:** [DOKUMENTATION.md](DOKUMENTATION.md)

| | |
|---|---|
| Chip | ESP32 (WROOM-32, 4 MB Flash, kein PSRAM) |
| Display | 2,8", 320 × 240, ILI9341 über SPI |
| Touch | resistiv, XPT2046 |
| GUI | LVGL 9 |

## Einrichtung (Arduino IDE)

### 1. Board

- Boardverwalter: **esp32** von Espressif installieren
- Board: **ESP32 Dev Module**

### 2. Bibliotheken

Über den Bibliotheksverwalter installieren:

- **lvgl** (Version 9.x)
- **TFT_eSPI** (Bodmer)
- **XPT2046_Touchscreen** (Paul Stoffregen)

### 3. TFT_eSPI konfigurieren

`Lernhelper/User_Setup.h` aus diesem Repo nach
`Arduino/libraries/TFT_eSPI/User_Setup.h` kopieren und die vorhandene Datei ersetzen.

### 4. LVGL konfigurieren

1. `Arduino/libraries/lvgl/lv_conf_template.h` nach `Arduino/libraries/lv_conf.h` kopieren.
   Die Datei liegt also **neben** dem Ordner `lvgl`, nicht darin.
2. In `lv_conf.h` ändern:

```c
#if 1                          /* ganz oben: war "#if 0" */

#define LV_COLOR_DEPTH 16

#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_20 1  /* für den Titel */
```

### 5. Hochladen

`Lernhelper/Lernhelper.ino` öffnen und hochladen. Der serielle Monitor läuft mit 115200 Baud.

## Fehlersuche

| Problem | Lösung |
|---|---|
| Bildschirm bleibt weiß oder schwarz | `User_Setup.h` wirklich in den TFT_eSPI-Ordner kopiert? Beim Board mit zwei USB-Buchsen `ST7789_DRIVER` statt `ILI9341_2_DRIVER` verwenden. |
| Farben invertiert oder Rot/Blau vertauscht | In `User_Setup.h` `TFT_INVERSION_ON` bzw. `TFT_RGB_ORDER TFT_BGR` aktivieren. |
| Touch trifft daneben oder ist gespiegelt | In `Lernhelper.ino` `TOUCH_DEBUG = true` setzen, Ecken antippen und die Rohwerte ablesen. Damit `TOUCH_X_MIN/MAX` und `TOUCH_Y_MIN/MAX` anpassen. Ist eine Achse gespiegelt, MIN und MAX dieser Achse vertauschen. |
| Absturz direkt beim Start | Mit dem esp32-Boardpaket 2.0.17 statt 3.x probieren. TFT_eSPI hat mit manchen 3.x-Versionen Probleme. |
| `lv_font_montserrat_20` nicht gefunden | `LV_FONT_MONTSERRAT_20` in `lv_conf.h` auf `1` setzen. |
