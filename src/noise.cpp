#include "noise.hpp"
#include <cmath>
#include <cstring>
#include <algorithm>
#include <random>

static const int grad3[12][3] = {
    {1,1,0},{-1,1,0},{1,-1,0},{-1,-1,0},
    {1,0,1},{-1,0,1},{1,0,-1},{-1,0,-1},
    {0,1,1},{0,-1,1},{0,1,-1},{0,-1,-1}
};

static double dot3(const int g[3], double x, double y, double z) {
    return g[0]*x + g[1]*y + g[2]*z;
}

SimplexNoise::SimplexNoise(int seed) {
    int p[256];
    for (int i = 0; i < 256; i++) p[i] = i;
    std::mt19937 rng(seed);
    std::shuffle(p, p + 256, rng);
    for (int i = 0; i < 512; i++) permutations[i] = p[i & 255];
}

double SimplexNoise::noise2D(double x, double y) const {
    const double F2 = 0.5 * (sqrt(3.0) - 1.0);
    const double G2 = (3.0 - sqrt(3.0)) / 6.0;

    double s = (x + y) * F2;
    int i = (int)floor(x + s);
    int j = (int)floor(y + s);
    double t = (i + j) * G2;
    double X0 = i - t;
    double Y0 = j - t;
    double x0 = x - X0;
    double y0 = y - Y0;

    int i1, j1;
    if (x0 > y0) { i1 = 1; j1 = 0; }
    else { i1 = 0; j1 = 1; }

    double x1 = x0 - i1 + G2;
    double y1 = y0 - j1 + G2;
    double x2 = x0 - 1.0 + 2.0 * G2;
    double y2 = y0 - 1.0 + 2.0 * G2;

    int ii = i & 255;
    int jj = j & 255;
    int gi0 = permutations[ii + permutations[jj]] % 12;
    int gi1 = permutations[ii + i1 + permutations[jj + j1]] % 12;
    int gi2 = permutations[ii + 1 + permutations[jj + 1]] % 12;

    double n0 = 0, n1 = 0, n2 = 0;
    double t0 = 0.5 - x0*x0 - y0*y0;
    if (t0 > 0) { t0 *= t0; n0 = t0 * t0 * dot3(grad3[gi0], x0, y0, 0); }
    double t1 = 0.5 - x1*x1 - y1*y1;
    if (t1 > 0) { t1 *= t1; n1 = t1 * t1 * dot3(grad3[gi1], x1, y1, 0); }
    double t2 = 0.5 - x2*x2 - y2*y2;
    if (t2 > 0) { t2 *= t2; n2 = t2 * t2 * dot3(grad3[gi2], x2, y2, 0); }

    return 70.0 * (n0 + n1 + n2);
}

double SimplexNoise::noise3D(double x, double y, double z) const {
    const double F3 = 1.0 / 3.0;
    const double G3 = 1.0 / 6.0;

    double s = (x + y + z) * F3;
    int i = (int)floor(x + s);
    int j = (int)floor(y + s);
    int k = (int)floor(z + s);
    double t = (i + j + k) * G3;
    double X0 = i - t;
    double Y0 = j - t;
    double Z0 = k - t;
    double x0 = x - X0;
    double y0 = y - Y0;
    double z0 = z - Z0;

    int i1, j1, k1;
    int i2, j2, k2;
    if (x0 >= y0) {
        if (y0 >= z0) { i1=1; j1=0; k1=0; i2=1; j2=1; k2=0; }
        else if (x0 >= z0) { i1=1; j1=0; k1=0; i2=1; j2=0; k2=1; }
        else { i1=0; j1=0; k1=1; i2=1; j2=0; k2=1; }
    } else {
        if (y0 < z0) { i1=0; j1=0; k1=1; i2=0; j2=1; k2=1; }
        else if (x0 < z0) { i1=0; j1=1; k1=0; i2=0; j2=1; k2=1; }
        else { i1=0; j1=1; k1=0; i2=1; j2=1; k2=0; }
    }

    double x1 = x0 - i1 + G3;
    double y1 = y0 - j1 + G3;
    double z1 = z0 - k1 + G3;
    double x2 = x0 - i2 + 2.0*G3;
    double y2 = y0 - j2 + 2.0*G3;
    double z2 = z0 - k2 + 2.0*G3;
    double x3 = x0 - 1.0 + 3.0*G3;
    double y3 = y0 - 1.0 + 3.0*G3;
    double z3 = z0 - 1.0 + 3.0*G3;

    int ii = i & 255;
    int jj = j & 255;
    int kk = k & 255;

    int gi0 = permutations[ii + permutations[jj + permutations[kk]]] % 12;
    int gi1 = permutations[ii + i1 + permutations[jj + j1 + permutations[kk + k1]]] % 12;
    int gi2 = permutations[ii + i2 + permutations[jj + j2 + permutations[kk + k2]]] % 12;
    int gi3 = permutations[ii + 1 + permutations[jj + 1 + permutations[kk + 1]]] % 12;

    double n0=0,n1=0,n2=0,n3=0;
    double t0 = 0.6 - x0*x0 - y0*y0 - z0*z0;
    if (t0 > 0) { t0 *= t0; n0 = t0 * t0 * dot3(grad3[gi0], x0, y0, z0); }
    double t1 = 0.6 - x1*x1 - y1*y1 - z1*z1;
    if (t1 > 0) { t1 *= t1; n1 = t1 * t1 * dot3(grad3[gi1], x1, y1, z1); }
    double t2 = 0.6 - x2*x2 - y2*y2 - z2*z2;
    if (t2 > 0) { t2 *= t2; n2 = t2 * t2 * dot3(grad3[gi2], x2, y2, z2); }
    double t3 = 0.6 - x3*x3 - y3*y3 - z3*z3;
    if (t3 > 0) { t3 *= t3; n3 = t3 * t3 * dot3(grad3[gi3], x3, y3, z3); }

    return 32.0 * (n0 + n1 + n2 + n3);
}

double SimplexNoise::octave2D(double x, double y, int octaves, double persistence) const {
    double total = 0;
    double freq = 1;
    double amp = 1;
    double maxAmp = 0;
    for (int i = 0; i < octaves; i++) {
        total += noise2D(x * freq, y * freq) * amp;
        maxAmp += amp;
        amp *= persistence;
        freq *= 2;
    }
    return total / maxAmp;
}

double SimplexNoise::octave3D(double x, double y, double z, int octaves, double persistence) const {
    double total = 0;
    double freq = 1;
    double amp = 1;
    double maxAmp = 0;
    for (int i = 0; i < octaves; i++) {
        total += noise3D(x * freq, y * freq, z * freq) * amp;
        maxAmp += amp;
        amp *= persistence;
        freq *= 2;
    }
    return total / maxAmp;
}
