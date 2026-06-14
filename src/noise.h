#pragma once
#include <cstdint>
#include <array>

class PerlinNoise {
public:
    PerlinNoise(uint32_t seed = 0);
    ~PerlinNoise() = default;

    float Noise2D(float x, float z) const;
    float Noise3D(float x, float y, float z) const;

    float OctaveNoise2D(float x, float z, int octaves, float persistence) const;
    float OctaveNoise3D(float x, float y, float z, int octaves, float persistence) const;

private:
    std::array<int, 512> perm_;
    float Fade(float t) const;
    float Lerp(float t, float a, float b) const;
    float Grad2D(int hash, float x, float z) const;
    float Grad3D(int hash, float x, float y, float z) const;
};

float GetTerrainHeight(int worldX, int worldZ);

extern PerlinNoise terrainNoise;
extern PerlinNoise caveNoise;
extern PerlinNoise biomeNoise;