#pragma once

#include <cstdint>
#include <cmath>
#include <raylib.h>

constexpr int CHUNK_SIZE = 16;
constexpr int CHUNK_HEIGHT = 256;
constexpr int WORLD_HEIGHT = 256;
constexpr float BLOCK_SIZE = 1.0f;
constexpr int RENDER_DISTANCE = 8;
constexpr float PLAYER_HEIGHT = 1.8f;
constexpr float PLAYER_WIDTH = 0.6f;
constexpr float GRAVITY = 32.0f;
constexpr float JUMP_FORCE = 10.0f;
constexpr float WALK_SPEED = 4.3f;
constexpr float FLY_SPEED = 8.0f;
constexpr float REACH_DISTANCE = 5.0f;
constexpr int TEXTURE_ATLAS_SIZE = 256;
constexpr int BLOCK_TEXTURE_SIZE = 16;

inline float clamp(float val, float min, float max) {
    if (val < min) return min;
    if (val > max) return max;
    return val;
}

struct Vec3Int {
    int x, y, z;
    bool operator==(const Vec3Int& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
};

struct Vec2Int {
    int x, z;
    bool operator==(const Vec2Int& other) const {
        return x == other.x && z == other.z;
    }
    bool operator<(const Vec2Int& other) const {
        if (x != other.x) return x < other.x;
        return z < other.z;
    }
};

inline Vec2Int worldToChunk(int x, int z) {
    Vec2Int c;
    c.x = x >= 0 ? x / CHUNK_SIZE : (x - CHUNK_SIZE + 1) / CHUNK_SIZE;
    c.z = z >= 0 ? z / CHUNK_SIZE : (z - CHUNK_SIZE + 1) / CHUNK_SIZE;
    return c;
}

inline Vec3Int worldToBlockInChunk(int x, int y, int z) {
    Vec3Int b;
    b.x = x % CHUNK_SIZE;
    b.y = y;
    b.z = z % CHUNK_SIZE;
    if (b.x < 0) b.x += CHUNK_SIZE;
    if (b.z < 0) b.z += CHUNK_SIZE;
    return b;
}

inline int worldToHeightChunk(int y) {
    return y / CHUNK_SIZE;
}

inline int blockInChunkToIndex(int x, int y, int z) {
    return y * CHUNK_SIZE * CHUNK_SIZE + z * CHUNK_SIZE + x;
}

inline bool isInChunk(int x, int y, int z) {
    return x >= 0 && x < CHUNK_SIZE && y >= 0 && y < CHUNK_HEIGHT && z >= 0 && z < CHUNK_SIZE;
}

inline Vector3 Vec3IntToVector3(const Vec3Int& v) {
    return Vector3{static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z)};
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}
