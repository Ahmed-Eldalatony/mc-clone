#include <raylib.h>
#include <rlgl.h>
#include <cmath>
#include <cstdio>
#include <ctime>
#include "block.hpp"
#include "chunk.hpp"
#include "world.hpp"
#include "player.hpp"
#include "raycast.hpp"
#include "texture.hpp"

int main() {
    const int screenWidth = 1280;
    const int screenHeight = 720;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(screenWidth, screenHeight, "Minecraft Clone - raylib");
    HideCursor();
    DisableCursor();
    SetTargetFPS(0);

    TextureAtlas* atlas = new TextureAtlas(16, 8);

    World world(time(0));
    world.setAtlasTexId(atlas->texture.id);
    Player player;
    world.updatePlayerPos(0, 0);
    player.spawn(world);

    int selectedSlot = 0;
    BlockType hotbar[9] = {
        BLOCK_DIRT, BLOCK_STONE, BLOCK_GRASS, BLOCK_PLANKS,
        BLOCK_BRICK, BLOCK_WOOD, BLOCK_SAND, BLOCK_COBBLESTONE, BLOCK_OBSIDIAN
    };

    float breakTimer = 0;
    float breakInterval = 0.25f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        dt = fminf(dt, 0.05f);

        if (IsKeyPressed(KEY_ESCAPE)) {
            if (IsCursorHidden()) {
                EnableCursor();
                ShowCursor();
            } else {
                HideCursor();
                DisableCursor();
            }
        }

        if (IsCursorHidden()) {
            int wheel = GetMouseWheelMove();
            if (wheel > 0) selectedSlot = (selectedSlot - 1 + 9) % 9;
            if (wheel < 0) selectedSlot = (selectedSlot + 1) % 9;
            for (int i = 0; i < 9; i++) {
                if (IsKeyPressed(KEY_ONE + i)) selectedSlot = i;
            }

            player.update(dt, world);
            world.updatePlayerPos(player.position.x, player.position.z);
        }

        Vector3 lookDir;
        player.getLookVector(lookDir);

        Vector3 eyePos = {player.position.x, player.position.y + 1.6f, player.position.z};

        RaycastHit hit;
        auto blockGetter = [&world](int x, int y, int z) -> uint8_t {
            return world.getBlockGlobal(x, y, z);
        };
        bool hitBlock = raycastVoxel(eyePos, lookDir, 8.0f, blockGetter, hit);

        if (hitBlock && IsCursorHidden()) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                breakTimer += dt;
                if (breakTimer >= breakInterval) {
                    world.setBlock(hit.blockX, hit.blockY, hit.blockZ, 0);
                    breakTimer = 0;
                }
            } else {
                breakTimer = 0;
            }

            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                int px = hit.blockX + hit.faceX;
                int py = hit.blockY + hit.faceY;
                int pz = hit.blockZ + hit.faceZ;
                uint8_t existing = world.getBlockGlobal(px, py, pz);
                if (existing == 0) {
                    world.setBlock(px, py, pz, hotbar[selectedSlot]);
                }
            }
        } else {
            breakTimer = 0;
        }

        BeginDrawing();
        ClearBackground({135, 206, 235, 255});

        Camera3D cam = player.getCamera();
        BeginMode3D(cam);

        world.draw((int)floor(player.position.x / CHUNK_SIZE_X),
                   (int)floor(player.position.z / CHUNK_SIZE_Z));

        if (hitBlock && IsCursorHidden()) {
            Vector3 blockPos = {(float)hit.blockX, (float)hit.blockY, (float)hit.blockZ};
            Color outline = {0, 0, 0, 200};
            DrawCubeWiresV(blockPos, {1.005f, 1.005f, 1.005f}, outline);
        }

        EndMode3D();

        DrawRectangle(0, screenHeight - 50, screenWidth, 50, {0, 0, 0, 150});

        for (int i = 0; i < 9; i++) {
            int slotX = screenWidth / 2 - 9 * 25 + i * 50;
            int slotY = screenHeight - 45;

            Color bg = (i == selectedSlot) ? (Color){100, 100, 100, 200} : (Color){50, 50, 50, 150};
            DrawRectangle(slotX, slotY, 46, 46, bg);

            int texIdx = getBlockInfo(hotbar[i]).faces.top;
            AtlasTile tile = atlas->getTile(texIdx);
            float sw = (float)atlas->texture.width;
            float sh = (float)atlas->texture.height;

            Rectangle src = {tile.u0 * sw, tile.v0 * sh, (tile.u1 - tile.u0) * sw, (tile.v1 - tile.v0) * sh};
            Rectangle dst = {(float)slotX + 7, (float)slotY + 7, 32, 32};
            DrawTexturePro(atlas->texture, src, dst, {0,0}, 0, WHITE);

            if (i == selectedSlot) {
                DrawRectangleLines(slotX, slotY, 46, 46, WHITE);
            }
        }

        if (!IsCursorHidden()) {
            DrawText("PAUSED - Press ESC to resume", screenWidth/2 - 120, screenHeight/2, 20, WHITE);
        } else {
            int cx = (int)screenWidth / 2;
            int cy = (int)screenHeight / 2;
            DrawLine(cx - 10, cy, cx + 10, cy, WHITE);
            DrawLine(cx, cy - 10, cx, cy + 10, WHITE);
        }

        DrawFPS(10, 10);

        char posText[64];
        snprintf(posText, 64, "Pos: %.1f %.1f %.1f", player.position.x, player.position.y, player.position.z);
        DrawText(posText, 10, 30, 16, WHITE);

        EndDrawing();
    }

    delete atlas;

    CloseWindow();
    return 0;
}
