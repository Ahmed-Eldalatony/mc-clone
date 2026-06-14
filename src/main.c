#include "raylib.h"
#include "block.h"
#include "noise.h"
#include "chunk.h"
#include "world.h"
#include "player.h"
#include "renderer.h"
#include "texture_atlas.h"
#include "ui.h"
#include <stdlib.h>
#include <time.h>

int main(void) {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Minecraft Clone - Raylib");
    SetTargetFPS(60);
    SetExitKey(KEY_F12);
    DisableCursor();

    block_init();
    srand((unsigned int)time(NULL));
    uint32_t seed = (uint32_t)rand();

    World *world = (World*)malloc(sizeof(World));
    world_init(world, seed);

    Player player;
    player_init(&player);

    renderer_init(screenWidth, screenHeight);
    ui_init(screenWidth, screenHeight);

    Texture2D textureAtlas = texture_atlas_create();

    world_update(world, 0, 0);

    float spawnX = 0;
    float spawnZ = 0;
    float spawnY = world_get_height(world, (int)spawnX, (int)spawnZ) + 2;
    player.position = (Vector3){spawnX, spawnY, spawnZ};

    while (!WindowShouldClose()) {
        float delta = GetFrameTime();

        player_handle_input(&player);
        player_update(&player, world, delta);
        world_update(world, player.position.x, player.position.z);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            player_break_block(&player, world);
        }
        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
            player_place_block(&player, world);
        }

        static bool showDebug = true;
        if (IsKeyPressed(KEY_F3)) showDebug = !showDebug;
        if (IsKeyPressed(KEY_ESCAPE)) EnableCursor();

        renderer_draw_player(&player);
        renderer_begin();
        renderer_draw_world(world, textureAtlas);
        renderer_end();

        ui_draw_crosshair();
        ui_draw_hotbar(&player);
        if (showDebug) {
            ui_draw_debug(&player, GetFPS());
        }

        DrawText("WASD: Move | Space: Jump | Shift: Sprint", 10, screenHeight - 60, 20, WHITE);
        DrawText("Left Click: Break | Right Click: Place | 1-9: Select Block", 10, screenHeight - 35, 20, WHITE);
        DrawText("F3: Toggle Debug | F12: Exit", 10, screenHeight - 10, 20, WHITE);
    }

    world_unload(world);
    free(world);
    texture_atlas_unload(textureAtlas);
    renderer_cleanup();
    ui_cleanup();
    CloseWindow();

    return 0;
}
