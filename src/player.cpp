#include "player.h"
#include "world.h"
#include "raymath.h"
#include "block.h"

Player::Player() {
    position_ = {0, 80, 0};
    velocity_ = {0, 0, 0};
    camera_.position = {0, 80, 0};
    camera_.target = {0, 80, -1};
    camera_.up = {0, 1, 0};
    camera_.fovy = 70.0f;
    camera_.projection = CAMERA_PERSPECTIVE;
}

Vector3 Player::GetEyePosition() const {
    return {position_.x, position_.y + eyeHeight_, position_.z};
}

Vector3 Player::GetDirection() const {
    return Vector3Normalize(Vector3Subtract(camera_.target, camera_.position));
}

Vector3 Player::GetForward() const {
    Vector3 dir = GetDirection();
    dir.y = 0;
    return Vector3Normalize(dir);
}

void Player::Update(float dt) {
    HandleInput(dt);
    ApplyPhysics(dt);
    UpdateCamera();
}

void Player::HandleInput(float dt) {
    yaw_ -= GetMouseDelta().x * 0.002f;
    pitch_ -= GetMouseDelta().y * 0.002f;
    pitch_ = Clamp(pitch_, -PI / 2.0f + 0.01f, PI / 2.0f - 0.01f);

    Vector3 forward = GetForward();
    Vector3 right = {forward.z, 0, -forward.x};

    Vector3 moveDir = {0};
    if (IsKeyDown(KEY_W)) moveDir = Vector3Add(moveDir, forward);
    if (IsKeyDown(KEY_S)) moveDir = Vector3Subtract(moveDir, forward);
    if (IsKeyDown(KEY_A)) moveDir = Vector3Subtract(moveDir, right);
    if (IsKeyDown(KEY_D)) moveDir = Vector3Add(moveDir, right);

    float speed = IsKeyDown(KEY_LEFT_CONTROL) ? moveSpeed_ * 1.5f : moveSpeed_;
    if (Vector3Length(moveDir) > 0) {
        moveDir = Vector3Normalize(moveDir);
        velocity_.x = moveDir.x * speed;
        velocity_.z = moveDir.z * speed;
    } else {
        velocity_.x *= 0.8f;
        velocity_.z *= 0.8f;
    }

    if (IsKeyPressed(KEY_SPACE) && onGround_) {
        velocity_.y = jumpSpeed_;
        onGround_ = false;
    }
}

void Player::ApplyPhysics(float dt) {
    velocity_.y -= gravity_ * dt;

    position_.x += velocity_.x * dt;
    CheckCollisions();
    ResolveCollisionAxis(position_.x, velocity_.x, width_, 0);

    position_.y += velocity_.y * dt;
    CheckCollisions();
    ResolveCollisionAxis(position_.y, velocity_.y, height_, 1);

    position_.z += velocity_.z * dt;
    CheckCollisions();
    ResolveCollisionAxis(position_.z, velocity_.z, width_, 2);
}

void Player::CheckCollisions() {}

void Player::ResolveCollisionAxis(float& pos, float& vel, float size, int axis) {
    float halfSize = size / 2.0f;
    float minX = position_.x - halfSize;
    float maxX = position_.x + halfSize;
    float minY = position_.y;
    float maxY = position_.y + height_;
    float minZ = position_.z - halfSize;
    float maxZ = position_.z + halfSize;

    int startX, endX, startY, endY, startZ, endZ;
    startX = (int)floorf(minX); endX = (int)floorf(maxX);
    startY = (int)floorf(minY); endY = (int)floorf(maxY);
    startZ = (int)floorf(minZ); endZ = (int)floorf(maxZ);

    extern World* g_world;
    if (!g_world) return;

    for (int bx = startX; bx <= endX; bx++) {
        for (int by = startY; by <= endY; by++) {
            for (int bz = startZ; bz <= endZ; bz++) {
                BlockType bt = g_world->GetBlock(bx, by, bz);
                if (!IsBlockSolid(bt)) continue;

                float blockMinX = (float)bx;
                float blockMinY = (float)by;
                float blockMinZ = (float)bz;
                float blockMaxX = blockMinX + 1;
                float blockMaxY = blockMinY + 1;
                float blockMaxZ = blockMinZ + 1;

                bool overlapsX = maxX > blockMinX && minX < blockMaxX;
                bool overlapsY = maxY > blockMinY && minY < blockMaxY;
                bool overlapsZ = maxZ > blockMinZ && minZ < blockMaxZ;

                if (overlapsX && overlapsY && overlapsZ) {
                    if (axis == 0) {
                        if (vel > 0) pos = blockMinX - halfSize;
                        else pos = blockMaxX + halfSize;
                        vel = 0;
                    } else if (axis == 1) {
                        if (vel < 0) { pos = blockMaxY; onGround_ = true; }
                        else pos = blockMinY - height_;
                        vel = 0;
                    } else {
                        if (vel > 0) pos = blockMinZ - halfSize;
                        else pos = blockMaxZ + halfSize;
                        vel = 0;
                    }
                }
            }
        }
    }
}

void Player::UpdateCamera() {
    Vector3 eyePos = GetEyePosition();
    camera_.position = eyePos;
    camera_.target = {
        eyePos.x + cosf(pitch_) * sinf(yaw_),
        eyePos.y + sinf(pitch_),
        eyePos.z + cosf(pitch_) * cosf(yaw_)
    };
    camera_.up = {0, 1, 0};
}

void Player::Draw() {}