#include "generator.hpp"
#include "chunk.hpp"
#include <cmath>
#include <random>

TerrainGenerator::TerrainGenerator(int seed) : seed(seed) {}

float TerrainGenerator::fade(float t) const {
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

float TerrainGenerator::lerp(float a, float b, float t) const {
    return a + (b - a) * t;
}

float TerrainGenerator::grad(int hash, float x, float y) const {
    int h = hash & 15;
    float u = h < 8 ? x : y;
    float v = h < 4 ? y : (h == 12 || h == 14 ? x : 0);
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

float TerrainGenerator::grad3D(int hash, float x, float y, float z) const {
    int h = hash & 15;
    float u = h < 8 ? x : y;
    float v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

int TerrainGenerator::hash(int x, int y) const {
    int n = x + y * 57;
    n = (n << 13) ^ n;
    return (n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff;
}

int TerrainGenerator::hash3D(int x, int y, int z) const {
    int n = x + y * 57 + z * 131;
    n = (n << 13) ^ n;
    return (n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff;
}

float TerrainGenerator::noise2D(float x, float y) const {
    int X = static_cast<int>(std::floor(x)) & 255;
    int Y = static_cast<int>(std::floor(y)) & 255;
    
    x -= std::floor(x);
    y -= std::floor(y);
    
    float u = fade(x);
    float v = fade(y);
    
    float res = lerp(
        lerp(grad(hash(X, Y), x, y), grad(hash(X + 1, Y), x - 1, y), u),
        lerp(grad(hash(X, Y + 1), x, y - 1), grad(hash(X + 1, Y + 1), x - 1, y - 1), u),
        v
    );
    
    return (res + 1.0f) / 2.0f;
}

float TerrainGenerator::noise2D(float x, float y, int octaves, float persistence) const {
    float total = 0.0f;
    float frequency = 1.0f;
    float amplitude = 1.0f;
    float maxValue = 0.0f;
    
    for (int i = 0; i < octaves; i++) {
        total += noise2D(x * frequency, y * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= 2.0f;
    }
    
    return total / maxValue;
}

float TerrainGenerator::noise3D(float x, float y, float z) const {
    int X = static_cast<int>(std::floor(x)) & 255;
    int Y = static_cast<int>(std::floor(y)) & 255;
    int Z = static_cast<int>(std::floor(z)) & 255;
    
    x -= std::floor(x);
    y -= std::floor(y);
    z -= std::floor(z);
    
    float u = fade(x);
    float v = fade(y);
    float w = fade(z);
    
    float res = lerp(
        lerp(
            lerp(grad3D(hash3D(X, Y, Z), x, y, z), grad3D(hash3D(X + 1, Y, Z), x - 1, y, z), u),
            lerp(grad3D(hash3D(X, Y + 1, Z), x, y - 1, z), grad3D(hash3D(X + 1, Y + 1, Z), x - 1, y - 1, z), u),
            v
        ),
        lerp(
            lerp(grad3D(hash3D(X, Y, Z + 1), x, y, z - 1), grad3D(hash3D(X + 1, Y, Z + 1), x - 1, y, z - 1), u),
            lerp(grad3D(hash3D(X, Y + 1, Z + 1), x, y - 1, z - 1), grad3D(hash3D(X + 1, Y + 1, Z + 1), x - 1, y - 1, z - 1), u),
            v
        ),
        w
    );
    
    return (res + 1.0f) / 2.0f;
}

int TerrainGenerator::getHeight(int x, int z) const {
    float nx = static_cast<float>(x) * 0.01f;
    float nz = static_cast<float>(z) * 0.01f;
    
    float height = noise2D(nx + seed, nz + seed, 8, 0.5f);
    
    // Add some terrain variation
    float detail = noise2D(nx * 2.0f, nz * 2.0f, 4, 0.5f);
    float mountains = noise2D(nx * 0.5f, nz * 0.5f, 2, 0.5f);
    
    // Mix plains, hills, and mountains
    float terrainType = noise2D(nx * 0.3f, nz * 0.3f, 2, 0.5f);
    
    int baseHeight = 64;
    int maxHeight = 128;
    
    if (terrainType > 0.7f) {
        // Mountains
        height = height * 0.8f + mountains * 0.2f;
        baseHeight = 80;
        maxHeight = 200;
    } else if (terrainType > 0.4f) {
        // Hills
        baseHeight = 64;
        maxHeight = 100;
        height = height * 0.6f + detail * 0.4f;
    }
    
    return baseHeight + static_cast<int>(height * (maxHeight - baseHeight));
}

BlockType TerrainGenerator::getBlockAtDepth(int depth, int height, int surfaceHeight) const {
    if (height <= 5) {
        return BLOCK_BEDROCK;
    }
    
    if (depth == 0) {
        if (surfaceHeight > 90) {
            return BLOCK_SNOW;
        } else if (surfaceHeight < 60) {
            return BLOCK_SAND;
        }
        return BLOCK_GRASS;
    }
    
    if (depth <= 3) {
        if (surfaceHeight < 60) {
            return BLOCK_SAND;
        }
        return BLOCK_DIRT;
    }
    
    if (depth <= 6) {
        return BLOCK_DIRT;
    }
    
    // Underground ores
    if (depth > 8) {
        float oreNoise = noise3D(static_cast<float>(height) * 0.1f, 0.0f, 0.0f);
        if (oreNoise > 0.85f) return BLOCK_DIAMOND_ORE;
        if (oreNoise > 0.75f) return BLOCK_GOLD_ORE;
        if (oreNoise > 0.65f) return BLOCK_IRON_ORE;
        if (oreNoise > 0.55f) return BLOCK_COAL_ORE;
    }
    
    return BLOCK_STONE;
}

void TerrainGenerator::fillColumn(int x, int y, int z, Chunk* chunk) {
    if (!chunk) return;
    
    int worldX = chunk->position.x * CHUNK_SIZE + x;
    int worldZ = chunk->position.z * CHUNK_SIZE + z;
    
    int surfaceHeight = getHeight(worldX, worldZ);
    
    for (int cy = 0; cy < CHUNK_HEIGHT; cy++) {
        int worldY = cy;
        
        if (worldY > surfaceHeight) {
            if (worldY < 62) {
                chunk->setBlock(x, cy, z, BLOCK_WATER);
            } else {
                chunk->setBlock(x, cy, z, BLOCK_AIR);
            }
        } else {
            int depth = surfaceHeight - worldY;
            BlockType block = getBlockAtDepth(depth, worldY, surfaceHeight);
            chunk->setBlock(x, cy, z, block);
        }
    }
}

void TerrainGenerator::generateChunk(int cx, int cz, Chunk* chunk) {
    if (!chunk) return;
    
    // Fill all blocks
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            int worldX = cx * CHUNK_SIZE + x;
            int worldZ = cz * CHUNK_SIZE + z;
            int surfaceHeight = getHeight(worldX, worldZ);
            
            for (int y = 0; y < CHUNK_HEIGHT; y++) {
                int worldY = y;
                
                if (worldY > surfaceHeight) {
                    if (worldY < 62) {
                        chunk->setBlock(x, y, z, BLOCK_WATER);
                    } else {
                        chunk->setBlock(x, y, z, BLOCK_AIR);
                    }
                } else {
                    int depth = surfaceHeight - worldY;
                    BlockType block = getBlockAtDepth(depth, worldY, surfaceHeight);
                    chunk->setBlock(x, y, z, block);
                }
            }
        }
    }
    
    // Add trees
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            int worldX = cx * CHUNK_SIZE + x;
            int worldZ = cz * CHUNK_SIZE + z;
            int surfaceHeight = getHeight(worldX, worldZ);
            
            // Tree chance
            float treeNoise = noise2D(worldX * 0.5f, worldZ * 0.5f);
            if (treeNoise > 0.92f && surfaceHeight > 60 && surfaceHeight < 90) {
                // Place tree at surface
                if (surfaceHeight < CHUNK_HEIGHT) {
                    int y = surfaceHeight;
                    // Trunk
                    for (int h = 0; h < 5; h++) {
                        if (y + h < CHUNK_HEIGHT) {
                            chunk->setBlock(x, y + h, z, BLOCK_LOG);
                        }
                    }
                    // Leaves
                    for (int lx = -2; lx <= 2; lx++) {
                        for (int lz = -2; lz <= 2; lz++) {
                            for (int ly = 3; ly <= 5; ly++) {
                                if (x + lx >= 0 && x + lx < CHUNK_SIZE && 
                                    z + lz >= 0 && z + lz < CHUNK_SIZE &&
                                    y + ly < CHUNK_HEIGHT) {
                                    if (std::abs(lx) + std::abs(lz) < 3 || (ly == 5 && lx == 0 && lz == 0)) {
                                        chunk->setBlock(x + lx, y + ly, z + lz, BLOCK_LEAVES);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    // Add caves
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int y = 10; y < CHUNK_HEIGHT; y++) {
            for (int z = 0; z < CHUNK_SIZE; z++) {
                int worldX = cx * CHUNK_SIZE + x;
                int worldZ = cz * CHUNK_SIZE + z;
                
                float caveNoise = noise3D(worldX * 0.05f, y * 0.05f, worldZ * 0.05f);
                if (caveNoise > 0.7f && y > 10) {
                    Block* b = chunk->getBlock(x, y, z);
                    if (b && (b->type == BLOCK_STONE || b->type == BLOCK_DIRT)) {
                        chunk->setBlock(x, y, z, BLOCK_AIR);
                    }
                }
            }
        }
    }
    
    chunk->markDirty();
}
