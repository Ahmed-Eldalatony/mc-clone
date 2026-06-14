#pragma once
#include "block.h"
#include "raylib.h"
#include <array>
#include <cstdint>
#include <unordered_map>

constexpr int CHUNK_SIZE = 16;
constexpr int CHUNK_HEIGHT = 256;
constexpr int CHUNK_SIZE_FLAT = CHUNK_SIZE * CHUNK_SIZE;

struct ChunkCoord {
    int x, z;
    bool operator==(const ChunkCoord& o) const { return x == o.x && z == o.z; }
};

struct ChunkCoordHash {
    size_t operator()(const ChunkCoord& c) const {
        size_t h1 = std::hash<int>()(c.x);
        size_t h2 = std::hash<int>()(c.z);
        return h1 ^ (h2 << 1);
    }
};

class Chunk {
public:
    Chunk(int cx, int cz);
    ~Chunk();

    BlockType GetBlock(int lx, int ly, int lz) const;
    void SetBlock(int lx, int ly, int lz, BlockType type);

    int GetChunkX() const { return cx_; }
    int GetChunkZ() const { return cz_; }

    bool IsDirty() const { return dirty_; }
    void SetDirty(bool d) { dirty_ = d; }

    void BuildMesh();
    void Draw() const;

    void SetNeighbor(int dir, Chunk* neighbor);
    Chunk* GetNeighbor(int dir) const;

private:
    int cx_, cz_;
    bool dirty_ = true;
    std::array<BlockType, CHUNK_SIZE * CHUNK_HEIGHT * CHUNK_SIZE> blocks_;
    Mesh mesh_ = {0};
    Model model_ = {0};
    bool meshUploaded_ = false;

    Chunk* neighbors_[6] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};
};