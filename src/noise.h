#ifndef NOISE_H
#define NOISE_H

#include <stdint.h>

typedef struct {
    uint8_t perm[512];
} NoiseState;

void noise_init(NoiseState* state, uint32_t seed);
double noise_perlin2d(NoiseState* state, double x, double y);
double noise_perlin3d(NoiseState* state, double x, double y, double z);
double noise_octave2d(NoiseState* state, double x, double y, int octaves, double persistence);
double noise_octave3d(NoiseState* state, double x, double y, double z, int octaves, double persistence);

#endif
