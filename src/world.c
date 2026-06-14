#include "world.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

static void generate_chunk_terrain(World* world, Chunk* chunk) {
    int baseX = chunk->chunkX * CHUNK_SIZE;
    int baseZ = chunk->chunkZ * CHUNK_SIZE;

    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            int worldX = baseX + x;
            int worldZ = baseZ + z;

            // Generate height using noise
            double height = noise_octave2d(&world->noise, worldX * 0.01, worldZ * 0.01, 4, 0.5);
            height = (height + 1) * 0.5; // Normalize to 0-1
            int terrainHeight = (int)(height * 40) + 60;

            for (int y = 0; y < CHUNK_HEIGHT; y++) {
                BlockType type = BLOCK_AIR;

                if (y == 0) {
                    type = BLOCK_BEDROCK;
                } else if (y < terrainHeight - 4) {
                    type = BLOCK_STONE;
                } else if (y < terrainHeight) {
                    type = BLOCK_DIRT;
                } else if (y == terrainHeight) {
                    type = BLOCK_GRASS;
                } else if (y <= 62) {
                    type = BLOCK_WATER;
                }

                // Add caves using 3D noise
                if (y > 0 && y < terrainHeight - 4) {
                    double cave = noise_octave3d(&world->noise, worldX * 0.05, y * 0.05, worldZ * 0.05, 3, 0.5);
                    if (cave > 0.6) {
                        type = BLOCK_AIR;
                    }
                }

                // Add trees on grass
                if (type == BLOCK_GRASS && y > 62) {
                    double treeNoise = noise_perlin2d(&world->noise, worldX * 0.5, worldZ * 0.5);
                    if (treeNoise > 0.7 && x > 1 && x < CHUNK_SIZE - 2 && z > 1 && z < CHUNK_SIZE - 2) {
                        // Tree trunk
                        for (int ty = 1; ty <= 4; ty++) {
                            chunk_set_block(chunk, x, y + ty, z, BLOCK_WOOD);
                        }
                        // Tree leaves
                        for (int ly = 3; ly <= 5; ly++) {
                            for (int lx = -2; lx <= 2; lx++) {
                                for (int lz = -2; lz <= 2; lz++) {
                                    if (abs(lx) == 2 && abs(lz) == 2) continue;
                                    if (lx == 0 && lz == 0 && ly < 5) continue;
                                    int nx = x + lx;
                                    int nz = z + lz;
                                    if (nx >= 0 && nx < CHUNK_SIZE && nz >= 0 && nz < CHUNK_SIZE) {
                                        chunk_set_block(chunk, nx, y + ly, nz, BLOCK_LEAVES);
                                    }
                                }
                            }
                        }
                    }
                }

                chunk_set_block(chunk, x, y, z, type);
            }
        }
    }

    chunk->generated = true;
}

void world_init(World* world, uint32_t seed) {
    world->seed = seed;
    world->chunkCount = 0;
    world->playerChunkX = 0;
    world->playerChunkZ = 0;
    noise_init(&world->noise, seed);

    for (int i = 0; i < WORLD_CHUNKS; i++) {
        chunk_init(&world->chunks[i], 0, 0);
    }
}

int world_get_chunk_index(World* world, int chunkX, int chunkZ) {
    int offsetX = chunkX - world->playerChunkX + RENDER_DISTANCE;
    int offsetZ = chunkZ - world->playerChunkZ + RENDER_DISTANCE;

    if (offsetX < 0 || offsetX > RENDER_DISTANCE * 2 ||
        offsetZ < 0 || offsetZ > RENDER_DISTANCE * 2) {
        return -1;
    }

    return offsetZ * (RENDER_DISTANCE * 2 + 1) + offsetX;
}

Chunk* world_get_chunk(World* world, int chunkX, int chunkZ) {
    int index = world_get_chunk_index(world, chunkX, chunkZ);
    if (index < 0 || index >= WORLD_CHUNKS) return NULL;
    return &world->chunks[index];
}

