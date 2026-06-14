#ifndef CHUNK_H
#define CHUNK_H

#include "block.h"
#include "raylib.h"
#include <stdbool.h>

#define CHUNK_SIZE 16
#define CHUNK_HEIGHT 256
#define CHUNK_VOLUME (CHUNK_SIZE * CHUNK_SIZE * CHUNK_HEIGHT)

typedef struct {
    BlockType blocks[CHUNK_VOLUME];
    int chunkX;
    int chunkZ;
    bool dirty;
    bool generated;
    Mesh mesh;
    Model model;
    bool meshUploaded;
} Chunk;

void chunk_init(Chunk* chunk, int x, int z);
void chunk_set_block(Chunk* chunk, int x, int y, int z, BlockType type);
BlockType chunk_get_block(Chunk* chunk, int x, int y, int z);
int chunk_get_index(int x, int y, int z);
void chunk_generate_mesh(Chunk* chunk);
void chunk_upload_mesh(Chunk* chunk);
void chunk_unload(Chunk* chunk);
bool chunk_is_valid_coords(int x, int y, int z);

#endif
