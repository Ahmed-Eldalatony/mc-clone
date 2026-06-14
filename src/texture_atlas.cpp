#include "texture_atlas.hpp"
#include "block.hpp"

TextureAtlas::TextureAtlas() : texture({0}), loaded(false) {}

TextureAtlas::~TextureAtlas() {
    unload();
}

bool TextureAtlas::load() {
    if (loaded) return true;
    
    generateProcedural();
    
    loaded = true;
    return true;
}

void TextureAtlas::unload() {
    if (loaded) {
        UnloadTexture(texture);
        loaded = false;
    }
}

Rectangle TextureAtlas::getTextureRect(int blockIndex, int face) const {
    if (!loaded) return Rectangle{0, 0, 0, 0};
    
    int index = blockIndex * 6 + face;
    int texPerRow = texture.width / BLOCK_TEXTURE_SIZE;
    
    int x = (index % texPerRow) * BLOCK_TEXTURE_SIZE;
    int y = (index / texPerRow) * BLOCK_TEXTURE_SIZE;
    
    return Rectangle{
        static_cast<float>(x),
        static_cast<float>(y),
        static_cast<float>(BLOCK_TEXTURE_SIZE),
        static_cast<float>(BLOCK_TEXTURE_SIZE)
    };
}

Color TextureAtlas::generateBlockColor(int blockIndex, int face) {
    switch (blockIndex) {
        case 0:  // Stone
            return Color{128, 128, 128, 255};
        case 1:  // Dirt
            return Color{134, 96, 67, 255};
        case 2:  // Grass top
            return Color{100, 180, 80, 255};
        case 3:  // Grass side
            return Color{100, 160, 70, 255};
        case 4:  // Sand
            return Color{210, 200, 150, 255};
        case 5:  // Wood/Planks
            return Color{160, 130, 80, 255};
        case 6:  // Leaves
            return Color{60, 140, 50, 200};
        case 7:  // Water
            return Color{60, 120, 200, 180};
        case 8:  // Bedrock
            return Color{50, 50, 50, 255};
        case 9:  // Glass
            return Color{200, 220, 240, 100};
        case 10: // Cobblestone
            return Color{110, 110, 110, 255};
        case 11: // Coal Ore
            return Color{80, 80, 80, 255};
        case 12: // Iron Ore
            return Color{180, 160, 140, 255};
        case 13: // Gold Ore
            return Color{210, 190, 80, 255};
        case 14: // Diamond Ore
            return Color{80, 200, 210, 255};
        case 15: // Log top
            return Color{140, 110, 60, 255};
        case 16: // Log side
            return Color{130, 100, 50, 255};
        case 17: // Crafting Table
            return Color{160, 120, 70, 255};
        case 18: // Furnace
            return Color{100, 100, 100, 255};
        case 19: // TNT
            return Color{220, 80, 60, 255};
        case 20: // Mossy Cobblestone
            return Color{90, 120, 90, 255};
        case 21: // Bricks
            return Color{160, 70, 60, 255};
        case 22: // Stone Bricks
            return Color{120, 120, 120, 255};
        case 23: // Sandstone
            return Color{200, 180, 130, 255};
        case 24: // Netherrack
            return Color{140, 60, 50, 255};
        case 25: // Soul Sand
            return Color{80, 60, 50, 255};
        case 26: // Glowstone
            return Color{255, 220, 150, 255};
        case 27: // Obsidian
            return Color{30, 20, 40, 255};
        case 28: // Ice
            return Color{180, 220, 255, 200};
        case 29: // Snow
            return Color{240, 250, 255, 255};
        case 30: // Clay
            return Color{160, 170, 180, 255};
        default:
            return Color{255, 0, 255, 255};
    }
}

void TextureAtlas::addTexturePattern(Image& atlas, int blockIndex, int face, int offsetX, int offsetY) {
    Color baseColor = generateBlockColor(blockIndex, face);
    
    for (int y = 0; y < BLOCK_TEXTURE_SIZE; y++) {
        for (int x = 0; x < BLOCK_TEXTURE_SIZE; x++) {
            // Add noise
            float noise = static_cast<float>(rand()) / RAND_MAX * 0.2f - 0.1f;
            Color c = baseColor;
            c.r = static_cast<unsigned char>(clamp(c.r + noise * 255.0f, 0, 255));
            c.g = static_cast<unsigned char>(clamp(c.g + noise * 255.0f, 0, 255));
            c.b = static_cast<unsigned char>(clamp(c.b + noise * 255.0f, 0, 255));
            
            // Add border for some blocks
            if (blockIndex == 21 || blockIndex == 22) { // Bricks, Stone Bricks
                if (x == 0 || x == BLOCK_TEXTURE_SIZE - 1 || y == 0 || y == BLOCK_TEXTURE_SIZE - 1) {
                    c.r = static_cast<unsigned char>(c.r * 0.8f);
                    c.g = static_cast<unsigned char>(c.g * 0.8f);
                    c.b = static_cast<unsigned char>(c.b * 0.8f);
                }
            }
            
            // Add ore spots
            if (blockIndex >= 11 && blockIndex <= 14) { // Ores
                float oreSpot = static_cast<float>(rand()) / RAND_MAX;
                if (oreSpot > 0.9f) {
                    Color oreColor = generateBlockColor(blockIndex, face);
                    c = oreColor;
                    c.r = static_cast<unsigned char>(clamp(c.r + 40, 0, 255));
                    c.g = static_cast<unsigned char>(clamp(c.g + 40, 0, 255));
                    c.b = static_cast<unsigned char>(clamp(c.b + 40, 0, 255));
                }
            }
            
            ImageDrawPixel(&atlas, offsetX + x, offsetY + y, c);
        }
    }
}

void TextureAtlas::generateProcedural() {
    int texCount = 31 * 6; // 31 blocks, 6 faces each
    int texPerRow = TEXTURE_ATLAS_SIZE / BLOCK_TEXTURE_SIZE;
    int rows = (texCount + texPerRow - 1) / texPerRow;
    
    int atlasWidth = TEXTURE_ATLAS_SIZE;
    int atlasHeight = rows * BLOCK_TEXTURE_SIZE;
    
    Image atlas = GenImageColor(atlasWidth, atlasHeight, MAGENTA);
    
    for (int i = 0; i < texCount; i++) {
        int blockIndex = i / 6;
        int face = i % 6;
        
        int x = (i % texPerRow) * BLOCK_TEXTURE_SIZE;
        int y = (i / texPerRow) * BLOCK_TEXTURE_SIZE;
        
        addTexturePattern(atlas, blockIndex, face, x, y);
    }
    
    texture = LoadTextureFromImage(atlas);
    GenTextureMipmaps(&texture);
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    UnloadImage(atlas);
}
