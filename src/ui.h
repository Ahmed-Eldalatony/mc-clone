#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "player.h"

void ui_init(int width, int height);
void ui_draw_crosshair(void);
void ui_draw_hotbar(Player* player);
void ui_draw_debug(Player* player, int fps);
void ui_cleanup(void);

#endif
