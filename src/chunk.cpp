#include "chunk.hpp"
#include "block.hpp"
#include <cstring>
#include <cmath>

Chunk::Chunk(int cx, int cz)
    : chunkX(cx), chunkZ(cz), dirty(true), generated(false), meshed(false), uploaded(false) {
    memset(blocks, 0, CHUNK_VOLUME);
    mesh = {0};
    model = {0};
}

Chunk::~Chunk() {
    if (uploaded) {
        UnloadModel(model);
    }
}

int Chunk::getIndex(int x, int y, int z) const {
    return y * CHUNK_SIZE_X * CHUNK_SIZE_Z + z * CHUNK_SIZE_X + x;
}

bool Chunk::inBounds(int x, int y, int z) const {
    return x >= 0 && x < CHUNK_SIZE_X &&
           y >= 0 && y < CHUNK_SIZE_Y &&
           z >= 0 && z < CHUNK_SIZE_Z;
}

uint8_t Chunk::getBlock(int x, int y, int z) const {
    if (!inBounds(x, y, z)) return 0;
    return blocks[getIndex(x, y, z)];
}

void Chunk::setBlock(int x, int y, int z, uint8_t type) {
    if (!inBounds(x, y, z)) return;
    blocks[getIndex(x, y, z)] = type;
    dirty = true;
}

void Chunk::emitFace(FaceDir dir, float x, float y, float z, int texIndex, int face) {
    static const float verts[6][4][3] = {
        {{1,0,1},{1,0,0},{1,1,0},{1,1,1}},
        {{0,0,0},{0,0,1},{0,1,1},{0,1,0}},
        {{0,1,0},{0,1,1},{1,1,1},{1,1,0}},
        {{0,0,1},{0,0,0},{1,0,0},{1,0,1}},
        {{0,0,1},{1,0,1},{1,1,1},{0,1,1}},
        {{1,0,0},{0,0,0},{0,1,0},{1,1,0}}
    };
    static const float uvs[4][2] = {{0,0},{1,0},{1,1},{0,1}};

    float tileInv = 1.0f / 8.0f;
    float tu = (texIndex % 8) * tileInv;
    float tv = (texIndex / 8) * tileInv;

    unsigned short base = (unsigned short)vertices.size();

    for (int v = 0; v < 4; v++) {
        ChunkVertex cv;
        cv.position = {x + verts[dir][v][0], y + verts[dir][v][1], z + verts[dir][v][2]};
        cv.texcoord = {tu + uvs[v][0] * tileInv, tv + uvs[v][1] * tileInv};
        cv.r = 255; cv.g = 255; cv.b = 255; cv.a = 255;
        cv.face = face;
        vertices.push_back(cv);
    }

    unsigned short idx[6] = {(unsigned short)base, (unsigned short)(base+1), (unsigned short)(base+2), (unsigned short)base, (unsigned short)(base+2), (unsigned short)(base+3)};
    indices.insert(indices.end(), idx, idx + 6);
}

bool Chunk::shouldRenderFace(int x, int y, int z,
                            const std::function<uint8_t(int,int,int,int,int)>& getNeighbor) {
    uint8_t neighbor = getNeighbor(chunkX, chunkZ, x, y, z);
    if (neighbor == 0) return true;
    const auto& info = getBlockInfo((BlockType)neighbor);
    return info.transparent;
}

void Chunk::buildMesh(const std::function<uint8_t(int,int,int,int,int)>& getNeighbor) {
    if (!dirty) return;
    vertices.clear();
    indices.clear();

    const static FaceDir faces[6] = {FACE_POS_X, FACE_NEG_X, FACE_POS_Y, FACE_NEG_Y, FACE_POS_Z, FACE_NEG_Z};
    const static int fx[6] = {1, -1, 0, 0, 0, 0};
    const static int fy[6] = {0, 0, 1, -1, 0, 0};
    const static int fz[6] = {0, 0, 0, 0, 1, -1};

    for (int y = 0; y < CHUNK_SIZE_Y; y++) {
        for (int z = 0; z < CHUNK_SIZE_Z; z++) {
            for (int x = 0; x < CHUNK_SIZE_X; x++) {
                uint8_t block = getBlock(x, y, z);
                if (block == 0) continue;
                const auto& info = getBlockInfo((BlockType)block);
                if (!info.solid && !info.transparent) continue;

                int faceOrder[6] = {0,1,2,3,4,5};
                for (int f = 0; f < 6; f++) {
                    int nx = x + fx[f];
                    int ny = y + fy[f];
                    int nz = z + fz[f];
                    if (shouldRenderFace(nx, ny, nz, getNeighbor)) {
                        int texIdx;
                        switch (faces[f]) {
                            case FACE_POS_Y: texIdx = info.faces.top; break;
                            case FACE_NEG_Y: texIdx = info.faces.bottom; break;
                            case FACE_POS_X: texIdx = info.faces.right; break;
                            case FACE_NEG_X: texIdx = info.faces.left; break;
                            case FACE_POS_Z: texIdx = info.faces.front; break;
                            case FACE_NEG_Z: texIdx = info.faces.back; break;
                            default: texIdx = 0;
                        }
                        emitFace(faces[f], (float)x, (float)y, (float)z, texIdx, faces[f]);
                    }
                }
            }
        }
    }

    dirty = false;
    meshed = true;
}

void Chunk::uploadMesh(unsigned int atlasTexId) {
    if (!meshed || vertices.empty()) {
        if (uploaded) {
            UnloadModel(model);
            uploaded = false;
        }
        return;
    }

    if (uploaded) {
        UnloadModel(model);
        uploaded = false;
    }

    mesh.vertexCount = (int)vertices.size();
    mesh.triangleCount = (int)indices.size() / 3;

    mesh.vertices = (float*)RL_MALLOC(mesh.vertexCount * 3 * sizeof(float));
    mesh.texcoords = (float*)RL_MALLOC(mesh.vertexCount * 2 * sizeof(float));
    mesh.colors = (unsigned char*)RL_MALLOC(mesh.vertexCount * 4 * sizeof(unsigned char));
    mesh.indices = (unsigned short*)RL_MALLOC(indices.size() * sizeof(unsigned short));

    for (int i = 0; i < mesh.vertexCount; i++) {
        mesh.vertices[i*3+0] = vertices[i].position.x;
        mesh.vertices[i*3+1] = vertices[i].position.y;
        mesh.vertices[i*3+2] = vertices[i].position.z;
        mesh.texcoords[i*2+0] = vertices[i].texcoord.x;
        mesh.texcoords[i*2+1] = 1.0f - vertices[i].texcoord.y;
        mesh.colors[i*4+0] = vertices[i].r;
        mesh.colors[i*4+1] = vertices[i].g;
        mesh.colors[i*4+2] = vertices[i].b;
        mesh.colors[i*4+3] = vertices[i].a;
    }

    for (int i = 0; i < (int)indices.size(); i++) {
        mesh.indices[i] = indices[i];
    }

    UploadMesh(&mesh, false);
    model = LoadModelFromMesh(mesh);
    Texture2D atlasTex;
    atlasTex.id = atlasTexId;
    model.materials[0].maps[MATERIAL_MAP_ALBEDO].texture = atlasTex;
    uploaded = true;
}

void Chunk::draw() const {
    if (uploaded) {
        DrawModel(model, {0,0,0}, 1.0f, WHITE);
    }
}
