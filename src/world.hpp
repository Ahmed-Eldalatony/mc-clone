#pragma once

#include "chunk.hpp"
#include "generator.hpp"
#include <map>
#include <mutex>
#include <vector>

class World {
public:
    World();
    ~World();
    
    Block* getBlock(int x, int y, int z);
    BlockType getBlockType(int x, int y, int z) const;
    void setBlock(int x, int y, int z, BlockType type);
    bool isBlockSolid(int x, int y, int z) const;
    bool isBlockOpaque(int x, int y, int z) const;
    bool isBlockAir(int x, int y, int z) const;
    
    Chunk* getChunk(int cx, int cz);
    void loadChunk(int cx, int cz);
    void unloadChunk(int cx, int cz);
    void updateChunks(int playerCX, int playerCZ);
    
    int getHighestBlock(int x, int z) const;
    
    const std::map<Vec2Int, std::unique_ptr<Chunk>>& getChunks() const { return chunks; }
    
    void setBlockType(int x, int y, int z, BlockType type);
    
    void saveChunk(int cx, int cz);
    void loadChunkFromDisk(int cx, int cz);
    
private:
    std::map<Vec2Int, std::unique_ptr<Chunk>> chunks;
    std::mutex chunksMutex;
    TerrainGenerator generator;
    
    void generateChunk(int cx, int cz);
    void updateChunkNeighbors(int cx, int cz);
};

