#include "chunk.hpp"
#include <cstring>

static void addFace(std::vector<Vector3>& vertices, std::vector<Vector3>& normals, 
                    std::vector<Vector2>& texcoords, std::vector<Color>& colors,
                    std::vector<unsigned short>& indices, const Vector3& pos, BlockFace face, int texIndex);

Chunk::Chunk(int cx, int cz) : position{cx, cz}, loaded(false), modified(false) {
    blocks.resize(CHUNK_SIZE * CHUNK_HEIGHT * CHUNK_SIZE, Block(BLOCK_AIR));
    mesh = std::make_unique<ChunkMesh>();
}

Chunk::~Chunk() {
    unloadMesh();
}

Block* Chunk::getBlock(int x, int y, int z) {
    if (!isInChunk(x, y, z)) return nullptr;
    return &blocks[blockInChunkToIndex(x, y, z)];
}

const Block* Chunk::getBlock(int x, int y, int z) const {
    if (!isInChunk(x, y, z)) return nullptr;
    return &blocks[blockInChunkToIndex(x, y, z)];
}

void Chunk::setBlock(int x, int y, int z, BlockType type) {
    if (!isInChunk(x, y, z)) return;
    blocks[blockInChunkToIndex(x, y, z)] = Block(type);
    modified = true;
    markDirty();
}

void Chunk::markDirty() {
    if (mesh) {
        mesh->dirty = true;
    }
}

void Chunk::unloadMesh() {
    if (mesh && mesh->generated) {
        UnloadMesh(mesh->mesh);
        mesh->generated = false;
    }
}

int Chunk::getHeightAt(int x, int z) const {
    for (int y = CHUNK_HEIGHT - 1; y >= 0; y--) {
        const Block* b = getBlock(x, y, z);
        if (b && !b->isAir()) {
            return y;
        }
    }
    return 0;
}

bool Chunk::isBlockSolid(int x, int y, int z) const {
    const Block* b = getBlock(x, y, z);
    return b && b->isSolid();
}

bool Chunk::isBlockOpaque(int x, int y, int z) const {
    const Block* b = getBlock(x, y, z);
    return b && b->isOpaque();
}

bool Chunk::isBlockAir(int x, int y, int z) const {
    const Block* b = getBlock(x, y, z);
    return !b || b->isAir();
}

void Chunk::buildMesh() {
    if (!mesh || !mesh->dirty) return;
    
    if (mesh->generated) {
        UnloadMesh(mesh->mesh);
        mesh->generated = false;
    }
    
    std::vector<Vector3> vertices;
    std::vector<Vector3> normals;
    std::vector<Vector2> texcoords;
    std::vector<Color> colors;
    std::vector<unsigned short> indices;
    
    vertices.reserve(65536);
    normals.reserve(65536);
    texcoords.reserve(65536);
    colors.reserve(65536);
    indices.reserve(65536);
    
    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int y = 0; y < CHUNK_HEIGHT; y++) {
            for (int z = 0; z < CHUNK_SIZE; z++) {
                const Block* block = getBlock(x, y, z);
                if (!block || block->isAir()) continue;
                
                Vector3 pos = {
                    static_cast<float>(x),
                    static_cast<float>(y),
                    static_cast<float>(z)
                };
                
                // Check each face
                // TOP
                const Block* top = getBlock(x, y + 1, z);
                if (!top || !top->isOpaque()) {
                    addFace(vertices, normals, texcoords, colors, indices, pos, FACE_TOP, block->getTextureIndex(FACE_TOP));
                }
                // BOTTOM
                const Block* bottom = getBlock(x, y - 1, z);
                if (!bottom || !bottom->isOpaque()) {
                    addFace(vertices, normals, texcoords, colors, indices, pos, FACE_BOTTOM, block->getTextureIndex(FACE_BOTTOM));
                }
                // LEFT
                const Block* left = getBlock(x - 1, y, z);
                if (!left || !left->isOpaque()) {
                    addFace(vertices, normals, texcoords, colors, indices, pos, FACE_LEFT, block->getTextureIndex(FACE_LEFT));
                }
                // RIGHT
                const Block* right = getBlock(x + 1, y, z);
                if (!right || !right->isOpaque()) {
                    addFace(vertices, normals, texcoords, colors, indices, pos, FACE_RIGHT, block->getTextureIndex(FACE_RIGHT));
                }
                // FRONT
                const Block* front = getBlock(x, y, z - 1);
                if (!front || !front->isOpaque()) {
                    addFace(vertices, normals, texcoords, colors, indices, pos, FACE_FRONT, block->getTextureIndex(FACE_FRONT));
                }
                // BACK
                const Block* back = getBlock(x, y, z + 1);
                if (!back || !back->isOpaque()) {
                    addFace(vertices, normals, texcoords, colors, indices, pos, FACE_BACK, block->getTextureIndex(FACE_BACK));
                }
            }
        }
    }
    
    if (vertices.empty()) {
        mesh->dirty = false;
        return;
    }
    
    mesh->mesh = Mesh{};
    mesh->mesh.vertexCount = vertices.size();
    mesh->mesh.triangleCount = indices.size() / 3;
    
    mesh->mesh.vertices = (float*)MemAlloc(vertices.size() * 3 * sizeof(float));
    mesh->mesh.normals = (float*)MemAlloc(normals.size() * 3 * sizeof(float));
    mesh->mesh.texcoords = (float*)MemAlloc(texcoords.size() * 2 * sizeof(float));
    mesh->mesh.colors = (unsigned char*)MemAlloc(colors.size() * 4 * sizeof(unsigned char));
    mesh->mesh.indices = (unsigned short*)MemAlloc(indices.size() * sizeof(unsigned short));
    
    memcpy(mesh->mesh.vertices, vertices.data(), vertices.size() * 3 * sizeof(float));
    memcpy(mesh->mesh.normals, normals.data(), normals.size() * 3 * sizeof(float));
    memcpy(mesh->mesh.texcoords, texcoords.data(), texcoords.size() * 2 * sizeof(float));
    memcpy(mesh->mesh.colors, colors.data(), colors.size() * 4 * sizeof(unsigned char));
    memcpy(mesh->mesh.indices, indices.data(), indices.size() * sizeof(unsigned short));
    
    UploadMesh(&mesh->mesh, false);
    mesh->generated = true;
    mesh->dirty = false;
}

