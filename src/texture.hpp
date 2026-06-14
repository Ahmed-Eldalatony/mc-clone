#pragma once
#include <raylib.h>

struct AtlasTile {
    float u0, v0, u1, v1;
};

class TextureAtlas {
public:
    TextureAtlas(int tileSize = 16, int tilesPerRow = 8);
    ~TextureAtlas();

    AtlasTile getTile(int index) const;
    void draw() const;
    Texture2D texture;

private:
    int tileSize;
    int tilesPerRow;
    int atlasSize;

    Color getBlockColor(int blockType, int face);
    void generate();
};
