#include "world.hpp"
#include <algorithm>

World::World() {}

World::~World() {
    chunks.clear();
}

Block* World::getBlock(int x, int y, int z) {
    if (y < 0 || y >= CHUNK_HEIGHT) return nullptr;
    
    Vec2Int cPos = worldToChunk(x, z);
    Chunk* chunk = getChunk(cPos.x, cPos.z);
    
    if (!chunk) return nullptr;
    
    Vec3Int bPos = worldToBlockInChunk(x, y, z);
    return chunk->getBlock(bPos.x, bPos.y, bPos.z);
}

BlockType World::getBlockType(int x, int y, int z) const {
    if (y < 0 || y >= CHUNK_HEIGHT) return BLOCK_AIR;
    
    Vec2Int cPos = worldToChunk(x, z);
    Chunk* chunk = const_cast<World*>(this)->getChunk(cPos.x, cPos.z);
    
    if (!chunk) return BLOCK_AIR;
    
    Vec3Int bPos = worldToBlockInChunk(x, y, z);
    const Block* block = chunk->getBlock(bPos.x, bPos.y, bPos.z);
    return block ? block->type : BLOCK_AIR;
}

void World::setBlock(int x, int y, int z, BlockType type) {
    if (y < 0 || y >= CHUNK_SIZE) return;
    
    Vec2Int cPos = worldToChunk(x, z);
    Chunk* chunk = getChunk(cPos.x, cPos.z);
    
    if (!chunk) return;
    
    Vec3Int bPos = worldToBlockInChunk(x, y, z);
    chunk->setBlock(bPos.x, bPos.y, bPos.z, type);
    chunk->modified = true;
    
    // Mark neighbors dirty if on chunk edge
    if (bPos.x == 0) {
        Chunk* neighbor = getChunk(cPos.x - 1, cPos.z);
        if (neighbor) neighbor->markDirty();
    }
    if (bPos.x == CHUNK_SIZE - 1) {
        Chunk* neighbor = getChunk(cPos.x + 1, cPos.z);
        if (neighbor) neighbor->markDirty();
    }
    if (bPos.z == 0) {
        Chunk* neighbor = getChunk(cPos.x, cPos.z - 1);
        if (neighbor) neighbor->markDirty();
    }
    if (bPos.z == CHUNK_SIZE - 1) {
        Chunk* neighbor = getChunk(cPos.x, cPos.z + 1);
        if (neighbor) neighbor->markDirty();
    }
}

bool World::isBlockSolid(int x, int y, int z) const {
    if (y < 0 || y >= CHUNK_HEIGHT) return false;
    BlockType type = getBlockType(x, y, z);
    return type != BLOCK_AIR && type != BLOCK_WATER && type != BLOCK_GLASS;
}

bool World::isBlockOpaque(int x, int y, int z) const {
    if (y < 0 || y >= CHUNK_HEIGHT) return false;
    BlockType type = getBlockType(x, y, z);
    if (type == BLOCK_AIR || type == BLOCK_WATER || type == BLOCK_GLASS || type == BLOCK_LEAVES) return false;
    return true;
}

bool World::isBlockAir(int x, int y, int z) const {
    if (y < 0 || y >= CHUNK_HEIGHT) return true;
    return getBlockType(x, y, z) == BLOCK_AIR;
}

Chunk* World::getChunk(int cx, int cz) {
    Vec2Int key{cx, cz};
    auto it = chunks.find(key);
    if (it != chunks.end()) {
        return it->second.get();
    }
    return nullptr;
}

void World::loadChunk(int cx, int cz) {
    Vec2Int key{cx, cz};
    if (chunks.find(key) != chunks.end()) return;
    
    generateChunk(cx, cz);
}

void World::unloadChunk(int cx, int cz) {
    Vec2Int key{cx, cz};
    auto it = chunks.find(key);
    if (it != chunks.end()) {
        if (it->second->modified) {
            saveChunk(cx, cz);
        }
        chunks.erase(it);
    }
}

void World::updateChunks(int playerCX, int playerCZ) {
    // Load chunks within render distance
    for (int dx = -RENDER_DISTANCE; dx <= RENDER_DISTANCE; dx++) {
        for (int dz = -RENDER_DISTANCE; dz <= RENDER_DISTANCE; dz++) {
            int cx = playerCX + dx;
            int cz = playerCZ + dz;
            
            if (std::abs(dx) + std::abs(dz) <= RENDER_DISTANCE * 1.5f) {
                loadChunk(cx, cz);
            }
        }
    }
    
    // Unload chunks outside render distance
    std::vector<Vec2Int> toUnload;
    for (const auto& pair : chunks) {
        int dx = pair.first.x - playerCX;
        int dz = pair.first.z - playerCZ;
        if (std::abs(dx) > RENDER_DISTANCE + 2 || std::abs(dz) > RENDER_DISTANCE + 2) {
            toUnload.push_back(pair.first);
        }
    }
    
    for (const auto& key : toUnload) {
        unloadChunk(key.x, key.z);
    }
}

int World::getHighestBlock(int x, int z) const {
    Vec2Int cPos = worldToChunk(x, z);
    Chunk* chunk = const_cast<World*>(this)->getChunk(cPos.x, cPos.z);
    
    if (!chunk) {
        return generator.getHeight(x, z);
    }
    
    Vec3Int bPos = worldToBlockInChunk(x, 0, z);
    return chunk->getHeightAt(bPos.x, bPos.z);
}

void World::generateChunk(int cx, int cz) {
    Vec2Int key{cx, cz};
    auto it = chunks.find(key);
    if (it == chunks.end()) {
        auto chunk = std::make_unique<Chunk>(cx, cz);
        generator.generateChunk(cx, cz, chunk.get());
        chunk->loaded = true;
        chunks[key] = std::move(chunk);
    } else {
        generator.generateChunk(cx, cz, it->second.get());
    }
}

void World::updateChunkNeighbors(int cx, int cz) {
    // Mark neighbors dirty when a chunk is modified
    for (int dx = -1; dx <= 1; dx++) {
        for (int dz = -1; dz <= 1; dz++) {
            if (dx == 0 && dz == 0) continue;
            Chunk* neighbor = getChunk(cx + dx, cz + dz);
            if (neighbor) {
                neighbor->markDirty();
            }
        }
    }
}

void World::saveChunk(int cx, int cz) {
    // Simple save - could be extended to save to file
}

void World::loadChunkFromDisk(int cx, int cz) {
    // Simple load - could be extended to load from file
}

void World::setBlockType(int x, int y, int z, BlockType type) {
    setBlock(x, y, z, type);
}
