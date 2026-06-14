#include "raycast.hpp"
#include "block.hpp"
#include <cmath>
#include <algorithm>

bool raycastVoxel(Vector3 origin, Vector3 direction, float maxDist,
                  const std::function<uint8_t(int,int,int)>& getBlock,
                  RaycastHit& out) {
    float dx = direction.x;
    float dy = direction.y;
    float dz = direction.z;

    int bx = (int)floorf(origin.x);
    int by = (int)floorf(origin.y);
    int bz = (int)floorf(origin.z);

    int stepX = (dx > 0) ? 1 : -1;
    int stepY = (dy > 0) ? 1 : -1;
    int stepZ = (dz > 0) ? 1 : -1;

    float tDeltaX = (dx != 0) ? fabsf(1.0f / dx) : INFINITY;
    float tDeltaY = (dy != 0) ? fabsf(1.0f / dy) : INFINITY;
    float tDeltaZ = (dz != 0) ? fabsf(1.0f / dz) : INFINITY;

    float tMaxX = (dx != 0) ? ((dx > 0 ? (bx + 1 - origin.x) : (origin.x - bx)) / dx) : INFINITY;
    float tMaxY = (dy != 0) ? ((dy > 0 ? (by + 1 - origin.y) : (origin.y - by)) / dy) : INFINITY;
    float tMaxZ = (dz != 0) ? ((dz > 0 ? (bz + 1 - origin.z) : (origin.z - bz)) / dz) : INFINITY;

    int prevBx = bx, prevBy = by, prevBz = bz;
    int faceX = 0, faceY = 0, faceZ = 0;

    for (int i = 0; i < 200; i++) {
        uint8_t block = getBlock(bx, by, bz);
        if (block != 0 && getBlockInfo((BlockType)block).solid) {
            out.hit = true;
            out.blockX = bx; out.blockY = by; out.blockZ = bz;
            out.prevX = prevBx; out.prevY = prevBy; out.prevZ = prevBz;
            out.faceX = faceX; out.faceY = faceY; out.faceZ = faceZ;

            float t = fminf(fminf(tMaxX, tMaxY), tMaxZ);
            out.distance = t;
            return true;
        }

        prevBx = bx; prevBy = by; prevBz = bz;

        if (tMaxX < tMaxY) {
            if (tMaxX < tMaxZ) {
                bx += stepX;
                tMaxX += tDeltaX;
                faceX = -stepX; faceY = 0; faceZ = 0;
            } else {
                bz += stepZ;
                tMaxZ += tDeltaZ;
                faceX = 0; faceY = 0; faceZ = -stepZ;
            }
        } else {
            if (tMaxY < tMaxZ) {
                by += stepY;
                tMaxY += tDeltaY;
                faceX = 0; faceY = -stepY; faceZ = 0;
            } else {
                bz += stepZ;
                tMaxZ += tDeltaZ;
                faceX = 0; faceY = 0; faceZ = -stepZ;
            }
        }
    }

    out.hit = false;
    return false;
}
