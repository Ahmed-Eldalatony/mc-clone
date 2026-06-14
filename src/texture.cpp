#include "texture.h"
#include "raylib.h"
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <cstdint>

TextureAtlas& TextureAtlas::Get() {
    static TextureAtlas instance;
    return instance;
}

void TextureAtlas::Init() {
    if (initialized_) return;
    GenerateAtlas();
    initialized_ = true;
}

void TextureAtlas::Shutdown() {
    if (initialized_ && texture_.id != 0) {
        UnloadTexture(texture_);
        texture_.id = 0;
    }
    initialized_ = false;
}

float TextureAtlas::GetU(int tileIndex) const {
    int col = tileIndex % tilesPerRow_;
    return (float)(col * tileSize_) / (float)atlasSize_;
}

float TextureAtlas::GetV(int tileIndex) const {
    int row = tileIndex / tilesPerRow_;
    return (float)(row * tileSize_) / (float)atlasSize_;
}

int TextureAtlas::GetTileIndex(int row, int col) const {
    return row * tilesPerRow_ + col;
}

void TextureAtlas::GenerateAtlas() {
    Color* pixels = (Color*)RL_CALLOC(atlasSize_ * atlasSize_, sizeof(Color));

    for (int y = 0; y < atlasSize_; y++)
        for (int x = 0; x < atlasSize_; x++)
            pixels[y * atlasSize_ + x] = (Color){255, 0, 255, 255};

    DrawTileGrassTop(pixels, 0, 0);
    DrawTileGrassSide(pixels, 1, 0);
    DrawTileDirt(pixels, 2, 0);
    DrawTileStone(pixels, 3, 0);
    DrawTileSand(pixels, 4, 0);
    DrawTileWater(pixels, 5, 0);
    DrawTileWood(pixels, 6, 0);
    DrawTileLeaves(pixels, 7, 0);
    DrawTileCobblestone(pixels, 8, 0);
    DrawTilePlanks(pixels, 9, 0);
    DrawTileGlass(pixels, 10, 0);
    DrawTileBedrock(pixels, 11, 0);
    DrawTileCoalOre(pixels, 12, 0);
    DrawTileIronOre(pixels, 13, 0);
    DrawTileGoldOre(pixels, 14, 0);
    DrawTileDiamondOre(pixels, 15, 0);
    DrawTileSnow(pixels, 0, 1);
    DrawTileGravel(pixels, 1, 1);
    DrawTileBrick(pixels, 2, 1);

    Image img = { pixels, atlasSize_, atlasSize_, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
    texture_ = LoadTextureFromImage(img);
    SetTextureFilter(texture_, TEXTURE_FILTER_POINT);
    RL_FREE(pixels);
}

void TextureAtlas::SeededNoise(Color* pixels, int ox, int oy, Color base, Color noise, uint32_t seed, float freq) {
    for (int y = 0; y < tileSize_; y++) {
        for (int x = 0; x < tileSize_; x++) {
            uint32_t s = seed + x * 374761393 + y * 668265263;
            s ^= s >> 13; s *= 1274126177; s ^= s >> 16;
            float r = (float)(s & 0xFF) / 255.0f;

            float pattern = sinf(x * freq) * cosf(y * freq) * 0.5f + 0.5f;
            float blend = r * 0.4f + pattern * 0.3f;

            Color* c = &pixels[(oy + y) * atlasSize_ + (ox + x)];
            c->r = (unsigned char)(base.r * (1 - blend) + noise.r * blend);
            c->g = (unsigned char)(base.g * (1 - blend) + noise.g * blend);
            c->b = (unsigned char)(base.b * (1 - blend) + noise.b * blend);
            c->a = 255;
        }
    }
}

void TextureAtlas::DrawTileGrassTop(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {76, 153, 0, 255}, {0, 102, 0, 255}, 12345, 0.7f);
}

