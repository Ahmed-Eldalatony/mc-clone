#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "player.h"
#include "world.h"

void renderer_init(int width, int height);
void renderer_begin(void);
void renderer_end(void);
void renderer_draw_world(World* world, Texture2D texture);
void renderer_draw_player(Player* player);
void renderer_draw_sky(void);
void renderer_cleanup(void);

#endif
