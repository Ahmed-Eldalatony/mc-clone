#pragma once
#include "raylib.h"
#include <optional>

struct RaycastHit {
    Vector3 blockPos;
    Vector3 normal;
    float distance;
    int blockX, blockY, blockZ;
};

class Raycast {
public:
    static std::optional<RaycastHit> Cast(Vector3 origin, Vector3 direction, float maxDist);
};