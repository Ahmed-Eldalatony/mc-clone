#ifndef BLOCK_H
#define BLOCK_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    BLOCK_AIR = 0,
    BLOCK_GRASS,
    BLOCK_DIRT,
    BLOCK_STONE,
    BLOCK_WOOD,
    BLOCK_LEAVES,
    BLOCK_SAND,
    BLOCK_WATER,
    BLOCK_BEDROCK,
    BLOCK_COBBLESTONE,
    BLOCK_PLANKS,
    BLOCK_GLASS,
    BLOCK_COUNT
} BlockType;

typedef struct {
    BlockType type;
    const char* name;
    bool solid;
    bool transparent;
    float hardness;
    uint8_t top_texture;
    uint8_t bottom_texture;
    uint8_t side_texture;
} BlockInfo;

void block_init(void);
const BlockInfo* block_get_info(BlockType type);
const char* block_get_name(BlockType type);
bool block_is_solid(BlockType type);
bool block_is_transparent(BlockType type);

#endif
