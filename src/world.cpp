#include "world.hpp"
#include "block.hpp"
#include "noise.hpp"
#include <cmath>
#include <algorithm>
#include <vector>

World::World(int seed)
    : noise(seed), renderDistance(8) {
}

World::~World() {
    for (auto& pair : chunks) {
        delete pair.second;
    }
    chunks.clear();
}

Chunk* World::getChunk(int cx, int cz) {
    auto it = chunks.find({cx, cz});
    if (it != chunks.end()) return it->second;
    return nullptr;
}

Chunk* World::getOrCreateChunk(int cx, int cz) {
    auto* c = getChunk(cx, cz);
    if (!c) {
        c = new Chunk(cx, cz);
        chunks[{cx, cz}] = c;
    }
    return c;
}

uint8_t World::getBlock(int x, int y, int z) {
    int cx = (int)floor((float)x / CHUNK_SIZE_X);
    int cz = (int)floor((float)z / CHUNK_SIZE_Z);
    int lx = x - cx * CHUNK_SIZE_X;
    int lz = z - cz * CHUNK_SIZE_Z;
    if (lx < 0) { lx += CHUNK_SIZE_X; cx--; }
    if (lz < 0) { lz += CHUNK_SIZE_Z; cz--; }

    auto* chunk = getChunk(cx, cz);
    if (!chunk) return 0;
    return chunk->getBlock(lx, y, lz);
}

void World::setBlock(int x, int y, int z, uint8_t type) {
    int cx = (int)floor((float)x / CHUNK_SIZE_X);
    int cz = (int)floor((float)z / CHUNK_SIZE_Z);
    int lx = x - cx * CHUNK_SIZE_X;
    int lz = z - cz * CHUNK_SIZE_Z;
    if (lx < 0) { lx += CHUNK_SIZE_X; cx--; }
    if (lz < 0) { lz += CHUNK_SIZE_Z; cz--; }

    auto* chunk = getChunk(cx, cz);
    if (!chunk) {
        chunk = getOrCreateChunk(cx, cz);
        chunk->generated = true;
    }
    chunk->setBlock(lx, y, lz, type);

    if (lx == 0) { auto* n = getChunk(cx-1, cz); if(n) n->dirty = true; }
    if (lx == CHUNK_SIZE_X-1) { auto* n = getChunk(cx+1, cz); if(n) n->dirty = true; }
    if (lz == 0) { auto* n = getChunk(cx, cz-1); if(n) n->dirty = true; }
    if (lz == CHUNK_SIZE_Z-1) { auto* n = getChunk(cx, cz+1); if(n) n->dirty = true; }
}

uint8_t World::getBlockGlobal(int x, int y, int z) {
    return getBlock(x, y, z);
}

uint8_t World::getBlockNeighbor(int cx, int cz, int x, int y, int z) {
    if (x >= 0 && x < CHUNK_SIZE_X && z >= 0 && z < CHUNK_SIZE_Z) {
        auto* chunk = getChunk(cx, cz);
        if (chunk && chunk->inBounds(x, y, z)) {
            return chunk->getBlock(x, y, z);
        }
    }
    int gx = cx * CHUNK_SIZE_X + x;
    int gz = cz * CHUNK_SIZE_Z + z;
    return getBlock(gx, y, gz);
}