static void addFace(std::vector<Vector3>& vertices, std::vector<Vector3>& normals, 
                    std::vector<Vector2>& texcoords, std::vector<Color>& colors,
                    std::vector<unsigned short>& indices, const Vector3& pos, BlockFace face, int texIndex) {
    
    int texPerRow = 16; // 256 / 16 = 16
    float u1 = static_cast<float>(texIndex % texPerRow) / texPerRow;
    float v1 = static_cast<float>(texIndex / texPerRow) / texPerRow;
    float u2 = u1 + 1.0f / texPerRow;
    float v2 = v1 + 1.0f / texPerRow;
    
    unsigned short baseIndex = vertices.size();
    
    Vector3 v[4];
    Vector3 n;
    
    switch (face) {
        case FACE_TOP:
            v[0] = {pos.x, pos.y + 1, pos.z};
            v[1] = {pos.x, pos.y + 1, pos.z + 1};
            v[2] = {pos.x + 1, pos.y + 1, pos.z + 1};
            v[3] = {pos.x + 1, pos.y + 1, pos.z};
            n = {0, 1, 0};
            break;
        case FACE_BOTTOM:
            v[0] = {pos.x, pos.y, pos.z};
            v[1] = {pos.x + 1, pos.y, pos.z};
            v[2] = {pos.x + 1, pos.y, pos.z + 1};
            v[3] = {pos.x, pos.y, pos.z + 1};
            n = {0, -1, 0};
            break;
        case FACE_LEFT:
            v[0] = {pos.x, pos.y, pos.z};
            v[1] = {pos.x, pos.y, pos.z + 1};
            v[2] = {pos.x, pos.y + 1, pos.z + 1};
            v[3] = {pos.x, pos.y + 1, pos.z};
            n = {-1, 0, 0};
            break;
        case FACE_RIGHT:
            v[0] = {pos.x + 1, pos.y, pos.z};
            v[1] = {pos.x + 1, pos.y + 1, pos.z};
            v[2] = {pos.x + 1, pos.y + 1, pos.z + 1};
            v[3] = {pos.x + 1, pos.y, pos.z + 1};
            n = {1, 0, 0};
            break;
        case FACE_FRONT:
            v[0] = {pos.x, pos.y, pos.z};
            v[1] = {pos.x, pos.y + 1, pos.z};
            v[2] = {pos.x + 1, pos.y + 1, pos.z};
            v[3] = {pos.x + 1, pos.y, pos.z};
            n = {0, 0, -1};
            break;
        case FACE_BACK:
            v[0] = {pos.x, pos.y, pos.z + 1};
            v[1] = {pos.x + 1, pos.y, pos.z + 1};
            v[2] = {pos.x + 1, pos.y + 1, pos.z + 1};
            v[3] = {pos.x, pos.y + 1, pos.z + 1};
            n = {0, 0, 1};
            break;
    }
    
    for (int i = 0; i < 4; i++) {
        vertices.push_back(v[i]);
        normals.push_back(n);
        colors.push_back(WHITE);
    }
    
    texcoords.push_back({u1, v1});
    texcoords.push_back({u1, v2});
    texcoords.push_back({u2, v2});
    texcoords.push_back({u2, v1});
    
    indices.push_back(baseIndex);
    indices.push_back(baseIndex + 1);
    indices.push_back(baseIndex + 2);
    indices.push_back(baseIndex);
    indices.push_back(baseIndex + 2);
    indices.push_back(baseIndex + 3);
}
