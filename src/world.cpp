#include "world.h"
#include "noise.h"
#include "texture.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>

World* g_world = nullptr;

World::World() : seed_(WORLD_SEED) {
    g_world = this;
}

World::~World() {
    for (auto& [coord, chunk] : chunks_) {
        delete chunk;
    }
    chunks_.clear();
    g_world = nullptr;
}

void World::WorldToChunk(int wx, int wz, int& cx, int& lx, int& lz) {
    cx = (wx >= 0 ? wx : wx - CHUNK_SIZE + 1) / CHUNK_SIZE;
    lx = ((wx % CHUNK_SIZE) + CHUNK_SIZE) % CHUNK_SIZE;
    lz = ((wz % CHUNK_SIZE) + CHUNK_SIZE) % CHUNK_SIZE;
    (void)wz;
    int cz = (wz >= 0 ? wz : wz - CHUNK_SIZE + 1) / CHUNK_SIZE;
    (void)cz;
}

BlockType World::GetBlock(int wx, int wy, int wz) {
    if (wy < 0 || wy >= CHUNK_HEIGHT) return BlockType::Air;
    int cx = (wx >= 0 ? wx : wx - CHUNK_SIZE + 1) / CHUNK_SIZE;
    int cz = (wz >= 0 ? wz : wz - CHUNK_SIZE + 1) / CHUNK_SIZE;
    auto it = chunks_.find({cx, cz});
    if (it == chunks_.end()) return BlockType::Air;
    int lx = ((wx % CHUNK_SIZE) + CHUNK_SIZE) % CHUNK_SIZE;
    int lz = ((wz % CHUNK_SIZE) + CHUNK_SIZE) % CHUNK_SIZE;
    return it->second->GetBlock(lx, wy, lz);
}

void World::SetBlock(int wx, int wy, int wz, BlockType type) {
    if (wy < 0 || wy >= CHUNK_HEIGHT) return;
    int cx = (wx >= 0 ? wx : wx - CHUNK_SIZE + 1) / CHUNK_SIZE;
    int cz = (wz >= 0 ? wz : wz - CHUNK_SIZE + 1) / CHUNK_SIZE;
    auto it = chunks_.find({cx, cz});
    if (it == chunks_.end()) return;
    int lx = ((wx % CHUNK_SIZE) + CHUNK_SIZE) % CHUNK_SIZE;
    int lz = ((wz % CHUNK_SIZE) + CHUNK_SIZE) % CHUNK_SIZE;
    it->second->SetBlock(lx, wy, lz, type);

    if (lx == 0) { auto* n = it->second->GetNeighbor(3); if (n) n->SetDirty(true); }
    if (lx == CHUNK_SIZE - 1) { auto* n = it->second->GetNeighbor(2); if (n) n->SetDirty(true); }
    if (lz == 0) { auto* n = it->second->GetNeighbor(5); if (n) n->SetDirty(true); }
    if (lz == CHUNK_SIZE - 1) { auto* n = it->second->GetNeighbor(4); if (n) n->SetDirty(true); }
}

Chunk* World::GetChunk(int cx, int cz) {
    auto it = chunks_.find({cx, cz});
    if (it == chunks_.end()) return nullptr;
    return it->second;
}

Chunk* World::GetOrCreateChunk(int cx, int cz) {
    auto it = chunks_.find({cx, cz});
    if (it != chunks_.end()) return it->second;
    LoadChunk(cx, cz);
    return chunks_.find({cx, cz})->second;
}

void World::Update(float dt, const Vector3& playerPos) {
    (void)dt;
    UpdateChunks(playerPos);
    ProcessBuildQueue(2);
    BuildDirtyMeshes();
}

void World::BuildDirtyMeshes() {
    bool anyBuilt = true;
    while (anyBuilt) {
        anyBuilt = false;
        for (auto& [coord, chunk] : chunks_) {
            if (chunk->IsDirty()) {
                chunk->BuildMesh();
                anyBuilt = true;
            }
        }
    }
}

void World::Draw() const {
    for (const auto& [coord, chunk] : chunks_) {
        chunk->Draw();
    }
}

