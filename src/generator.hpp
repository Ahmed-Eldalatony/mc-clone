#pragma once

#include "utils.hpp"
#include "block.hpp"
#include <vector>

class TerrainGenerator {
public:
    TerrainGenerator(int seed = 12345);
    
    void generateChunk(int cx, int cz, class Chunk* chunk);
    int getHeight(int x, int z) const;
    
private:
    int seed;
    
    float noise2D(float x, float y) const;
    float noise2D(float x, float y, int octaves, float persistence) const;
    float noise3D(float x, float y, float z) const;
    
    float fade(float t) const;
    float lerp(float a, float b, float t) const;
    float grad(int hash, float x, float y) const;
    float grad3D(int hash, float x, float y, float z) const;
    int hash(int x, int y) const;
    int hash3D(int x, int y, int z) const;
    
    void fillColumn(int x, int y, int z, class Chunk* chunk);
    BlockType getBlockAtDepth(int depth, int height, int surfaceHeight) const;
};

