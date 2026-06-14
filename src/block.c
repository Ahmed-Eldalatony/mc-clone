#include "block.h"
#include <string.h>

static BlockInfo block_registry[BLOCK_COUNT];

void block_init(void) {
    memset(block_registry, 0, sizeof(block_registry));

    // Air
    block_registry[BLOCK_AIR] = (BlockInfo){
        .type = BLOCK_AIR,
        .name = "Air",
        .solid = false,
        .transparent = true,
        .hardness = 0.0f,
        .top_texture = 0,
        .bottom_texture = 0,
        .side_texture = 0
    };

    // Grass
    block_registry[BLOCK_GRASS] = (BlockInfo){
        .type = BLOCK_GRASS,
        .name = "Grass",
        .solid = true,
        .transparent = false,
        .hardness = 0.6f,
        .top_texture = 0,
        .bottom_texture = 2,
        .side_texture = 1
    };

    // Dirt
    block_registry[BLOCK_DIRT] = (BlockInfo){
        .type = BLOCK_DIRT,
        .name = "Dirt",
        .solid = true,
        .transparent = false,
        .hardness = 0.5f,
        .top_texture = 2,
        .bottom_texture = 2,
        .side_texture = 2
    };

    // Stone
    block_registry[BLOCK_STONE] = (BlockInfo){
        .type = BLOCK_STONE,
        .name = "Stone",
        .solid = true,
        .transparent = false,
        .hardness = 1.5f,
        .top_texture = 3,
        .bottom_texture = 3,
        .side_texture = 3
    };

    // Wood
    block_registry[BLOCK_WOOD] = (BlockInfo){
        .type = BLOCK_WOOD,
        .name = "Wood",
        .solid = true,
        .transparent = false,
        .hardness = 2.0f,
        .top_texture = 5,
        .bottom_texture = 5,
        .side_texture = 4
    };

    // Leaves
    block_registry[BLOCK_LEAVES] = (BlockInfo){
        .type = BLOCK_LEAVES,
        .name = "Leaves",
        .solid = true,
        .transparent = true,
        .hardness = 0.2f,
        .top_texture = 6,
        .bottom_texture = 6,
        .side_texture = 6
    };

    // Sand
    block_registry[BLOCK_SAND] = (BlockInfo){
        .type = BLOCK_SAND,
        .name = "Sand",
        .solid = true,
        .transparent = false,
        .hardness = 0.5f,
        .top_texture = 7,
        .bottom_texture = 7,
        .side_texture = 7
    };

    // Water
    block_registry[BLOCK_WATER] = (BlockInfo){
        .type = BLOCK_WATER,
        .name = "Water",
        .solid = false,
        .transparent = true,
        .hardness = 100.0f,
        .top_texture = 8,
        .bottom_texture = 8,
        .side_texture = 8
    };

    // Bedrock
    block_registry[BLOCK_BEDROCK] = (BlockInfo){
        .type = BLOCK_BEDROCK,
        .name = "Bedrock",
        .solid = true,
        .transparent = false,
        .hardness = -1.0f,
        .top_texture = 9,
        .bottom_texture = 9,
        .side_texture = 9
    };

    // Cobblestone
    block_registry[BLOCK_COBBLESTONE] = (BlockInfo){
        .type = BLOCK_COBBLESTONE,
        .name = "Cobblestone",
        .solid = true,
        .transparent = false,
        .hardness = 2.0f,
        .top_texture = 10,
        .bottom_texture = 10,
        .side_texture = 10
    };

    // Planks
    block_registry[BLOCK_PLANKS] = (BlockInfo){
        .type = BLOCK_PLANKS,
        .name = "Planks",
        .solid = true,
        .transparent = false,
        .hardness = 2.0f,
        .top_texture = 11,
        .bottom_texture = 11,
        .side_texture = 11
    };

    // Glass
    block_registry[BLOCK_GLASS] = (BlockInfo){
        .type = BLOCK_GLASS,
        .name = "Glass",
        .solid = true,
        .transparent = true,
        .hardness = 0.3f,
        .top_texture = 12,
        .bottom_texture = 12,
        .side_texture = 12
    };
}

const BlockInfo* block_get_info(BlockType type) {
    if (type < 0 || type >= BLOCK_COUNT) return &block_registry[BLOCK_AIR];
    return &block_registry[type];
}

const char* block_get_name(BlockType type) {
    return block_get_info(type)->name;
}

bool block_is_solid(BlockType type) {
    return block_get_info(type)->solid;
}

bool block_is_transparent(BlockType type) {
    return block_get_info(type)->transparent;
}
