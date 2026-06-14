#include "chunk.h"
#include <stdlib.h>
#include <string.h>

void chunk_init(Chunk* chunk, int x, int z) {
    chunk->chunkX = x;
    chunk->chunkZ = z;
    chunk->dirty = true;
    chunk->generated = false;
    chunk->meshUploaded = false;
    memset(chunk->blocks, BLOCK_AIR, sizeof(chunk->blocks));
    memset(&chunk->mesh, 0, sizeof(Mesh));
    memset(&chunk->model, 0, sizeof(Model));
}

int chunk_get_index(int x, int y, int z) {
    return (y * CHUNK_SIZE * CHUNK_SIZE) + (z * CHUNK_SIZE) + x;
}

bool chunk_is_valid_coords(int x, int y, int z) {
    return x >= 0 && x < CHUNK_SIZE &&
           y >= 0 && y < CHUNK_HEIGHT &&
           z >= 0 && z < CHUNK_SIZE;
}

void chunk_set_block(Chunk* chunk, int x, int y, int z, BlockType type) {
    if (!chunk_is_valid_coords(x, y, z)) return;
    chunk->blocks[chunk_get_index(x, y, z)] = type;
    chunk->dirty = true;
}

BlockType chunk_get_block(Chunk* chunk, int x, int y, int z) {
    if (!chunk_is_valid_coords(x, y, z)) return BLOCK_AIR;
    return chunk->blocks[chunk_get_index(x, y, z)];
}

