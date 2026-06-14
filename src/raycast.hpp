#pragma once
#include <raylib.h>
#include <cstdint>
#include <functional>

struct RaycastHit {
    bool hit;
    int blockX, blockY, blockZ;
    int prevX, prevY, prevZ;
    int faceX, faceY, faceZ;
    float distance;
};

bool raycastVoxel(Vector3 origin, Vector3 direction, float maxDist,
                  const std::function<uint8_t(int,int,int)>& getBlock,
                  RaycastHit& out);
