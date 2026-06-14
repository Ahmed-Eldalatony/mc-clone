#include "raylib.h"
#include "world.h"
#include "player.h"
#include "raycast.h"
#include "texture.h"
#include "block.h"
#include "noise.h"
#include <cstdio>
#include <cmath>

static const int SCREEN_WIDTH = 1280;
static const int SCREEN_HEIGHT = 720;
static const char* WINDOW_TITLE = "MC Clone - raylib";

static World* world = nullptr;
static Player* player = nullptr;
static BlockType selectedBlock = BlockType::Grass;
static bool cursorLocked = true;
static bool debugMode = false;

void DrawCrosshair() {
    int cx = SCREEN_WIDTH / 2;
    int cy = SCREEN_HEIGHT / 2;
    DrawLine(cx - 10, cy, cx + 10, cy, WHITE);
    DrawLine(cx, cy - 10, cx, cy + 10, WHITE);
}

void DrawHUD() {
    DrawFPS(10, 10);

    if (debugMode) {
        Vector3 pos = player->GetPosition();
        DrawText(TextFormat("Pos: %.1f %.1f %.1f", pos.x, pos.y, pos.z), 10, 40, 16, WHITE);
        DrawText(TextFormat("Chunk: %d %d",
            (int)floorf(pos.x) / CHUNK_SIZE,
            (int)floorf(pos.z) / CHUNK_SIZE), 10, 60, 16, WHITE);
    }

    const char* blockNames[] = {
        "Air","Grass","Dirt","Stone","Sand","Water","Wood","Leaves",
        "Cobblestone","Planks","Glass","Bedrock","Coal","Iron","Gold","Diamond",
        "Snow","Gravel","Brick"
    };

    int selIdx = (int)selectedBlock;
    if (selIdx >= 0 && selIdx < (int)BlockType::BlockTypeCount) {
        DrawText(TextFormat("Selected: %s", blockNames[selIdx]), 10, SCREEN_HEIGHT - 30, 16, WHITE);
    }

    DrawText("WASD:Move Space:Jump LMB:Break RMB:Place 1-9:SelectBlock", 10, SCREEN_HEIGHT - 50, 14, GRAY);
}

void DrawBlockHighlight(const RaycastHit& hit) {
    Vector3 bpos = hit.blockPos;
    float size = 1.002f;
    Vector3 center = {bpos.x + 0.5f, bpos.y + 0.5f, bpos.z + 0.5f};

    DrawCubeWires(center, size, size, size, YELLOW);
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(144);

    TextureAtlas::Get().Init();

    world = new World();
    player = new Player();

    DisableCursor();

    Vector3 spawnPos = {0, 0, 0};
    float spawnHeight = GetTerrainHeight(0, 0);
    spawnPos.y = spawnHeight + 2;
    player->SetPosition(spawnPos);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        if (dt > 0.1f) dt = 0.1f;

        if (IsKeyPressed(KEY_ESCAPE)) {
            cursorLocked = !cursorLocked;
            if (cursorLocked) DisableCursor();
            else EnableCursor();
        }

        if (IsKeyPressed(KEY_F3)) {
            debugMode = !debugMode;
        }

        if (IsKeyPressed(KEY_ONE)) selectedBlock = BlockType::Grass;
        if (IsKeyPressed(KEY_TWO)) selectedBlock = BlockType::Dirt;
        if (IsKeyPressed(KEY_THREE)) selectedBlock = BlockType::Stone;
        if (IsKeyPressed(KEY_FOUR)) selectedBlock = BlockType::Sand;
        if (IsKeyPressed(KEY_FIVE)) selectedBlock = BlockType::Wood;
        if (IsKeyPressed(KEY_SIX)) selectedBlock = BlockType::Leaves;
        if (IsKeyPressed(KEY_SEVEN)) selectedBlock = BlockType::Cobblestone;
        if (IsKeyPressed(KEY_EIGHT)) selectedBlock = BlockType::Planks;
        if (IsKeyPressed(KEY_NINE)) selectedBlock = BlockType::Glass;

        if (IsKeyPressed(KEY_R)) {
            selectedBlock = (BlockType)(((int)selectedBlock + 1) % (int)BlockType::BlockTypeCount);
            if (selectedBlock == BlockType::Air) selectedBlock = BlockType::Grass;
        }

        if (cursorLocked) {
            player->Update(dt);
        }

        world->Update(dt, player->GetPosition());

        Vector3 eyePos = player->GetEyePosition();
        Vector3 dir = player->GetDirection();
        auto hit = Raycast::Cast(eyePos, dir, 8.0f);

        if (hit && cursorLocked) {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                world->SetBlock(hit->blockX, hit->blockY, hit->blockZ, BlockType::Air);
            }
            if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
                int px = hit->blockX + (int)hit->normal.x;
                int py = hit->blockY + (int)hit->normal.y;
                int pz = hit->blockZ + (int)hit->normal.z;
                world->SetBlock(px, py, pz, selectedBlock);
            }
        }

        BeginDrawing();
        ClearBackground({135, 206, 235, 255});

        BeginMode3D(player->GetCamera());

        world->Draw();

        if (hit) {
            DrawBlockHighlight(*hit);
        }

        EndMode3D();

        DrawCrosshair();
        DrawHUD();

        EndDrawing();
    }

    delete player;
    delete world;
    TextureAtlas::Get().Shutdown();
    CloseWindow();

    return 0;
}