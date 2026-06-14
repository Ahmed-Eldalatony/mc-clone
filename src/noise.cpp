#include "noise.h"
#include "world.h"
#include <cmath>
#include <algorithm>

PerlinNoise::PerlinNoise(uint32_t seed) {
    int p[256];
    for (int i = 0; i < 256; i++) p[i] = i;

    uint32_t s = seed;
    auto rand = [&s]() -> uint32_t {
        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
        return s;
    };

    for (int i = 255; i > 0; i--) {
        int j = rand() % (i + 1);
        std::swap(p[i], p[j]);
    }

    for (int i = 0; i < 512; i++) {
        perm_[i] = p[i & 255];
    }
}

float PerlinNoise::Fade(float t) const {
    return t * t * t * (t * (t * 6 - 15) + 10);
}

float PerlinNoise::Lerp(float t, float a, float b) const {
    return a + t * (b - a);
}

float PerlinNoise::Grad2D(int hash, float x, float z) const {
    int h = hash & 7;
    float u = h < 4 ? x : z;
    float v = h < 4 ? z : x;
    return ((h & 1) ? -u : u) + ((h & 2) ? -v : v);
}

float PerlinNoise::Grad3D(int hash, float x, float y, float z) const {
    int h = hash & 15;
    float u = h < 8 ? x : y;
    float v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
    return ((h & 1) ? -u : u) + ((h & 2) ? -v : v);
}

float PerlinNoise::Noise2D(float x, float z) const {
    int X = (int)floorf(x) & 255;
    int Z = (int)floorf(z) & 255;
    x -= floorf(x);
    z -= floorf(z);
    float u = Fade(x);
    float v = Fade(z);
    int A = perm_[X] + Z;
    int B = perm_[X + 1] + Z;
    return Lerp(v,
        Lerp(u, Grad2D(perm_[A], x, z), Grad2D(perm_[B], x - 1, z)),
        Lerp(u, Grad2D(perm_[A + 1], x, z - 1), Grad2D(perm_[B + 1], x - 1, z - 1))
    );
}

float PerlinNoise::Noise3D(float x, float y, float z) const {
    int X = (int)floorf(x) & 255;
    int Y = (int)floorf(y) & 255;
    int Z = (int)floorf(z) & 255;
    x -= floorf(x);
    y -= floorf(y);
    z -= floorf(z);
    float u = Fade(x), v = Fade(y), w = Fade(z);
    int A = perm_[X] + Y, AA = perm_[A] + Z, AB = perm_[A+1] + Z;
    int B = perm_[X+1] + Y, BA = perm_[B] + Z, BB = perm_[B+1] + Z;
    return Lerp(w,
        Lerp(v,
            Lerp(u, Grad3D(perm_[AA], x, y, z), Grad3D(perm_[BA], x-1, y, z)),
            Lerp(u, Grad3D(perm_[AB], x, y-1, z), Grad3D(perm_[BB], x-1, y-1, z))
        ),
        Lerp(v,
            Lerp(u, Grad3D(perm_[AA+1], x, y, z-1), Grad3D(perm_[BA+1], x-1, y, z-1)),
            Lerp(u, Grad3D(perm_[AB+1], x, y-1, z-1), Grad3D(perm_[BB+1], x-1, y-1, z-1))
        )
    );
}

float PerlinNoise::OctaveNoise2D(float x, float z, int octaves, float persistence) const {
    float total = 0, frequency = 1, amplitude = 1, maxValue = 0;
    for (int i = 0; i < octaves; i++) {
        total += Noise2D(x * frequency, z * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= 2;
    }
    return total / maxValue;
}

float PerlinNoise::OctaveNoise3D(float x, float y, float z, int octaves, float persistence) const {
    float total = 0, frequency = 1, amplitude = 1, maxValue = 0;
    for (int i = 0; i < octaves; i++) {
        total += Noise3D(x * frequency, y * frequency, z * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= 2;
    }
    return total / maxValue;
}

PerlinNoise terrainNoise(WORLD_SEED);
PerlinNoise caveNoise(WORLD_SEED + 1);
PerlinNoise biomeNoise(WORLD_SEED + 2);

float GetTerrainHeight(int worldX, int worldZ) {
    float scale = 0.01f;
    float biome = biomeNoise.OctaveNoise2D(worldX * 0.005f, worldZ * 0.005f, 3, 0.5f);

    float height;
    if (biome < -0.3f) {
        height = terrainNoise.OctaveNoise2D(worldX * scale, worldZ * scale, 4, 0.5f) * 8 + 12;
    } else if (biome < 0.1f) {
        height = terrainNoise.OctaveNoise2D(worldX * scale, worldZ * scale, 6, 0.5f) * 20 + 40;
    } else {
        height = terrainNoise.OctaveNoise2D(worldX * scale * 0.5f, worldZ * scale * 0.5f, 6, 0.5f) * 30 + 50;
    }

    float detail = terrainNoise.OctaveNoise2D(worldX * 0.05f, worldZ * 0.05f, 2, 0.5f) * 4;
    return height + detail;
}