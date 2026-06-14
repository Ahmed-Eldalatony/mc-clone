#pragma once
#include "chunk.h"
#include "player.h"
#include <unordered_map>
#include <vector>
#include <queue>

constexpr int RENDER_DISTANCE = 6;
constexpr int WORLD_SEED = 42;

class World {
public:
    World();
    ~World();

    void Update(float dt, const Vector3& playerPos);
    void Draw() const;

    BlockType GetBlock(int wx, int wy, int wz);
    void SetBlock(int wx, int wy, int wz, BlockType type);

    Chunk* GetChunk(int cx, int cz);
    Chunk* GetOrCreateChunk(int cx, int cz);

    void WorldToChunk(int wx, int wz, int& cx, int& lx, int& lz);
    int GetSeed() const { return seed_; }

private:
    int seed_;
    std::unordered_map<ChunkCoord, Chunk*, ChunkCoordHash> chunks_;
    std::queue<ChunkCoord> buildQueue_;

    void UpdateChunks(const Vector3& playerPos);
    void ProcessBuildQueue(int maxPerFrame);
    void BuildDirtyMeshes();
    void LoadChunk(int cx, int cz);
    void UnloadChunk(int cx, int cz);
    void GenerateTerrain(Chunk& chunk);
    void LinkNeighbors(int cx, int cz);
};