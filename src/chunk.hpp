#pragma once

#include "utils.hpp"
#include "block.hpp"
#include <raylib.h>
#include <vector>
#include <memory>

struct ChunkMesh {
    Mesh mesh;
    bool dirty;
    bool generated;
    
    ChunkMesh() : dirty(true), generated(false) {}
    ~ChunkMesh() {
        if (generated) {
            UnloadMesh(mesh);
        }
    }
};

struct Chunk {
    Vec2Int position;
    std::vector<Block> blocks;
    std::unique_ptr<ChunkMesh> mesh;
    bool loaded;
    bool modified;
    
    Chunk(int cx, int cz);
    ~Chunk();
    
    Block* getBlock(int x, int y, int z);
    const Block* getBlock(int x, int y, int z) const;
    void setBlock(int x, int y, int z, BlockType type);
    void markDirty();
    void buildMesh();
    void unloadMesh();
    
    int getHeightAt(int x, int z) const;
    bool isBlockSolid(int x, int y, int z) const;
    bool isBlockOpaque(int x, int y, int z) const;
    bool isBlockAir(int x, int y, int z) const;
};

