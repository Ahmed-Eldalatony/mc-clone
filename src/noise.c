#include "noise.h"
#include <math.h>

static const int permutation[] = {
    151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,
    140,36,103,30,69,142,8,99,37,240,21,10,23,190,6,148,
    247,120,234,75,0,26,197,62,94,252,219,203,117,35,11,32,
    57,177,33,88,237,149,56,87,174,20,125,136,171,168,68,175,
    74,165,71,134,139,48,27,166,77,146,158,231,83,111,229,122,
    60,211,133,230,220,105,92,41,55,46,245,40,244,102,143,54,
    65,25,63,161,1,216,80,73,209,76,132,187,208,89,18,169,
    200,196,135,130,116,188,159,86,164,100,109,198,173,186,3,64,
    52,217,226,250,124,123,5,202,38,147,118,126,255,82,85,212,
    207,206,59,227,47,16,58,17,182,189,28,42,223,183,170,213,
    119,248,152,2,44,154,163,70,221,153,101,155,167,43,172,9,
    129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,104,
    218,246,97,228,251,34,242,193,238,210,144,12,191,179,162,241,
    81,51,145,235,249,14,239,107,49,192,214,31,181,199,106,157,
    184,84,204,176,115,121,50,45,127,4,150,254,138,236,205,93,
    222,114,67,29,24,72,243,141,128,195,78,66,215,61,156,180
};

void noise_init(NoiseState* state, uint32_t seed) {
    // Initialize with permutation table
    for (int i = 0; i < 256; i++) {
        state->perm[i] = permutation[i];
        state->perm[i + 256] = permutation[i];
    }

    // Shuffle based on seed
    for (int i = 255; i > 0; i--) {
        seed = seed * 1664525 + 1013904223;
        int j = (seed >> 16) % (i + 1);
        uint8_t temp = state->perm[i];
        state->perm[i] = state->perm[j];
        state->perm[j] = temp;
        state->perm[i + 256] = state->perm[i];
    }
}

static double fade(double t) {
    return t * t * t * (t * (t * 6 - 15) + 10);
}

static double lerp(double t, double a, double b) {
    return a + t * (b - a);
}

static double grad(int hash, double x, double y, double z) {
    int h = hash & 15;
    double u = h < 8 ? x : y;
    double v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

double noise_perlin2d(NoiseState* state, double x, double y) {
    int X = (int)floor(x) & 255;
    int Y = (int)floor(y) & 255;

    x -= floor(x);
    y -= floor(y);

    double u = fade(x);
    double v = fade(y);

    int A = state->perm[X] + Y;
    int B = state->perm[X + 1] + Y;

    return lerp(v,
        lerp(u,
            grad(state->perm[A], x, y, 0),
            grad(state->perm[B], x - 1, y, 0)
        ),
        lerp(u,
            grad(state->perm[A + 1], x, y - 1, 0),
            grad(state->perm[B + 1], x - 1, y - 1, 0)
        )
    );
}

double noise_perlin3d(NoiseState* state, double x, double y, double z) {
    int X = (int)floor(x) & 255;
    int Y = (int)floor(y) & 255;
    int Z = (int)floor(z) & 255;

    x -= floor(x);
    y -= floor(y);
    z -= floor(z);

    double u = fade(x);
    double v = fade(y);
    double w = fade(z);

    int A = state->perm[X] + Y;
    int AA = state->perm[A] + Z;
    int AB = state->perm[A + 1] + Z;
    int B = state->perm[X + 1] + Y;
    int BA = state->perm[B] + Z;
    int BB = state->perm[B + 1] + Z;

    return lerp(w,
        lerp(v,
            lerp(u,
                grad(state->perm[AA], x, y, z),
                grad(state->perm[BA], x - 1, y, z)
            ),
            lerp(u,
                grad(state->perm[AB], x, y - 1, z),
                grad(state->perm[BB], x - 1, y - 1, z)
            )
        ),
        lerp(v,
            lerp(u,
                grad(state->perm[AA + 1], x, y, z - 1),
                grad(state->perm[BA + 1], x - 1, y, z - 1)
            ),
            lerp(u,
                grad(state->perm[AB + 1], x, y - 1, z - 1),
                grad(state->perm[BB + 1], x - 1, y - 1, z - 1)
            )
        )
    );
}

double noise_octave2d(NoiseState* state, double x, double y, int octaves, double persistence) {
    double total = 0;
    double frequency = 1;
    double amplitude = 1;
    double max_value = 0;

    for (int i = 0; i < octaves; i++) {
        total += noise_perlin2d(state, x * frequency, y * frequency) * amplitude;
        max_value += amplitude;
        amplitude *= persistence;
        frequency *= 2;
    }

    return total / max_value;
}

double noise_octave3d(NoiseState* state, double x, double y, double z, int octaves, double persistence) {
    double total = 0;
    double frequency = 1;
    double amplitude = 1;
    double max_value = 0;

    for (int i = 0; i < octaves; i++) {
        total += noise_perlin3d(state, x * frequency, y * frequency, z * frequency) * amplitude;
        max_value += amplitude;
        amplitude *= persistence;
        frequency *= 2;
    }

    return total / max_value;
}