void TextureAtlas::DrawTileGrassSide(Color* pixels, int tx, int ty) {
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    int dirtStart = 4;

    SeededNoise(pixels, ox, oy, {76, 153, 0, 255}, {0, 102, 0, 255}, 12345, 0.7f);

    for (int y = dirtStart; y < tileSize_; y++)
        for (int x = 0; x < tileSize_; x++) {
            Color* c = &pixels[(oy + y) * atlasSize_ + (ox + x)];
            c->r = 134; c->g = 96; c->b = 67;
        }
    SeededNoise(pixels, ox, oy + dirtStart, {134, 96, 67, 255}, {100, 70, 40, 255}, 54321, 0.5f);

    for (int x = 0; x < tileSize_; x++) {
        float edge = (float)rand() / RAND_MAX;
        int drop = (edge > 0.5f) ? dirtStart + (rand() % 3) : dirtStart;
        for (int y = dirtStart; y < drop && y < tileSize_; y++) {
            Color* c = &pixels[(oy + y) * atlasSize_ + (ox + x)];
            c->r = 76; c->g = 153; c->b = 0;
        }
    }
}

void TextureAtlas::DrawTileDirt(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {134, 96, 67, 255}, {100, 70, 40, 255}, 54321, 0.5f);
}

void TextureAtlas::DrawTileStone(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {128, 128, 128, 255}, {100, 100, 100, 255}, 98765, 0.6f);
}

void TextureAtlas::DrawTileSand(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {219, 201, 155, 255}, {200, 180, 130, 255}, 11111, 0.4f);
}

void TextureAtlas::DrawTileWater(Color* pixels, int tx, int ty) {
    for (int y = 0; y < tileSize_; y++)
        for (int x = 0; x < tileSize_; x++) {
            Color* c = &pixels[(ty * tileSize_ + y) * atlasSize_ + (tx * tileSize_ + x)];
            c->r = 0; c->g = 50; c->b = 200; c->a = 160;
        }
}

void TextureAtlas::DrawTileWood(Color* pixels, int tx, int ty) {
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    for (int y = 0; y < tileSize_; y++)
        for (int x = 0; x < tileSize_; x++) {
            Color* c = &pixels[(oy + y) * atlasSize_ + (ox + x)];
            float stripe = sinf(y * 0.8f) * 0.3f + 0.7f;
            c->r = (unsigned char)(107 * stripe);
            c->g = (unsigned char)(66 * stripe);
            c->b = (unsigned char)(38 * stripe);
            c->a = 255;
        }
}

void TextureAtlas::DrawTileLeaves(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {30, 120, 30, 255}, {0, 80, 0, 255}, 33333, 0.9f);
}

void TextureAtlas::DrawTileCobblestone(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {120, 120, 120, 255}, {80, 80, 80, 255}, 44444, 0.8f);
}

void TextureAtlas::DrawTilePlanks(Color* pixels, int tx, int ty) {
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    for (int y = 0; y < tileSize_; y++)
        for (int x = 0; x < tileSize_; x++) {
            Color* c = &pixels[(oy + y) * atlasSize_ + (ox + x)];
            float stripe = (sinf(x * 1.2f) * 0.15f + 0.85f);
            c->r = (unsigned char)(180 * stripe);
            c->g = (unsigned char)(140 * stripe);
            c->b = (unsigned char)(90 * stripe);
            c->a = 255;
        }
}

void TextureAtlas::DrawTileGlass(Color* pixels, int tx, int ty) {
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    for (int y = 0; y < tileSize_; y++)
        for (int x = 0; x < tileSize_; x++) {
            Color* c = &pixels[(oy + y) * atlasSize_ + (ox + x)];
            c->r = 200; c->g = 220; c->b = 255; c->a = 64;
            if (x == 0 || x == tileSize_ - 1 || y == 0 || y == tileSize_ - 1) {
                c->r = 180; c->g = 200; c->b = 230; c->a = 200;
            }
        }
}

void TextureAtlas::DrawTileBedrock(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {50, 50, 50, 255}, {20, 20, 20, 255}, 55555, 0.9f);
}

