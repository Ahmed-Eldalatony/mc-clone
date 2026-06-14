#include "texture_atlas.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

static void fill_color(Color* pixels, int x, int y, int w, int h, Color color) {
    for (int py = y; py < y + h; py++) {
        for (int px = x; px < x + w; px++) {
            pixels[py * ATLAS_SIZE + px] = color;
        }
    }
}

static void add_noise(Color* pixels, int x, int y, int w, int h, int amount) {
    for (int py = y; py < y + h; py++) {
        for (int px = x; px < x + w; px++) {
            int noise = (rand() % (amount * 2 + 1)) - amount;
            Color* c = &pixels[py * ATLAS_SIZE + px];
            c->r = (unsigned char)(c->r + noise > 255 ? 255 : (c->r + noise < 0 ? 0 : c->r + noise));
            c->g = (unsigned char)(c->g + noise > 255 ? 255 : (c->g + noise < 0 ? 0 : c->g + noise));
            c->b = (unsigned char)(c->b + noise > 255 ? 255 : (c->b + noise < 0 ? 0 : c->b + noise));
        }
    }
}

static void generate_grass_top(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){76, 153, 0, 255});
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 20);
}

static void generate_grass_side(Color* pixels, int x, int y) {
    // Dirt base
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){139, 90, 43, 255});
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 15);
    // Grass top strip
    fill_color(pixels, x, y, TILE_SIZE, 3, (Color){76, 153, 0, 255});
    add_noise(pixels, x, y, TILE_SIZE, 3, 20);
}

static void generate_dirt(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){139, 90, 43, 255});
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 15);
}

static void generate_stone(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){128, 128, 128, 255});
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 20);
    // Add some darker spots
    for (int i = 0; i < 5; i++) {
        int sx = x + rand() % (TILE_SIZE - 2);
        int sy = y + rand() % (TILE_SIZE - 2);
        fill_color(pixels, sx, sy, 2, 2, (Color){100, 100, 100, 255});
    }
}

static void generate_wood_side(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){139, 90, 43, 255});
    // Add vertical lines
    for (int px = x; px < x + TILE_SIZE; px += 3) {
        for (int py = y; py < y + TILE_SIZE; py++) {
            pixels[py * ATLAS_SIZE + px] = (Color){120, 75, 35, 255};
        }
    }
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 10);
}

static void generate_wood_top(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){139, 90, 43, 255});
    // Add rings
    int cx = x + TILE_SIZE / 2;
    int cy = y + TILE_SIZE / 2;
    for (int r = 2; r < TILE_SIZE / 2; r += 2) {
        for (int angle = 0; angle < 360; angle += 10) {
            int px = cx + (int)(r * cos(angle * 3.14159 / 180));
            int py = cy + (int)(r * sin(angle * 3.14159 / 180));
            if (px >= x && px < x + TILE_SIZE && py >= y && py < y + TILE_SIZE) {
                pixels[py * ATLAS_SIZE + px] = (Color){120, 75, 35, 255};
            }
        }
    }
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 10);
}

static void generate_leaves(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){30, 120, 30, 255});
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 30);
    // Add some darker spots
    for (int i = 0; i < 8; i++) {
        int sx = x + rand() % (TILE_SIZE - 2);
        int sy = y + rand() % (TILE_SIZE - 2);
        fill_color(pixels, sx, sy, 2, 2, (Color){20, 90, 20, 255});
    }
}

static void generate_sand(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){210, 180, 100, 255});
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 15);
}

static void generate_water(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){30, 100, 200, 200});
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 20);
}

static void generate_bedrock(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){50, 50, 50, 255});
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 20);
    // Add some darker spots
    for (int i = 0; i < 10; i++) {
        int sx = x + rand() % (TILE_SIZE - 2);
        int sy = y + rand() % (TILE_SIZE - 2);
        fill_color(pixels, sx, sy, 2, 2, (Color){30, 30, 30, 255});
    }
}

static void generate_cobblestone(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){120, 120, 120, 255});
    // Add cobble pattern
    for (int i = 0; i < 6; i++) {
        int sx = x + rand() % (TILE_SIZE - 4);
        int sy = y + rand() % (TILE_SIZE - 4);
        int sw = 3 + rand() % 4;
        int sh = 3 + rand() % 4;
        fill_color(pixels, sx, sy, sw, sh, (Color){100 + rand() % 40, 100 + rand() % 40, 100 + rand() % 40, 255});
    }
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 15);
}

static void generate_planks(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){180, 140, 70, 255});
    // Add horizontal lines
    for (int py = y; py < y + TILE_SIZE; py += 4) {
        for (int px = x; px < x + TILE_SIZE; px++) {
            pixels[py * ATLAS_SIZE + px] = (Color){150, 110, 50, 255};
        }
    }
    add_noise(pixels, x, y, TILE_SIZE, TILE_SIZE, 10);
}

static void generate_glass(Color* pixels, int x, int y) {
    fill_color(pixels, x, y, TILE_SIZE, TILE_SIZE, (Color){200, 220, 255, 128});
    // Add border
    for (int px = x; px < x + TILE_SIZE; px++) {
        pixels[y * ATLAS_SIZE + px] = (Color){150, 170, 200, 200};
        pixels[(y + TILE_SIZE - 1) * ATLAS_SIZE + px] = (Color){150, 170, 200, 200};
    }
    for (int py = y; py < y + TILE_SIZE; py++) {
        pixels[py * ATLAS_SIZE + x] = (Color){150, 170, 200, 200};
        pixels[py * ATLAS_SIZE + (x + TILE_SIZE - 1)] = (Color){150, 170, 200, 200};
    }
}

Texture2D texture_atlas_create(void) {
    Color* pixels = (Color*)malloc(ATLAS_SIZE * ATLAS_SIZE * sizeof(Color));
    memset(pixels, 0, ATLAS_SIZE * ATLAS_SIZE * sizeof(Color));

    // Generate each tile
    for (int tile = 0; tile < TILE_COUNT; tile++) {
        int tx = (tile % TILES_PER_ROW) * TILE_SIZE;
        int ty = (tile / TILES_PER_ROW) * TILE_SIZE;

        switch (tile) {
            case TILE_GRASS_TOP: generate_grass_top(pixels, tx, ty); break;
            case TILE_GRASS_SIDE: generate_grass_side(pixels, tx, ty); break;
            case TILE_DIRT: generate_dirt(pixels, tx, ty); break;
            case TILE_STONE: generate_stone(pixels, tx, ty); break;
            case TILE_WOOD_SIDE: generate_wood_side(pixels, tx, ty); break;
            case TILE_WOOD_TOP: generate_wood_top(pixels, tx, ty); break;
            case TILE_LEAVES: generate_leaves(pixels, tx, ty); break;
            case TILE_SAND: generate_sand(pixels, tx, ty); break;
            case TILE_WATER: generate_water(pixels, tx, ty); break;
            case TILE_BEDROCK: generate_bedrock(pixels, tx, ty); break;
            case TILE_COBBLESTONE: generate_cobblestone(pixels, tx, ty); break;
            case TILE_PLANKS: generate_planks(pixels, tx, ty); break;
            case TILE_GLASS: generate_glass(pixels, tx, ty); break;
        }
    }

    Image image = {
        .data = pixels,
        .width = ATLAS_SIZE,
        .height = ATLAS_SIZE,
        .mipmaps = 1,
        .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    Texture2D texture = LoadTextureFromImage(image);
    free(pixels);

    return texture;
}

void texture_atlas_unload(Texture2D atlas) {
    UnloadTexture(atlas);
}
