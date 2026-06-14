#pragma once
#include <cstdint>
#include <string>
#include <array>

enum class BlockType : uint8_t {
    Air = 0,
    Grass,
    Dirt,
    Stone,
    Sand,
    Water,
    Wood,
    Leaves,
    Cobblestone,
    Planks,
    Glass,
    Bedrock,
    CoalOre,
    IronOre,
    GoldOre,
    DiamondOre,
    Snow,
    Gravel,
    Brick,
    BlockTypeCount
};

struct BlockFace {
    float u0, v0, u1, v1;
};

struct BlockInfo {
    std::string name;
    bool solid;
    bool transparent;
    bool liquid;
    float hardness;
    BlockFace texTop;
    BlockFace texSide;
    BlockFace texBottom;
};

const BlockInfo& GetBlockInfo(BlockType type);
bool IsBlockSolid(BlockType type);
bool IsBlockTransparent(BlockType type);
bool IsBlockLiquid(BlockType type);