#include "block.h"

static const BlockInfo blockInfos[] = {
    {"Air",       false, true,  false, 0.0f, {},{},{}},
    {"Grass",     true,  false, false, 0.6f, {0,0,1,1}, {0,0,1,1}, {0,1,1,2}},
    {"Dirt",      true,  false, false, 0.5f, {0,1,1,2}, {0,1,1,2}, {0,1,1,2}},
    {"Stone",     true,  false, false, 1.5f, {0,2,1,3}, {0,2,1,3}, {0,2,1,3}},
    {"Sand",      true,  false, false, 0.5f, {0,3,1,4}, {0,3,1,4}, {0,3,1,4}},
    {"Water",     false, true,  true,  100.0f,{0,4,1,5},{0,4,1,5},{0,4,1,5}},
    {"Wood",      true,  false, false, 2.0f, {0,5,1,6}, {0,6,1,7}, {0,5,1,6}},
    {"Leaves",    true,  true,  false, 0.2f, {0,7,1,8}, {0,7,1,8}, {0,7,1,8}},
    {"Cobblestone",true, false, false, 2.0f, {0,8,1,9}, {0,8,1,9}, {0,8,1,9}},
    {"Planks",    true,  false, false, 0.6f, {0,9,1,10},{0,9,1,10},{0,9,1,10}},
    {"Glass",     true,  true,  false, 0.3f, {0,10,1,11},{0,10,1,11},{0,10,1,11}},
    {"Bedrock",   true,  false, false, -1.0f,{0,11,1,12},{0,11,1,12},{0,11,1,12}},
    {"CoalOre",   true,  false, false, 3.0f, {0,12,1,13},{0,12,1,13},{0,12,1,13}},
    {"IronOre",   true,  false, false, 3.0f, {0,13,1,14},{0,13,1,14},{0,13,1,14}},
    {"GoldOre",   true,  false, false, 3.0f, {0,14,1,15},{0,14,1,15},{0,14,1,15}},
    {"DiamondOre",true,  false, false, 3.0f, {0,15,1,16},{0,15,1,16},{0,15,1,16}},
    {"Snow",      true,  false, false, 0.2f, {1,0,2,1}, {1,0,2,1}, {1,0,2,1}},
    {"Gravel",    true,  false, false, 0.6f, {1,1,2,2}, {1,1,2,2}, {1,1,2,2}},
    {"Brick",     true,  false, false, 1.5f, {1,2,2,3}, {1,2,2,3}, {1,2,2,3}},
};

const BlockInfo& GetBlockInfo(BlockType type) {
    return blockInfos[static_cast<int>(type)];
}

bool IsBlockSolid(BlockType type) {
    return blockInfos[static_cast<int>(type)].solid;
}

bool IsBlockTransparent(BlockType type) {
    return blockInfos[static_cast<int>(type)].transparent;
}

bool IsBlockLiquid(BlockType type) {
    return blockInfos[static_cast<int>(type)].liquid;
}