#include "ui.h"
#include <stdio.h>
#include <math.h>

static int screenWidth;
static int screenHeight;

void ui_init(int width, int height) {
    screenWidth = width;
    screenHeight = height;
}

void ui_draw_crosshair(void) {
    int centerX = screenWidth / 2;
    int centerY = screenHeight / 2;
    int size = 20;
    int thickness = 2;

    DrawRectangle(centerX - size, centerY - thickness, size * 2, thickness * 2, WHITE);
    DrawRectangle(centerX - thickness, centerY - size, thickness * 2, size * 2, WHITE);
}

void ui_draw_hotbar(Player* player) {
    int slotSize = 50;
    int padding = 5;
    int totalWidth = 9 * slotSize + 8 * padding;
    int startX = (screenWidth - totalWidth) / 2;
    int startY = screenHeight - slotSize - 20;

    // Draw hotbar background
    DrawRectangle(startX - 5, startY - 5, totalWidth + 10, slotSize + 10,
        (Color){0, 0, 0, 150});

    // Draw slots
    for (int i = 0; i < 9; i++) {
        int x = startX + i * (slotSize + padding);
        int y = startY;

        // Draw slot background
        Color slotColor = (i == player->hotbarIndex) ?
            (Color){255, 255, 255, 200} :
            (Color){100, 100, 100, 200};
        DrawRectangle(x, y, slotSize, slotSize, slotColor);

        // Draw block icon
        BlockType block = (BlockType)player->hotbar[i];
        const BlockInfo* info = block_get_info(block);

        // Simple colored square for block
        Color blockColor;
        switch (block) {
            case BLOCK_DIRT: blockColor = (Color){139, 90, 43, 255}; break;
            case BLOCK_STONE: blockColor = (Color){128, 128, 128, 255}; break;
            case BLOCK_WOOD: blockColor = (Color){139, 90, 43, 255}; break;
            case BLOCK_PLANKS: blockColor = (Color){180, 140, 70, 255}; break;
            case BLOCK_COBBLESTONE: blockColor = (Color){120, 120, 120, 255}; break;
            case BLOCK_GLASS: blockColor = (Color){200, 220, 255, 128}; break;
            case BLOCK_SAND: blockColor = (Color){210, 180, 100, 255}; break;
            case BLOCK_LEAVES: blockColor = (Color){30, 120, 30, 255}; break;
            case BLOCK_GRASS: blockColor = (Color){76, 153, 0, 255}; break;
            default: blockColor = (Color){200, 200, 200, 255}; break;
        }

        DrawRectangle(x + 5, y + 5, slotSize - 10, slotSize - 10, blockColor);

        // Draw number
        const char* num = TextFormat("%d", i + 1);
        DrawText(num, x + 5, y + 5, 12, WHITE);
    }
}

void ui_draw_debug(Player* player, int fps) {
    int y = 10;
    int lineHeight = 20;
    Color textColor = WHITE;

    DrawText(TextFormat("FPS: %d", fps), 10, y, 20, textColor);
    y += lineHeight;

    DrawText(TextFormat("Position: %.1f, %.1f, %.1f",
        player->position.x, player->position.y, player->position.z),
        10, y, 20, textColor);
    y += lineHeight;

    DrawText(TextFormat("Chunk: %d, %d",
        (int)floor(player->position.x / CHUNK_SIZE),
        (int)floor(player->position.z / CHUNK_SIZE)),
        10, y, 20, textColor);
    y += lineHeight;

    DrawText(TextFormat("On Ground: %s", player->onGround ? "Yes" : "No"),
        10, y, 20, textColor);
    y += lineHeight;

    DrawText(TextFormat("Selected: %s", block_get_name(player->selectedBlock)),
        10, y, 20, textColor);
}

void ui_cleanup(void) {
    // Cleanup if needed
}
