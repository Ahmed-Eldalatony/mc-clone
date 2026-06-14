#pragma once

#include "utils.hpp"
#include <cstdint>

enum BlockType : uint8_t {
    BLOCK_AIR = 0,
    BLOCK_STONE,
    BLOCK_DIRT,
    BLOCK_GRASS,
    BLOCK_SAND,
    BLOCK_WOOD,
    BLOCK_LEAVES,
    BLOCK_WATER,
    BLOCK_BEDROCK,
    BLOCK_PLANKS,
    BLOCK_GLASS,
    BLOCK_COBBLESTONE,
    BLOCK_COAL_ORE,
    BLOCK_IRON_ORE,
    BLOCK_GOLD_ORE,
    BLOCK_DIAMOND_ORE,
    BLOCK_LOG,
    BLOCK_CRAFTING_TABLE,
    BLOCK_FURNACE,
    BLOCK_TNT,
    BLOCK_MOSSY_COBBLESTONE,
    BLOCK_BRICKS,
    BLOCK_STONE_BRICKS,
    BLOCK_SANDSTONE,
    BLOCK_NETHERRACK,
    BLOCK_SOUL_SAND,
    BLOCK_GLOWSTONE,
    BLOCK_OBSIDIAN,
    BLOCK_ICE,
    BLOCK_SNOW,
    BLOCK_CLAY,
    BLOCK_COUNT
};

enum BlockFace : uint8_t {
    FACE_TOP = 0,
    FACE_BOTTOM,
    FACE_LEFT,
    FACE_RIGHT,
    FACE_FRONT,
    FACE_BACK
};

struct Block {
    BlockType type;
    uint8_t light;
    uint8_t sky;
    
    Block(BlockType t = BLOCK_AIR) : type(t), light(0), sky(15) {}
    
    bool isAir() const { return type == BLOCK_AIR; }
    bool isSolid() const;
    bool isTransparent() const;
    bool isOpaque() const { return isSolid() && !isTransparent(); }
    bool isLiquid() const { return type == BLOCK_WATER; }
    bool isLightSource() const;
    uint8_t getLightValue() const;
    int getTextureIndex(BlockFace face) const;
};

const char* blockTypeName(BlockType type);
