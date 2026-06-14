#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "world.h"
#include <stdbool.h>

#define PLAYER_HEIGHT 1.8f
#define PLAYER_WIDTH 0.6f
#define PLAYER_SPEED 5.0f
#define PLAYER_SPRINT_SPEED 8.0f
#define PLAYER_JUMP_FORCE 8.0f
#define GRAVITY 20.0f
#define PLAYER_REACH 5.0f

typedef struct {
    Vector3 position;
    Vector3 velocity;
    float yaw;
    float pitch;
    bool onGround;
    bool sprinting;
    BlockType selectedBlock;
    int hotbar[9];
    int hotbarIndex;
} Player;

void player_init(Player* player);
void player_update(Player* player, World* world, float delta);
void player_handle_input(Player* player);
Ray player_get_look_ray(Player* player);
bool player_place_block(Player* player, World* world);
bool player_break_block(Player* player, World* world);

#endif
