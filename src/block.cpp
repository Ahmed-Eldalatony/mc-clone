#include "block.hpp"

bool Block::isSolid() const {
    switch (type) {
        case BLOCK_AIR:
        case BLOCK_WATER:
        case BLOCK_GLASS:
            return false;
        default:
            return true;
    }
}

bool Block::isTransparent() const {
    switch (type) {
        case BLOCK_AIR:
        case BLOCK_WATER:
        case BLOCK_GLASS:
        case BLOCK_LEAVES:
            return true;
        default:
            return false;
    }
}

bool Block::isLightSource() const {
    switch (type) {
        case BLOCK_GLOWSTONE:
        case BLOCK_TNT:
            return true;
        default:
            return false;
    }
}

uint8_t Block::getLightValue() const {
    switch (type) {
        case BLOCK_GLOWSTONE:
            return 15;
        case BLOCK_TNT:
            return 5;
        default:
            return 0;
    }
}

int Block::getTextureIndex(BlockFace face) const {
    switch (type) {
        case BLOCK_STONE:
            return 0;
        case BLOCK_DIRT:
            return 1;
        case BLOCK_GRASS:
            if (face == FACE_TOP) return 2;
            if (face == FACE_BOTTOM) return 1;
            return 3;
        case BLOCK_SAND:
            return 4;
        case BLOCK_WOOD:
        case BLOCK_PLANKS:
            return 5;
        case BLOCK_LEAVES:
            return 6;
        case BLOCK_WATER:
            return 7;
        case BLOCK_BEDROCK:
            return 8;
        case BLOCK_GLASS:
            return 9;
        case BLOCK_COBBLESTONE:
            return 10;
        case BLOCK_COAL_ORE:
            return 11;
        case BLOCK_IRON_ORE:
            return 12;
        case BLOCK_GOLD_ORE:
            return 13;
        case BLOCK_DIAMOND_ORE:
            return 14;
        case BLOCK_LOG:
            if (face == FACE_TOP || face == FACE_BOTTOM) return 15;
            return 16;
        case BLOCK_CRAFTING_TABLE:
            return 17;
        case BLOCK_FURNACE:
            return 18;
        case BLOCK_TNT:
            return 19;
        case BLOCK_MOSSY_COBBLESTONE:
            return 20;
        case BLOCK_BRICKS:
            return 21;
        case BLOCK_STONE_BRICKS:
            return 22;
        case BLOCK_SANDSTONE:
            return 23;
        case BLOCK_NETHERRACK:
            return 24;
        case BLOCK_SOUL_SAND:
            return 25;
        case BLOCK_GLOWSTONE:
            return 26;
        case BLOCK_OBSIDIAN:
            return 27;
        case BLOCK_ICE:
            return 28;
        case BLOCK_SNOW:
            return 29;
        case BLOCK_CLAY:
            return 30;
        default:
            return 0;
    }
}

const char* blockTypeName(BlockType type) {
    switch (type) {
        case BLOCK_AIR: return "Air";
        case BLOCK_STONE: return "Stone";
        case BLOCK_DIRT: return "Dirt";
        case BLOCK_GRASS: return "Grass";
        case BLOCK_SAND: return "Sand";
        case BLOCK_WOOD: return "Wood";
        case BLOCK_LEAVES: return "Leaves";
        case BLOCK_WATER: return "Water";
        case BLOCK_BEDROCK: return "Bedrock";
        case BLOCK_PLANKS: return "Planks";
        case BLOCK_GLASS: return "Glass";
        case BLOCK_COBBLESTONE: return "Cobblestone";
        case BLOCK_COAL_ORE: return "Coal Ore";
        case BLOCK_IRON_ORE: return "Iron Ore";
        case BLOCK_GOLD_ORE: return "Gold Ore";
        case BLOCK_DIAMOND_ORE: return "Diamond Ore";
        case BLOCK_LOG: return "Log";
        case BLOCK_CRAFTING_TABLE: return "Crafting Table";
        case BLOCK_FURNACE: return "Furnace";
        case BLOCK_TNT: return "TNT";
        case BLOCK_MOSSY_COBBLESTONE: return "Mossy Cobblestone";
        case BLOCK_BRICKS: return "Bricks";
        case BLOCK_STONE_BRICKS: return "Stone Bricks";
        case BLOCK_SANDSTONE: return "Sandstone";
        case BLOCK_NETHERRACK: return "Netherrack";
        case BLOCK_SOUL_SAND: return "Soul Sand";
        case BLOCK_GLOWSTONE: return "Glowstone";
        case BLOCK_OBSIDIAN: return "Obsidian";
        case BLOCK_ICE: return "Ice";
        case BLOCK_SNOW: return "Snow";
        case BLOCK_CLAY: return "Clay";
        default: return "Unknown";
    }
}