void TextureAtlas::DrawTileCoalOre(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {128, 128, 128, 255}, {100, 100, 100, 255}, 98765, 0.6f);
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    for (int y = 3; y < 13; y += 4)
        for (int x = 3; x < 13; x += 4) {
            uint32_t s = 66666 + x * 17 + y * 31;
            s ^= s >> 13; s *= 1274126177;
            int cx = x + (s % 3);
            int cy = y + ((s >> 4) % 3);
            for (int dy = 0; dy < 2; dy++)
                for (int dx = 0; dx < 2; dx++) {
                    Color* c = &pixels[(oy + cy + dy) * atlasSize_ + (ox + cx + dx)];
                    c->r = 30; c->g = 30; c->b = 30;
                }
        }
}

void TextureAtlas::DrawTileIronOre(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {128, 128, 128, 255}, {100, 100, 100, 255}, 98765, 0.6f);
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    for (int y = 2; y < 14; y += 5)
        for (int x = 2; x < 14; x += 5) {
            uint32_t s = 77777 + x * 13 + y * 29;
            s ^= s >> 13; s *= 1274126177;
            int cx = x + (s % 3);
            int cy = y + ((s >> 4) % 3);
            for (int dy = 0; dy < 2; dy++)
                for (int dx = 0; dx < 2; dx++) {
                    Color* c = &pixels[(oy + cy + dy) * atlasSize_ + (ox + cx + dx)];
                    c->r = 200; c->g = 180; c->b = 150;
                }
        }
}

void TextureAtlas::DrawTileGoldOre(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {128, 128, 128, 255}, {100, 100, 100, 255}, 98765, 0.6f);
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    for (int y = 3; y < 13; y += 4)
        for (int x = 3; x < 13; x += 4) {
            uint32_t s = 88888 + x * 11 + y * 23;
            s ^= s >> 13; s *= 1274126177;
            int cx = x + (s % 2);
            int cy = y + ((s >> 4) % 2);
            Color* c = &pixels[(oy + cy) * atlasSize_ + (ox + cx)];
            c->r = 255; c->g = 215; c->b = 0;
        }
}

void TextureAtlas::DrawTileDiamondOre(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {128, 128, 128, 255}, {100, 100, 100, 255}, 98765, 0.6f);
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    for (int y = 4; y < 12; y += 5)
        for (int x = 4; x < 12; x += 5) {
            uint32_t s = 99999 + x * 7 + y * 19;
            s ^= s >> 13; s *= 1274126177;
            int cx = x + (s % 2);
            int cy = y + ((s >> 4) % 2);
            Color* c = &pixels[(oy + cy) * atlasSize_ + (ox + cx)];
            c->r = 100; c->g = 220; c->b = 255;
        }
}

void TextureAtlas::DrawTileSnow(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {240, 240, 255, 255}, {220, 220, 240, 255}, 12321, 0.3f);
}

void TextureAtlas::DrawTileGravel(Color* pixels, int tx, int ty) {
    SeededNoise(pixels, tx * tileSize_, ty * tileSize_,
        {140, 130, 120, 255}, {110, 100, 90, 255}, 67890, 1.2f);
}

void TextureAtlas::DrawTileBrick(Color* pixels, int tx, int ty) {
    int ox = tx * tileSize_;
    int oy = ty * tileSize_;
    for (int y = 0; y < tileSize_; y++)
        for (int x = 0; x < tileSize_; x++) {
            Color* c = &pixels[(oy + y) * atlasSize_ + (ox + x)];
            int row = y / 4;
            int offset = (row % 2) * 6;
            bool isMortar = (y % 4 == 0) || ((x + offset) % 8 == 0 && y % 4 != 0);
            if (isMortar) {
                c->r = 180; c->g = 170; c->b = 150;
            } else {
                c->r = 160; c->g = 70; c->b = 50;
            }
            c->a = 255;
        }
}