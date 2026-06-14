#include "raycast.h"
#include "block.h"
#include "world.h"
#include "raymath.h"
#include <cfloat>
#include <cmath>

std::optional<RaycastHit> Raycast::Cast(Vector3 origin, Vector3 direction, float maxDist) {
    extern World* g_world;
    if (!g_world) return std::nullopt;

    int x = (int)floorf(origin.x);
    int y = (int)floorf(origin.y);
    int z = (int)floorf(origin.z);

    int stepX = direction.x > 0 ? 1 : (direction.x < 0 ? -1 : 0);
    int stepY = direction.y > 0 ? 1 : (direction.y < 0 ? -1 : 0);
    int stepZ = direction.z > 0 ? 1 : (direction.z < 0 ? -1 : 0);

    float tMaxX = (direction.x != 0) ? ((stepX > 0 ? (x + 1 - origin.x) : (x - origin.x)) / direction.x) : FLT_MAX;
    float tMaxY = (direction.y != 0) ? ((stepY > 0 ? (y + 1 - origin.y) : (y - origin.y)) / direction.y) : FLT_MAX;
    float tMaxZ = (direction.z != 0) ? ((stepZ > 0 ? (z + 1 - origin.z) : (z - origin.z)) / direction.z) : FLT_MAX;

    float tDeltaX = (direction.x != 0) ? fabsf(1.0f / direction.x) : FLT_MAX;
    float tDeltaY = (direction.y != 0) ? fabsf(1.0f / direction.y) : FLT_MAX;
    float tDeltaZ = (direction.z != 0) ? fabsf(1.0f / direction.z) : FLT_MAX;

    int prevX = x, prevY = y, prevZ = z;
    float t = 0;

    for (int i = 0; i < 200 && t < maxDist; i++) {
        BlockType bt = g_world->GetBlock(x, y, z);
        if (bt != BlockType::Air && IsBlockSolid(bt)) {
            return RaycastHit{
                {(float)x, (float)y, (float)z},
                {(float)(x - prevX), (float)(y - prevY), (float)(z - prevZ)},
                t,
                x, y, z
            };
        }

        prevX = x; prevY = y; prevZ = z;

        if (tMaxX < tMaxY) {
            if (tMaxX < tMaxZ) {
                x += stepX;
                t = tMaxX;
                tMaxX += tDeltaX;
            } else {
                z += stepZ;
                t = tMaxZ;
                tMaxZ += tDeltaZ;
            }
        } else {
            if (tMaxY < tMaxZ) {
                y += stepY;
                t = tMaxY;
                tMaxY += tDeltaY;
            } else {
                z += stepZ;
                t = tMaxZ;
                tMaxZ += tDeltaZ;
            }
        }
    }

    return std::nullopt;
}