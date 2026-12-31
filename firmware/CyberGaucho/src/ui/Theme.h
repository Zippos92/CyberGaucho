#ifndef THEME_H
#define THEME_H

#include <lvgl.h>

// Colors shared by every page
#define COLOR_BACKGROUND 0x05090D
#define COLOR_CARD       0x0E1820
#define COLOR_BORDER     0x1B3440
#define COLOR_TRACK      0x1A2A34
#define COLOR_TEXT       0xF2F7F9
#define COLOR_MUTED      0x7F97A3
#define COLOR_CYAN       0x00FFFF
#define COLOR_TEAL       0x00AA99
#define COLOR_BLUE       0x2FA8FF
#define COLOR_GREEN      0x00E070
#define COLOR_AMBER      0xFFA820
#define COLOR_RED        0xFF4060

// Page layout (480x320)
#define HEADER_HEIGHT 38
#define PAGE_MARGIN   10

// Rounded box. Not clickable unless the flag is added.
lv_obj_t* themeCard(lv_obj_t* parent, int x, int y, int width, int height);

lv_obj_t* themeLabel(lv_obj_t* parent, const lv_font_t* font, uint32_t color);

// Thin horizontal bar
lv_obj_t* themeBar(lv_obj_t* parent, int width, uint32_t color);

// Icons drawn with lines: they take the text color of the object
enum Icon { ICON_LOW_BEAM, ICON_BEACON };
lv_obj_t* themeIcon(lv_obj_t* parent, Icon icon);

#endif // THEME_H
