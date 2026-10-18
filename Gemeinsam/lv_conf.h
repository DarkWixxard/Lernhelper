/**
 * lv_conf.h für den Lernhelper (CYD 2,8" und Waveshare 4,3")
 *
 * WOHIN:   In den Ordner "libraries" des Sketchbooks, NEBEN den Ordner "lvgl":
 *
 *            S:\Programmieren\Arduino\libraries\
 *            ├── lvgl\
 *            └── lv_conf.h   <- diese Datei
 *
 * WARUM SO KURZ:
 *   Alles, was hier nicht steht, setzt LVGL automatisch auf seinen
 *   Standardwert. Man muss also nur eintragen, was davon abweicht.
 *   Funktioniert mit allen LVGL-Versionen 9.x.
 */

/* clang-format off */
#if 1 /* 1 = Datei ist aktiv */

#ifndef LV_CONF_H
#define LV_CONF_H

/*====================
   FARBEN
 *====================*/

/* Hier steht absichtlich nichts: LVGL nutzt von sich aus 16 Bit pro
 * Pixel (RGB565), und das passt für beide Displays.
 * (LV_COLOR_DEPTH nicht setzen, ab LVGL 9.6 gibt das eine Warnung.) */

/*====================
   SPEICHER
 *====================*/

/* Arbeitsspeicher für Buttons, Texte, Seiten usw. (64 KB) */
#define LV_MEM_SIZE (64 * 1024U)

/*====================
   SCHRIFTEN
 *====================*/

/* Die Seiten benutzen eigene Schriften (lernfont_*.c, lerncode_*.c im
 * Sketch-Ordner), weil die eingebauten keine Umlaute und Akzente haben.
 * Von den eingebauten wird nur die Standardschrift gebraucht.
 * Eine ältere lv_conf.h, in der 20, 28 und 40 noch auf 1 stehen,
 * funktioniert genauso, sie kostet nur etwas mehr Kompilierzeit. */
#define LV_FONT_MONTSERRAT_14 1   /* Standardschrift */
#define LV_FONT_MONTSERRAT_20 0
#define LV_FONT_MONTSERRAT_28 0
#define LV_FONT_MONTSERRAT_40 0

/* Schrift, die verwendet wird, wenn nichts anderes eingestellt ist */
#define LV_FONT_DEFAULT &lv_font_montserrat_14

#endif /* LV_CONF_H */

#endif /* Datei aktiv */
