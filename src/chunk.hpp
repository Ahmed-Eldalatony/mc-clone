#pragma once
#include <cstdint>
#include <array>
#include <vector>
#include <functional>
#include <raylib.h>
#include "block.hpp"

#define CHUNK_SIZE_X 16
#define CHUNK_SIZE_Y 64
#define CHUNK_SIZE_Z 16
#define CHUNK_VOLUME (CHUNK_SIZE_X * CHUNK_SIZE_Y * CHUNK_SIZE_Z)

struct ChunkVertex {
    Vector3 position;
    Vector2 texcoord;
    unsigned char r, g, b, a;
    int face;
};

class Chunk {
public:
    int chunkX, chunkZ;
    uint8_t blocks[CHUNK_VOLUME];
    bool dirty;
    bool generated;
    bool meshed;

    Chunk(int cx, int cz);
    ~Chunk();

    uint8_t getBlock(int x, int y, int z) const;
    void setBlock(int x, int y, int z, uint8_t type);
    int getIndex(int x, int y, int z) const;
    bool inBounds(int x, int y, int z) const;

    void buildMesh(const std::function<uint8_t(int,int,int,int,int)>& getNeighbor);
    void uploadMesh(unsigned int atlasTexId);

    void draw() const;

private:
    Mesh mesh;
    std::vector<ChunkVertex> vertices;
    std::vector<unsigned short> indices;
    Model model;
    bool uploaded;

    void emitFace(FaceDir dir, float x, float y, float z, int texIndex, int face);
    bool shouldRenderFace(int x, int y, int z, const std::function<uint8_t(int,int,int,int,int)>& getNeighbor);
};
