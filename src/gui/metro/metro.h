// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include "gui.h"

#define METRO_BLUE 0x0078D4
#define METRO_CYAN 0x35B6FF
extern const lv_font_t *metro_heading, *metro_title, *metro_caption, *metro_status_font, *metro_glyph;
void metro_fonts(void);
lv_theme_t *metro_theme(lv_theme_t *base);
int metro_status_height(void);
lv_obj_t *metro_status_bar(lv_obj_t *parent);
void metro_app(lv_obj_t *button,const char *id,const char *title);
