#include "texture.hpp"
#include "block.hpp"
#include <cmath>

TextureAtlas::TextureAtlas(int tileSize, int tilesPerRow)
    : tileSize(tileSize), tilesPerRow(tilesPerRow) {
    atlasSize = tileSize * tilesPerRow;
    generate();
}

TextureAtlas::~TextureAtlas() {
    UnloadTexture(texture);
}

AtlasTile TextureAtlas::getTile(int index) const {
    int x = index % tilesPerRow;
    int y = index / tilesPerRow;
    float inv = 1.0f / tilesPerRow;
    return {
        x * inv, y * inv,
        (x + 1) * inv, (y + 1) * inv
    };
}

static Color tileColors[] = {
    {210, 230, 245, 255},  // 0 snow
    {130, 130, 130, 255},  // 1 stone
    {115, 85, 55, 255},    // 2 dirt
    {105, 120, 60, 255},   // 3 grass_side
    {160, 120, 60, 255},   // 4 wood_top
    {50, 120, 40, 200},    // 5 leaves
    {170, 140, 90, 255},   // 6 planks
    {220, 200, 140, 255},  // 7 sand
    {50, 80, 200, 120},    // 8 water
    {150, 70, 60, 255},    // 9 brick
    {120, 40, 40, 255},    // 10 netherrack
    {30, 20, 50, 255},     // 11 obsidian
    {110, 110, 110, 255},  // 12 cobblestone
    {40, 40, 40, 255},     // 13 bedrock
    {94, 168, 62, 255},    // 14 grass_top
    {100, 70, 30, 255},    // 15 wood_side
};

void TextureAtlas::generate() {
    int numTiles = sizeof(tileColors) / sizeof(tileColors[0]);
    Image image = GenImageColor(atlasSize, atlasSize, {0, 0, 0, 0});

    for (int t = 0; t < numTiles; t++) {
        int tx = t % tilesPerRow;
        int ty = t / tilesPerRow;
        Color base = tileColors[t];

        for (int py = 0; py < tileSize; py++) {
            for (int px = 0; px < tileSize; px++) {
                int x = tx * tileSize + px;
                int y = ty * tileSize + py;
                Color c = base;

                if (t == 15) {
                    float stripe = sinf(py * 3.14159f * 0.3f) * 0.5f + 0.5f;
                    c.r = (unsigned char)(c.r * (0.8f + 0.2f * stripe));
                    c.g = (unsigned char)(c.g * (0.8f + 0.2f * stripe));
                    c.b = (unsigned char)(c.b * (0.8f + 0.2f * stripe));
                }

                if (t == 9) {
                    int bx = px % 8;
                    int by = py % 6;
                    if (by == 5 || bx == 0 || bx == 7) {
                        c = {180, 175, 165, 255};
                    }
                }

                if (t == 12 || t == 11) {
                    float n = sinf(px * 99.9f + py * 77.7f) * 43758.5453f;
                    n = n - floorf(n);
                    c.r = (unsigned char)(c.r * (0.7f + 0.3f * n));
                    c.g = (unsigned char)(c.g * (0.7f + 0.3f * n));
                    c.b = (unsigned char)(c.b * (0.7f + 0.3f * n));
                }

                if (t == 11) {
                    c.r = (unsigned char)fmin(c.r + 20, 255);
                    c.g = (unsigned char)fmin(c.g + 10, 255);
                    c.b = (unsigned char)fmin(c.b + 30, 255);
                }

                ImageDrawPixel(&image, x, y, c);
            }
        }
    }

    texture = LoadTextureFromImage(image);
    UnloadImage(image);
    GenTextureMipmaps(&texture);
    SetTextureFilter(texture, TEXTURE_FILTER_TRILINEAR);
}

void TextureAtlas::draw() const {
    DrawTexture(texture, 0, 0, WHITE);
}