void chunk_generate_mesh(Chunk* chunk) {
    if (!chunk->dirty) return;

    // Count vertices needed
    int vertexCount = 0;
    int triangleCount = 0;

    for (int y = 0; y < CHUNK_HEIGHT; y++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            for (int x = 0; x < CHUNK_SIZE; x++) {
                BlockType type = chunk_get_block(chunk, x, y, z);
                if (type == BLOCK_AIR) continue;

                // Check each face
                if (y == CHUNK_HEIGHT - 1 || !block_is_solid(chunk_get_block(chunk, x, y + 1, z))) {
                    vertexCount += 4;
                    triangleCount += 2;
                }
                if (y == 0 || !block_is_solid(chunk_get_block(chunk, x, y - 1, z))) {
                    vertexCount += 4;
                    triangleCount += 2;
                }
                if (x == 0 || !block_is_solid(chunk_get_block(chunk, x - 1, y, z))) {
                    vertexCount += 4;
                    triangleCount += 2;
                }
                if (x == CHUNK_SIZE - 1 || !block_is_solid(chunk_get_block(chunk, x + 1, y, z))) {
                    vertexCount += 4;
                    triangleCount += 2;
                }
                if (z == 0 || !block_is_solid(chunk_get_block(chunk, x, y, z - 1))) {
                    vertexCount += 4;
                    triangleCount += 2;
                }
                if (z == CHUNK_SIZE - 1 || !block_is_solid(chunk_get_block(chunk, x, y, z + 1))) {
                    vertexCount += 4;
                    triangleCount += 2;
                }
            }
        }
    }

    if (vertexCount == 0) {
        chunk->dirty = false;
        return;
    }

    // Allocate mesh data
    float* vertices = (float*)malloc(vertexCount * 3 * sizeof(float));
    float* texcoords = (float*)malloc(vertexCount * 2 * sizeof(float));
    float* normals = (float*)malloc(vertexCount * 3 * sizeof(float));
    unsigned short* indices = (unsigned short*)malloc(triangleCount * 3 * sizeof(unsigned short));

    int vIdx = 0;
    int nIdx = 0;
    int tIdx = 0;
    int iIdx = 0;
    int vertexOffset = 0;

    // Generate mesh data
    for (int y = 0; y < CHUNK_HEIGHT; y++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            for (int x = 0; x < CHUNK_SIZE; x++) {
                BlockType type = chunk_get_block(chunk, x, y, z);
                if (type == BLOCK_AIR) continue;

                const BlockInfo* info = block_get_info(type);
                float px = (float)x;
                float py = (float)y;
                float pz = (float)z;

                // Top face (y+1)
                if (y == CHUNK_HEIGHT - 1 || !block_is_solid(chunk_get_block(chunk, x, y + 1, z))) {
                    float u = (info->top_texture % 4) * 0.25f;
                    float v = (info->top_texture / 4) * 0.25f;

                    vertices[vIdx++] = px;     vertices[vIdx++] = py + 1; vertices[vIdx++] = pz;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py + 1; vertices[vIdx++] = pz;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py + 1; vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px;     vertices[vIdx++] = py + 1; vertices[vIdx++] = pz + 1;

                    normals[nIdx++] = 0; normals[nIdx++] = 1; normals[nIdx++] = 0;
                    normals[nIdx++] = 0; normals[nIdx++] = 1; normals[nIdx++] = 0;
                    normals[nIdx++] = 0; normals[nIdx++] = 1; normals[nIdx++] = 0;
                    normals[nIdx++] = 0; normals[nIdx++] = 1; normals[nIdx++] = 0;

                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v + 0.25f;

                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 1;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset + 3;
                    vertexOffset += 4;
                }

                // Bottom face (y-1)
                if (y == 0 || !block_is_solid(chunk_get_block(chunk, x, y - 1, z))) {
                    float u = (info->bottom_texture % 4) * 0.25f;
                    float v = (info->bottom_texture / 4) * 0.25f;

                    vertices[vIdx++] = px;     vertices[vIdx++] = py; vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py; vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py; vertices[vIdx++] = pz;
                    vertices[vIdx++] = px;     vertices[vIdx++] = py; vertices[vIdx++] = pz;

                    normals[nIdx++] = 0; normals[nIdx++] = -1; normals[nIdx++] = 0;
                    normals[nIdx++] = 0; normals[nIdx++] = -1; normals[nIdx++] = 0;
                    normals[nIdx++] = 0; normals[nIdx++] = -1; normals[nIdx++] = 0;
                    normals[nIdx++] = 0; normals[nIdx++] = -1; normals[nIdx++] = 0;

                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v;
                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v;

                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 1;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset + 3;
                    vertexOffset += 4;
                }

                // Front face (z-1)
                if (z == 0 || !block_is_solid(chunk_get_block(chunk, x, y, z - 1))) {
                    float u = (info->side_texture % 4) * 0.25f;
                    float v = (info->side_texture / 4) * 0.25f;

                    vertices[vIdx++] = px;     vertices[vIdx++] = py;     vertices[vIdx++] = pz;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py;     vertices[vIdx++] = pz;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py + 1; vertices[vIdx++] = pz;
                    vertices[vIdx++] = px;     vertices[vIdx++] = py + 1; vertices[vIdx++] = pz;

                    normals[nIdx++] = 0; normals[nIdx++] = 0; normals[nIdx++] = -1;
                    normals[nIdx++] = 0; normals[nIdx++] = 0; normals[nIdx++] = -1;
                    normals[nIdx++] = 0; normals[nIdx++] = 0; normals[nIdx++] = -1;
                    normals[nIdx++] = 0; normals[nIdx++] = 0; normals[nIdx++] = -1;

                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v;
                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v;

                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 1;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset + 3;
                    vertexOffset += 4;
                }

                // Back face (z+1)
                if (z == CHUNK_SIZE - 1 || !block_is_solid(chunk_get_block(chunk, x, y, z + 1))) {
                    float u = (info->side_texture % 4) * 0.25f;
                    float v = (info->side_texture / 4) * 0.25f;

                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py;     vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px;     vertices[vIdx++] = py;     vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px;     vertices[vIdx++] = py + 1; vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py + 1; vertices[vIdx++] = pz + 1;

                    normals[nIdx++] = 0; normals[nIdx++] = 0; normals[nIdx++] = 1;
                    normals[nIdx++] = 0; normals[nIdx++] = 0; normals[nIdx++] = 1;
                    normals[nIdx++] = 0; normals[nIdx++] = 0; normals[nIdx++] = 1;
                    normals[nIdx++] = 0; normals[nIdx++] = 0; normals[nIdx++] = 1;

                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v;
                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v;

                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 1;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset + 3;
                    vertexOffset += 4;
                }

                // Left face (x-1)
                if (x == 0 || !block_is_solid(chunk_get_block(chunk, x - 1, y, z))) {
                    float u = (info->side_texture % 4) * 0.25f;
                    float v = (info->side_texture / 4) * 0.25f;

                    vertices[vIdx++] = px; vertices[vIdx++] = py;     vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px; vertices[vIdx++] = py;     vertices[vIdx++] = pz;
                    vertices[vIdx++] = px; vertices[vIdx++] = py + 1; vertices[vIdx++] = pz;
                    vertices[vIdx++] = px; vertices[vIdx++] = py + 1; vertices[vIdx++] = pz + 1;

                    normals[nIdx++] = -1; normals[nIdx++] = 0; normals[nIdx++] = 0;
                    normals[nIdx++] = -1; normals[nIdx++] = 0; normals[nIdx++] = 0;
                    normals[nIdx++] = -1; normals[nIdx++] = 0; normals[nIdx++] = 0;
                    normals[nIdx++] = -1; normals[nIdx++] = 0; normals[nIdx++] = 0;

                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v;
                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v;

                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 1;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset + 3;
                    vertexOffset += 4;
                }

                // Right face (x+1)
                if (x == CHUNK_SIZE - 1 || !block_is_solid(chunk_get_block(chunk, x + 1, y, z))) {
                    float u = (info->side_texture % 4) * 0.25f;
                    float v = (info->side_texture / 4) * 0.25f;

                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py;     vertices[vIdx++] = pz;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py;     vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py + 1; vertices[vIdx++] = pz + 1;
                    vertices[vIdx++] = px + 1; vertices[vIdx++] = py + 1; vertices[vIdx++] = pz;

                    normals[nIdx++] = 1; normals[nIdx++] = 0; normals[nIdx++] = 0;
                    normals[nIdx++] = 1; normals[nIdx++] = 0; normals[nIdx++] = 0;
                    normals[nIdx++] = 1; normals[nIdx++] = 0; normals[nIdx++] = 0;
                    normals[nIdx++] = 1; normals[nIdx++] = 0; normals[nIdx++] = 0;

                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v + 0.25f;
                    texcoords[tIdx++] = u + 0.25f; texcoords[tIdx++] = v;
                    texcoords[tIdx++] = u;        texcoords[tIdx++] = v;

                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 1;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset;
                    indices[iIdx++] = vertexOffset + 2;
                    indices[iIdx++] = vertexOffset + 3;
                    vertexOffset += 4;
                }
            }
        }
    }

    // Upload mesh
    chunk->mesh.vertexCount = vertexCount;
    chunk->mesh.triangleCount = triangleCount;
    chunk->mesh.vertices = vertices;
    chunk->mesh.texcoords = texcoords;
    chunk->mesh.normals = normals;
    chunk->mesh.indices = indices;

    chunk->dirty = false;
}

void chunk_upload_mesh(Chunk* chunk) {
    if (chunk->mesh.vertexCount == 0) return;

    UploadMesh(&chunk->mesh, false);
    chunk->model = LoadModelFromMesh(chunk->mesh);
    chunk->meshUploaded = true;
}

void chunk_unload(Chunk* chunk) {
    if (chunk->meshUploaded) {
        UnloadModel(chunk->model);
        chunk->meshUploaded = false;
    }
}
