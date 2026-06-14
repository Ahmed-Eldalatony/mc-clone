#pragma once

#include "utils.hpp"
#include <raylib.h>
#include <vector>

class TextureAtlas {
public:
    TextureAtlas();
    ~TextureAtlas();
    
    bool load();
    void unload();
    
    Texture2D getTexture() const { return texture; }
    Rectangle getTextureRect(int blockIndex, int face) const;
    
    void generateProcedural();
    
private:
    Texture2D texture;
    bool loaded;
    
    Color generateBlockColor(int blockIndex, int face);
    void addTexturePattern(Image& atlas, int blockIndex, int face, int offsetX, int offsetY);
};

