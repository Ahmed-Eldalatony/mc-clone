#ifndef WORLD_H
#define WORLD_H

#include "chunk.h"
#include "noise.h"
#include <stdbool.h>

#define RENDER_DISTANCE 4
#define WORLD_CHUNKS ((RENDER_DISTANCE * 2 + 1) * (RENDER_DISTANCE * 2 + 1))

typedef struct {
    Chunk chunks[WORLD_CHUNKS];
    int chunkCount;
    NoiseState noise;
    uint32_t seed;
    int playerChunkX;
    int playerChunkZ;
} World;

void world_init(World* world, uint32_t seed);
void world_update(World* world, float playerX, float playerZ);
void world_render(World* world, Texture2D texture);
void world_unload(World* world);
BlockType world_get_block(World* world, int x, int y, int z);
void world_set_block(World* world, int x, int y, int z, BlockType type);
int world_get_chunk_index(World* world, int chunkX, int chunkZ);
Chunk* world_get_chunk(World* world, int chunkX, int chunkZ);
float world_get_height(World* world, int x, int z);

#endif