void World::UpdateChunks(const Vector3& playerPos) {
    int pcx = (int)floorf(playerPos.x) / CHUNK_SIZE;
    int pcz = (int)floorf(playerPos.z) / CHUNK_SIZE;

    if (floorf(playerPos.x) < 0) pcx--;
    if (floorf(playerPos.z) < 0) pcz--;

    std::vector<ChunkCoord> toLoad;
    for (int dx = -RENDER_DISTANCE; dx <= RENDER_DISTANCE; dx++) {
        for (int dz = -RENDER_DISTANCE; dz <= RENDER_DISTANCE; dz++) {
            if (dx * dx + dz * dz > RENDER_DISTANCE * RENDER_DISTANCE) continue;
            int cx = pcx + dx;
            int cz = pcz + dz;
            if (chunks_.find({cx, cz}) == chunks_.end()) {
                toLoad.push_back({cx, cz});
            }
        }
    }

    std::sort(toLoad.begin(), toLoad.end(), [&](const ChunkCoord& a, const ChunkCoord& b) {
        float da = (a.x - pcx) * (a.x - pcx) + (a.z - pcz) * (a.z - pcz);
        float db = (b.x - pcx) * (b.x - pcx) + (b.z - pcz) * (b.z - pcz);
        return da < db;
    });

    for (auto& coord : toLoad) {
        buildQueue_.push(coord);
    }

    std::vector<ChunkCoord> toRemove;
    for (auto& [coord, chunk] : chunks_) {
        float dx = (coord.x - pcx);
        float dz = (coord.z - pcz);
        if (dx * dx + dz * dz > (RENDER_DISTANCE + 2) * (RENDER_DISTANCE + 2)) {
            toRemove.push_back(coord);
        }
    }

    for (auto& coord : toRemove) {
        UnloadChunk(coord.x, coord.z);
    }
}

void World::ProcessBuildQueue(int maxPerFrame) {
    int processed = 0;
    while (!buildQueue_.empty() && processed < maxPerFrame) {
        ChunkCoord coord = buildQueue_.front();
        buildQueue_.pop();
        if (chunks_.find(coord) != chunks_.end()) continue;
        LoadChunk(coord.x, coord.z);
        processed++;
    }
}

void World::LoadChunk(int cx, int cz) {
    if (chunks_.find({cx, cz}) != chunks_.end()) return;

    Chunk* chunk = new Chunk(cx, cz);
    GenerateTerrain(*chunk);
    chunk->SetDirty(true);
    chunks_[{cx, cz}] = chunk;

    LinkNeighbors(cx, cz);
}

void World::UnloadChunk(int cx, int cz) {
    auto it = chunks_.find({cx, cz});
    if (it == chunks_.end()) return;

    Chunk* chunk = it->second;

    if (chunk->GetNeighbor(0)) chunk->GetNeighbor(0)->SetNeighbor(1, nullptr);
    if (chunk->GetNeighbor(1)) chunk->GetNeighbor(1)->SetNeighbor(0, nullptr);
    if (chunk->GetNeighbor(2)) chunk->GetNeighbor(2)->SetNeighbor(3, nullptr);
    if (chunk->GetNeighbor(3)) chunk->GetNeighbor(3)->SetNeighbor(2, nullptr);
    if (chunk->GetNeighbor(3)) chunk->GetNeighbor(3)->SetDirty(true);
    if (chunk->GetNeighbor(2)) chunk->GetNeighbor(2)->SetDirty(true);
    if (chunk->GetNeighbor(4)) chunk->GetNeighbor(4)->SetNeighbor(5, nullptr);
    if (chunk->GetNeighbor(5)) chunk->GetNeighbor(5)->SetNeighbor(4, nullptr);

    delete chunk;
    chunks_.erase(it);
}

