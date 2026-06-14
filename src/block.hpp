#pragma once
#include <cstdint>
#include <array>

enum BlockType : uint8_t {
    BLOCK_AIR = 0,
    BLOCK_GRASS,
    BLOCK_DIRT,
    BLOCK_STONE,
    BLOCK_WOOD,
    BLOCK_LEAVES,
    BLOCK_PLANKS,
    BLOCK_SAND,
    BLOCK_WATER,
    BLOCK_BRICK,
    BLOCK_SNOW,
    BLOCK_NETHERRACK,
    BLOCK_OBSIDIAN,
    BLOCK_COBBLESTONE,
    BLOCK_BEDROCK,
    BLOCK_COUNT
};

enum FaceDir : uint8_t {
    FACE_POS_X = 0,
    FACE_NEG_X,
    FACE_POS_Y,
    FACE_NEG_Y,
    FACE_POS_Z,
    FACE_NEG_Z,
    FACE_COUNT
};

struct BlockFaces {
    int top;
    int bottom;
    int front;
    int back;
    int left;
    int right;
};

struct BlockInfo {
    const char* name;
    BlockFaces faces;
    bool transparent;
    bool solid;
    float opacity;
};

extern const std::array<BlockInfo, BLOCK_COUNT> BLOCK_REGISTRY;

inline const BlockInfo& getBlockInfo(BlockType type) {
    return BLOCK_REGISTRY[type];
}
