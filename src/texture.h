#pragma once
#include "raylib.h"
#include <cstdint>

class TextureAtlas {
public:
    static TextureAtlas& Get();
    void Init();
    void Shutdown();

    Texture2D GetTexture() const { return texture_; }
    int GetTileSize() const { return tileSize_; }
    int GetTilesPerRow() const { return tilesPerRow_; }

    float GetU(int tileIndex) const;
    float GetV(int tileIndex) const;
    int GetTileIndex(int row, int col) const;

private:
    TextureAtlas() = default;
    ~TextureAtlas() = default;
    Texture2D texture_ = {0};
    int tileSize_ = 16;
    int tilesPerRow_ = 16;
    int atlasSize_ = 256;
    bool initialized_ = false;

    void GenerateAtlas();
    void DrawTileGrassTop(Color* pixels, int tx, int ty);
    void DrawTileGrassSide(Color* pixels, int tx, int ty);
    void DrawTileDirt(Color* pixels, int tx, int ty);
    void DrawTileStone(Color* pixels, int tx, int ty);
    void DrawTileSand(Color* pixels, int tx, int ty);
    void DrawTileWater(Color* pixels, int tx, int ty);
    void DrawTileWood(Color* pixels, int tx, int ty);
    void DrawTileLeaves(Color* pixels, int tx, int ty);
    void DrawTileCobblestone(Color* pixels, int tx, int ty);
    void DrawTilePlanks(Color* pixels, int tx, int ty);
    void DrawTileGlass(Color* pixels, int tx, int ty);
    void DrawTileBedrock(Color* pixels, int tx, int ty);
    void DrawTileCoalOre(Color* pixels, int tx, int ty);
    void DrawTileIronOre(Color* pixels, int tx, int ty);
    void DrawTileGoldOre(Color* pixels, int tx, int ty);
    void DrawTileDiamondOre(Color* pixels, int tx, int ty);
    void DrawTileSnow(Color* pixels, int tx, int ty);
    void DrawTileGravel(Color* pixels, int tx, int ty);
    void DrawTileBrick(Color* pixels, int tx, int ty);
    void SeededNoise(Color* pixels, int ox, int oy, Color base, Color noise, uint32_t seed, float freq);
};