void World::generateChunk(int cx, int cz) {
    auto* chunk = getOrCreateChunk(cx, cz);
    if (chunk->generated) return;

    for (int x = 0; x < CHUNK_SIZE_X; x++) {
        for (int z = 0; z < CHUNK_SIZE_Z; z++) {
            int gx = cx * CHUNK_SIZE_X + x;
            int gz = cz * CHUNK_SIZE_Z + z;

            double elevation = noise.octave2D(gx * 0.03, gz * 0.03, 4, 0.5);
            double detail = noise.octave2D(gx * 0.1, gz * 0.1, 3, 0.4);
            int height = (int)(32 + elevation * 15 + detail * 5);
            height = std::clamp(height, 1, CHUNK_SIZE_Y - 1);

            bool beach = false;
            if (height < 6) {
                height = 4;
                beach = true;
            }

            for (int y = 0; y < CHUNK_SIZE_Y; y++) {
                uint8_t block = BLOCK_AIR;
                if (y == 0) {
                    block = BLOCK_BEDROCK;
                } else if (y < height - 4) {
                    block = BLOCK_STONE;
                } else if (y < height - 1) {
                    block = BLOCK_STONE;
                } else if (y < height) {
                    block = BLOCK_DIRT;
                } else if (y == height) {
                    if (beach) {
                        block = BLOCK_SAND;
                    } else if (height > 40) {
                        block = BLOCK_SNOW;
                    } else {
                        block = BLOCK_GRASS;
                    }
                }

                if (y <= 4 && y >= height && y < 4) {
                    block = BLOCK_WATER;
                }

                if (beach && y <= 4) {
                    if (y == 4 && y > height) block = BLOCK_AIR;
                    if (y < height) block = BLOCK_SAND;
                }

                chunk->setBlock(x, y, z, block);
            }

            if (!beach && height > 30 && height < 48) {
                if (rand() % 100 < 3) {
                    int treeHeight = 4 + rand() % 3;
                    for (int ty = 1; ty <= treeHeight; ty++) {
                        if (height + ty < CHUNK_SIZE_Y)
                            chunk->setBlock(x, height + ty, z, BLOCK_WOOD);
                    }
                    for (int lx = -2; lx <= 2; lx++) {
                        for (int lz = -2; lz <= 2; lz++) {
                            for (int ly = 0; ly <= 2; ly++) {
                                int bx = x + lx;
                                int bz = z + lz;
                                int by = height + treeHeight + ly;
                                if (bx >= 0 && bx < CHUNK_SIZE_X && bz >= 0 && bz < CHUNK_SIZE_Z && by < CHUNK_SIZE_Y) {
                                    if (abs(lx) == 2 && abs(lz) == 2 && (rand() % 3)) continue;
                                    if (by > height + treeHeight && abs(lx) < 2 && abs(lz) < 2 && (rand() % 2)) continue;
                                    if (bx == x && bz == z && by < height + treeHeight + 2) continue;
                                    chunk->setBlock(bx, by, bz, BLOCK_LEAVES);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    chunk->generated = true;
    chunk->dirty = true;
}

void World::updatePlayerPos(float px, float pz) {
    int pcx = (int)floor(px / CHUNK_SIZE_X);
    int pcz = (int)floor(pz / CHUNK_SIZE_Z);

    for (int dx = -renderDistance; dx <= renderDistance; dx++) {
        for (int dz = -renderDistance; dz <= renderDistance; dz++) {
            if (dx*dx + dz*dz <= renderDistance * renderDistance + 2) {
                int cx = pcx + dx;
                int cz = pcz + dz;
                auto* chunk = getChunk(cx, cz);
                if (!chunk) {
                    generateChunk(cx, cz);
                }
            }
        }
    }

    std::vector<ChunkKey> toRemove;
    for (auto& pair : chunks) {
        int dx = abs(pair.first.x - pcx);
        int dz = abs(pair.first.z - pcz);
        if (dx > renderDistance + 4 || dz > renderDistance + 4) {
            toRemove.push_back(pair.first);
        }
    }
    for (auto& key : toRemove) {
        delete chunks[key];
        chunks.erase(key);
    }
}

void World::draw(int playerChunkX, int playerChunkZ) {
    for (auto& pair : chunks) {
        auto* chunk = pair.second;
        int dx = abs(pair.first.x - playerChunkX);
        int dz = abs(pair.first.z - playerChunkZ);
        if (dx > renderDistance + 2 || dz > renderDistance + 2) continue;

        if (chunk->dirty) {
            chunk->buildMesh([this](int cx, int cz, int x, int y, int z) -> uint8_t {
                return this->getBlockNeighbor(cx, cz, x, y, z);
            });
            chunk->uploadMesh(atlasTexId);
        }

        Vector3 pos = {
            (float)(pair.first.x * CHUNK_SIZE_X),
            0,
            (float)(pair.first.z * CHUNK_SIZE_Z)
        };

        rlPushMatrix();
        rlTranslatef(pos.x, pos.y, pos.z);
        chunk->draw();
        rlPopMatrix();
    }
}
