#ifndef TEXTURE_ATLAS_H
#define TEXTURE_ATLAS_H

#include "raylib.h"

#define ATLAS_SIZE 256
#define TILE_SIZE 16
#define TILES_PER_ROW (ATLAS_SIZE / TILE_SIZE)

typedef enum {
    TILE_GRASS_TOP = 0,
    TILE_GRASS_SIDE,
    TILE_DIRT,
    TILE_STONE,
    TILE_WOOD_SIDE,
    TILE_WOOD_TOP,
    TILE_LEAVES,
    TILE_SAND,
    TILE_WATER,
    TILE_BEDROCK,
    TILE_COBBLESTONE,
    TILE_PLANKS,
    TILE_GLASS,
    TILE_COUNT
} TileType;

Texture2D texture_atlas_create(void);
void texture_atlas_unload(Texture2D atlas);

#endif