void world_update(World* world, float playerX, float playerZ) {
    int newChunkX = (int)floor(playerX / CHUNK_SIZE);
    int newChunkZ = (int)floor(playerZ / CHUNK_SIZE);

    if (newChunkX != world->playerChunkX || newChunkZ != world->playerChunkZ) {
        world->playerChunkX = newChunkX;
        world->playerChunkZ = newChunkZ;

        // Mark chunks that need regeneration
        for (int i = 0; i < WORLD_CHUNKS; i++) {
            Chunk* chunk = &world->chunks[i];
            int relX = chunk->chunkX - newChunkX + RENDER_DISTANCE;
            int relZ = chunk->chunkZ - newChunkZ + RENDER_DISTANCE;

            if (relX < 0 || relX > RENDER_DISTANCE * 2 ||
                relZ < 0 || relZ > RENDER_DISTANCE * 2) {
                chunk_unload(chunk);
                chunk->generated = false;
            }
        }
    }

    // Generate missing chunks
    for (int z = -RENDER_DISTANCE; z <= RENDER_DISTANCE; z++) {
        for (int x = -RENDER_DISTANCE; x <= RENDER_DISTANCE; x++) {
            int chunkX = newChunkX + x;
            int chunkZ = newChunkZ + z;
            int index = world_get_chunk_index(world, chunkX, chunkZ);

            if (index >= 0 && index < WORLD_CHUNKS) {
                Chunk* chunk = &world->chunks[index];
                if (!chunk->generated) {
                    chunk_init(chunk, chunkX, chunkZ);
                    generate_chunk_terrain(world, chunk);
                }

                if (chunk->dirty) {
                    chunk_generate_mesh(chunk);
                    if (!chunk->meshUploaded && chunk->mesh.vertexCount > 0) {
                        chunk_upload_mesh(chunk);
                    }
                }
            }
        }
    }
}

void world_render(World* world, Texture2D texture) {
    for (int i = 0; i < WORLD_CHUNKS; i++) {
        Chunk* chunk = &world->chunks[i];
        if (chunk->meshUploaded) {
            chunk->model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texture;
            DrawModel(chunk->model, (Vector3){
                chunk->chunkX * CHUNK_SIZE,
                0,
                chunk->chunkZ * CHUNK_SIZE
            }, 1.0f, WHITE);
        }
    }
}

void world_unload(World* world) {
    for (int i = 0; i < WORLD_CHUNKS; i++) {
        chunk_unload(&world->chunks[i]);
    }
}

BlockType world_get_block(World* world, int x, int y, int z) {
    int chunkX = (int)floor((float)x / CHUNK_SIZE);
    int chunkZ = (int)floor((float)z / CHUNK_SIZE);
    Chunk* chunk = world_get_chunk(world, chunkX, chunkZ);

    if (!chunk || !chunk->generated) return BLOCK_AIR;

    int localX = x - chunkX * CHUNK_SIZE;
    int localZ = z - chunkZ * CHUNK_SIZE;

    return chunk_get_block(chunk, localX, y, localZ);
}

void world_set_block(World* world, int x, int y, int z, BlockType type) {
    int chunkX = (int)floor((float)x / CHUNK_SIZE);
    int chunkZ = (int)floor((float)z / CHUNK_SIZE);
    Chunk* chunk = world_get_chunk(world, chunkX, chunkZ);

    if (!chunk || !chunk->generated) return;

    int localX = x - chunkX * CHUNK_SIZE;
    int localZ = z - chunkZ * CHUNK_SIZE;

    chunk_set_block(chunk, localX, y, localZ, type);
}

float world_get_height(World* world, int x, int z) {
    for (int y = CHUNK_HEIGHT - 1; y >= 0; y--) {
        BlockType type = world_get_block(world, x, y, z);
        if (type != BLOCK_AIR && type != BLOCK_WATER) {
            return (float)y;
        }
    }
    return 0.0f;
}
