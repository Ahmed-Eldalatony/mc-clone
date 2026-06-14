#include "chunk.h"
#include "texture.h"
#include "raylib.h"
#include <algorithm>
#include <cstring>
#include <vector>

enum Face {
    FACE_TOP = 0,
    FACE_BOTTOM = 1,
    FACE_FRONT = 2,
    FACE_BACK = 3,
    FACE_RIGHT = 4,
    FACE_LEFT = 5,
    FACE_COUNT = 6
};

static const float faceVertices[6][12] = {
    {0,1,0, 1,1,0, 1,1,1, 0,1,1},
    {0,0,1, 1,0,1, 1,0,0, 0,0,0},
    {0,0,1, 1,0,1, 1,1,1, 0,1,1},
    {1,0,0, 0,0,0, 0,1,0, 1,1,0},
    {1,0,1, 1,0,0, 1,1,0, 1,1,1},
    {0,0,0, 0,0,1, 0,1,1, 0,1,0},
};

static const float faceNormals[6][3] = {
    {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1}, {1,0,0}, {-1,0,0}
};

static const float faceUVs[4][2] = {
    {0,0}, {1,0}, {1,1}, {0,1}
};

static const int neighborOffsets[6][3] = {
    {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1}, {1,0,0}, {-1,0,0}
};

Chunk::Chunk(int cx, int cz) : cx_(cx), cz_(cz) {
    blocks_.fill(BlockType::Air);
    mesh_ = {0};
    model_ = {0};
}

Chunk::~Chunk() {
    if (meshUploaded_) {
        UnloadModel(model_);
        meshUploaded_ = false;
    }
}

BlockType Chunk::GetBlock(int lx, int ly, int lz) const {
    if (lx < 0 || lx >= CHUNK_SIZE || ly < 0 || ly >= CHUNK_HEIGHT || lz < 0 || lz >= CHUNK_SIZE)
        return BlockType::Air;
    return blocks_[(ly * CHUNK_SIZE + lz) * CHUNK_SIZE + lx];
}

void Chunk::SetBlock(int lx, int ly, int lz, BlockType type) {
    if (lx < 0 || lx >= CHUNK_SIZE || ly < 0 || ly >= CHUNK_HEIGHT || lz < 0 || lz >= CHUNK_SIZE)
        return;
    blocks_[(ly * CHUNK_SIZE + lz) * CHUNK_SIZE + lx] = type;
    dirty_ = true;
}

void Chunk::SetNeighbor(int dir, Chunk* neighbor) {
    neighbors_[dir] = neighbor;
}

Chunk* Chunk::GetNeighbor(int dir) const {
    return neighbors_[dir];
}

void Chunk::BuildMesh() {
    if (meshUploaded_) {
        UnloadModel(model_);
        meshUploaded_ = false;
        mesh_ = {0};
        model_ = {0};
    }

    std::vector<float> positions;
    std::vector<float> normals;
    std::vector<float> texcoords;
    std::vector<unsigned short> indices;

    int vertCount = 0;
    int triCount = 0;

    for (int y = 0; y < CHUNK_HEIGHT; y++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            for (int x = 0; x < CHUNK_SIZE; x++) {
                BlockType bt = GetBlock(x, y, z);
                if (bt == BlockType::Air) continue;

                const BlockInfo& info = GetBlockInfo(bt);

                for (int face = 0; face < FACE_COUNT; face++) {
                    int nx = x + neighborOffsets[face][0];
                    int ny = y + neighborOffsets[face][1];
                    int nz = z + neighborOffsets[face][2];

                    BlockType neighbor;
                    if (nx >= 0 && nx < CHUNK_SIZE && ny >= 0 && ny < CHUNK_HEIGHT && nz >= 0 && nz < CHUNK_SIZE) {
                        neighbor = GetBlock(nx, ny, nz);
                    } else if (ny < 0 || ny >= CHUNK_HEIGHT) {
                        continue;
                    } else {
                        int dir = -1;
                        if (nx < 0) dir = 5;
                        else if (nx >= CHUNK_SIZE) dir = 4;
                        else if (nz < 0) dir = 3;
                        else if (nz >= CHUNK_SIZE) dir = 2;

                        if (dir >= 0 && neighbors_[dir]) {
                            int nlx = (nx + CHUNK_SIZE) % CHUNK_SIZE;
                            int nlz = (nz + CHUNK_SIZE) % CHUNK_SIZE;
                            neighbor = neighbors_[dir]->GetBlock(nlx, ny, nlz);
                        } else {
                            neighbor = BlockType::Air;
                        }
                    }

                    if (neighbor == bt && !IsBlockTransparent(bt)) continue;
                    if (!IsBlockTransparent(neighbor) && !IsBlockLiquid(neighbor)) continue;
                    if (IsBlockLiquid(bt) && IsBlockLiquid(neighbor)) continue;

                    const BlockFace* tex;
                    if (face == FACE_TOP) tex = &info.texTop;
                    else if (face == FACE_BOTTOM) tex = &info.texBottom;
                    else tex = &info.texSide;

                    for (int i = 0; i < 4; i++) {
                        const float* v = faceVertices[face];
                        int vi = i * 3;
                        positions.push_back(v[vi] + x);
                        positions.push_back(v[vi+1] + y);
                        positions.push_back(v[vi+2] + z);

                        normals.push_back(faceNormals[face][0]);
                        normals.push_back(faceNormals[face][1]);
                        normals.push_back(faceNormals[face][2]);

                        float u = faceUVs[i][0];
                        float vv = faceUVs[i][1];
                        texcoords.push_back(tex->u0 + (tex->u1 - tex->u0) * u);
                        texcoords.push_back(tex->v0 + (tex->v1 - tex->v0) * vv);
                    }

                    indices.push_back(vertCount);
                    indices.push_back(vertCount + 1);
                    indices.push_back(vertCount + 2);
                    indices.push_back(vertCount);
                    indices.push_back(vertCount + 2);
                    indices.push_back(vertCount + 3);
                    vertCount += 4;
                    triCount += 2;
                }
            }
        }
    }

    if (vertCount > 0) {
        mesh_.vertexCount = vertCount;
        mesh_.triangleCount = triCount;
        mesh_.vertices = (float*)RL_MALLOC(vertCount * 3 * sizeof(float));
        mesh_.normals = (float*)RL_MALLOC(vertCount * 3 * sizeof(float));
        mesh_.texcoords = (float*)RL_MALLOC(vertCount * 2 * sizeof(float));
        mesh_.vboId = (unsigned int*)RL_CALLOC(7, sizeof(unsigned int));
        mesh_.indices = (unsigned short*)RL_MALLOC(indices.size() * sizeof(unsigned short));

        memcpy(mesh_.vertices, positions.data(), vertCount * 3 * sizeof(float));
        memcpy(mesh_.normals, normals.data(), vertCount * 3 * sizeof(float));
        memcpy(mesh_.texcoords, texcoords.data(), vertCount * 2 * sizeof(float));
        memcpy(mesh_.indices, indices.data(), indices.size() * sizeof(unsigned short));

        UploadMesh(&mesh_, false);

        model_ = LoadModelFromMesh(mesh_);
        model_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = TextureAtlas::Get().GetTexture();

        meshUploaded_ = true;
    }

    dirty_ = false;
}

void Chunk::Draw() const {
    if (!meshUploaded_) return;

    float offsetX = static_cast<float>(cx_ * CHUNK_SIZE);
    float offsetZ = static_cast<float>(cz_ * CHUNK_SIZE);

    DrawModel(model_, {offsetX, 0, offsetZ}, 1.0f, WHITE);
}