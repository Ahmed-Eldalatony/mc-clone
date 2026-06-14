#pragma once
#include <unordered_map>
#include <cstdint>
#include <vector>
#include <raylib.h>
#include <rlgl.h>
#include "chunk.hpp"
#include "noise.hpp"

struct ChunkKey {
    int x, z;
    bool operator==(const ChunkKey& o) const { return x == o.x && z == o.z; }
};

struct ChunkKeyHash {
    size_t operator()(const ChunkKey& k) const {
        return std::hash<int>()(k.x) ^ (std::hash<int>()(k.z) << 16);
    }
};

class World {
public:
    World(int seed = 42);
    ~World();

    uint8_t getBlock(int x, int y, int z);
    void setBlock(int x, int y, int z, uint8_t type);
    uint8_t getBlockGlobal(int x, int y, int z);
    uint8_t getBlockNeighbor(int cx, int cz, int x, int y, int z);

    void setAtlasTexId(unsigned int id) { atlasTexId = id; }
    void updatePlayerPos(float px, float pz);
    void draw(int playerChunkX, int playerChunkZ);

    void generateChunk(int cx, int cz);
    Chunk* getOrCreateChunk(int cx, int cz);
    Chunk* getChunk(int cx, int cz);

    std::unordered_map<ChunkKey, Chunk*, ChunkKeyHash> chunks;
    SimplexNoise noise;
    int renderDistance;
    unsigned int atlasTexId = 0;
};