void World::GenerateTerrain(Chunk& chunk) {
    int cx = chunk.GetChunkX();
    int cz = chunk.GetChunkZ();

    for (int lx = 0; lx < CHUNK_SIZE; lx++) {
        for (int lz = 0; lz < CHUNK_SIZE; lz++) {
            int wx = cx * CHUNK_SIZE + lx;
            int wz = cz * CHUNK_SIZE + lz;
            float heightF = GetTerrainHeight(wx, wz);
            int height = (int)floorf(heightF);
            height = Clamp(height, 1, CHUNK_HEIGHT - 2);

            chunk.SetBlock(lx, 0, lz, BlockType::Bedrock);

            for (int y = 1; y < height - 4; y++) {
                chunk.SetBlock(lx, y, lz, BlockType::Stone);
            }

            float biome = biomeNoise.OctaveNoise2D(wx * 0.005f, wz * 0.005f, 3, 0.5f);

            if (biome < -0.3f) {
                for (int y = height - 4; y < height; y++)
                    chunk.SetBlock(lx, y, lz, BlockType::Sand);
            } else {
                if (height > 60) {
                    for (int y = height - 4; y < height; y++)
                        chunk.SetBlock(lx, y, lz, BlockType::Stone);
                    chunk.SetBlock(lx, height, lz, BlockType::Snow);
                } else if (height > 50) {
                    for (int y = height - 4; y < height; y++)
                        chunk.SetBlock(lx, y, lz, BlockType::Stone);
                    chunk.SetBlock(lx, height, lz, BlockType::Stone);
                } else {
                    for (int y = height - 4; y < height; y++)
                        chunk.SetBlock(lx, y, lz, BlockType::Dirt);
                    chunk.SetBlock(lx, height, lz, BlockType::Grass);
                }
            }

            if (height < 32) {
                int waterLevel = 32;
                for (int y = height + 1; y <= waterLevel; y++) {
                    chunk.SetBlock(lx, y, lz, BlockType::Water);
                }
            }

            float caveN = caveNoise.OctaveNoise3D(wx * 0.05f, 10 * 0.05f, wz * 0.05f, 2, 0.5f);
            if (caveN > 0.6f && height > 5) {
                chunk.SetBlock(lx, height - 3, lz, BlockType::Air);
                chunk.SetBlock(lx, height - 2, lz, BlockType::Air);
            }

            if (biome > 0.1f && height > 33 && height < 58) {
                float treeN = terrainNoise.Noise2D(wx * 0.8f, wz * 0.8f);
                if (treeN > 0.7f && lx > 2 && lx < CHUNK_SIZE - 3 && lz > 2 && lz < CHUNK_SIZE - 3) {
                    int treeHeight = 4 + (int)((treeN - 0.7f) * 10) % 3;
                    for (int ty = 1; ty <= treeHeight; ty++) {
                        chunk.SetBlock(lx, height + ty, lz, BlockType::Wood);
                    }
                    for (int dy = -1; dy <= 2; dy++) {
                        int radius = dy < 1 ? 2 : 1;
                        for (int dx = -radius; dx <= radius; dx++) {
                            for (int ddz = -radius; ddz <= radius; ddz++) {
                                if (dx == 0 && ddz == 0 && dy < 2) continue;
                                int leafY = height + treeHeight + dy;
                                int leafX = lx + dx;
                                int leafZ = lz + ddz;
                                if (leafX >= 0 && leafX < CHUNK_SIZE && leafZ >= 0 && leafZ < CHUNK_SIZE && leafY < CHUNK_HEIGHT) {
                                    if (chunk.GetBlock(leafX, leafY, leafZ) == BlockType::Air) {
                                        chunk.SetBlock(leafX, leafY, leafZ, BlockType::Leaves);
                                    }
                                }
                            }
                        }
                    }
                }
            }

            for (int y = 1; y < height - 4; y++) {
                float oreN = caveNoise.Noise3D(wx * 0.1f + y * 0.1f, y * 0.1f, wz * 0.1f);
                if (oreN > 0.85f && y < 20) {
                    chunk.SetBlock(lx, y, lz, BlockType::DiamondOre);
                } else if (oreN > 0.8f && y < 40) {
                    chunk.SetBlock(lx, y, lz, BlockType::GoldOre);
                } else if (oreN > 0.75f && y < 60) {
                    chunk.SetBlock(lx, y, lz, BlockType::IronOre);
                } else if (oreN > 0.7f) {
                    chunk.SetBlock(lx, y, lz, BlockType::CoalOre);
                }
            }
        }
    }
}

void World::LinkNeighbors(int cx, int cz) {
    auto it = chunks_.find({cx, cz});
    if (it == chunks_.end()) return;
    Chunk* chunk = it->second;

    static const int dx[] = {0, 0, 1, -1, 0, 0};
    static const int dz[] = {0, 0, 0, 0, 1, -1};
    static const int faceDir[] = {0, 1, 2, 3, 4, 5};

    auto link = [&](int dir, int ncx, int ncz) {
        auto nit = chunks_.find({ncx, ncz});
        if (nit != chunks_.end()) {
            chunk->SetNeighbor(faceDir[dir], nit->second);
            static const int opposite[] = {1, 0, 3, 2, 5, 4};
            nit->second->SetNeighbor(opposite[dir], chunk);
            nit->second->SetDirty(true);
        }
    };

    link(4, cx + 1, cz);
    link(5, cx - 1, cz);
    link(2, cx, cz + 1);
    link(3, cx, cz - 1);
}