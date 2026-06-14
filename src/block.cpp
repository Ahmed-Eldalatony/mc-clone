#include "block.hpp"

const std::array<BlockInfo, BLOCK_COUNT> BLOCK_REGISTRY = {{
    {"Air",       {0,0,0,0,0,0},       true,  false, 0.0f},
    {"Grass",     {14,2,3,3,3,3},      false, true,  1.0f},
    {"Dirt",      {2,2,2,2,2,2},       false, true,  1.0f},
    {"Stone",     {1,1,1,1,1,1},       false, true,  1.0f},
    {"Wood",      {4,4,15,15,15,15},   false, true,  1.0f},
    {"Leaves",    {5,5,5,5,5,5},       true,  true,  0.4f},
    {"Planks",    {6,6,6,6,6,6},       false, true,  1.0f},
    {"Sand",      {7,7,7,7,7,7},       false, true,  1.0f},
    {"Water",     {8,8,8,8,8,8},       true,  false, 0.3f},
    {"Brick",     {9,9,9,9,9,9},       false, true,  1.0f},
    {"Snow",      {0,2,2,2,2,2},       false, true,  1.0f},
    {"Netherrack",{10,10,10,10,10,10}, false, true,  1.0f},
    {"Obsidian",  {11,11,11,11,11,11}, false, true,  1.0f},
    {"Cobblestone",{12,12,12,12,12,12},false, true,  1.0f},
    {"Bedrock",   {13,13,13,13,13,13}, false, true,  1.0f},
}};
