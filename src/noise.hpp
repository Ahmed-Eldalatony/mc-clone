#pragma once

class SimplexNoise {
    int permutations[512];
public:
    SimplexNoise(int seed = 42);
    double noise2D(double x, double y) const;
    double noise3D(double x, double y, double z) const;
    double octave2D(double x, double y, int octaves, double persistence = 0.5) const;
    double octave3D(double x, double y, double z, int octaves, double persistence = 0.5) const;
};
