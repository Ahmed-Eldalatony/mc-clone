#include "player.hpp"
#include "world.hpp"
#include "block.hpp"
#include <cmath>

Player::Player()
    : position({0, 0, 0}), velocity({0, 0, 0}),
      yaw(0), pitch(0), speed(5.0f), sensitivity(0.003f),
      gravity(-25.0f), jumpForce(8.0f),
      onGround(false), flying(false) {
}

Camera3D Player::getCamera() const {
    Camera3D cam = {0};
    cam.position = {position.x, position.y + 1.6f, position.z};
    cam.target = {position.x + cosf(yaw) * cosf(pitch),
                  position.y + 1.6f + sinf(pitch),
                  position.z + sinf(yaw) * cosf(pitch)};
    cam.up = {0, 1, 0};
    cam.fovy = 75;
    cam.projection = CAMERA_PERSPECTIVE;
    return cam;
}

void Player::getLookVector(Vector3& out) const {
    out.x = cosf(yaw) * cosf(pitch);
    out.y = sinf(pitch);
    out.z = sinf(yaw) * cosf(pitch);
}

bool Player::isBlocked(float x, float y, float z, World& world) {
    int bx = (int)floorf(x);
    int by = (int)floorf(y);
    int bz = (int)floorf(z);
    uint8_t block = world.getBlock(bx, by, bz);
    if (block == 0) return false;
    const auto& info = getBlockInfo((BlockType)block);
    return info.solid;
}

void Player::collide(Vector3& pos, Vector3& vel, World& world, float dt) {
    float rad = 0.3f;
    float height = 1.8f;
    float eyeHeight = 1.6f;

    float hw = rad;
    float hh = height;

    auto collides = [&](float px, float py, float pz) -> bool {
        for (float dy = 0; dy < hh; dy += 0.5f) {
            if (isBlocked(px - hw, py + dy, pz - hw, world)) return true;
            if (isBlocked(px + hw, py + dy, pz - hw, world)) return true;
            if (isBlocked(px - hw, py + dy, pz + hw, world)) return true;
            if (isBlocked(px + hw, py + dy, pz + hw, world)) return true;
            if (isBlocked(px - hw, py + dy + 0.25f, pz - hw, world)) return true;
            if (isBlocked(px + hw, py + dy + 0.25f, pz - hw, world)) return true;
            if (isBlocked(px - hw, py + dy + 0.25f, pz + hw, world)) return true;
            if (isBlocked(px + hw, py + dy + 0.25f, pz + hw, world)) return true;
        }
        return isBlocked(px - hw, py + hh, pz - hw, world) ||
               isBlocked(px + hw, py + hh, pz - hw, world) ||
               isBlocked(px - hw, py + hh, pz + hw, world) ||
               isBlocked(px + hw, py + hh, pz + hw, world);
    };

    float nx = pos.x + vel.x * dt;
    if (!collides(nx, pos.y, pos.z)) {
        pos.x = nx;
    } else {
        vel.x = 0;
    }

    float ny = pos.y + vel.y * dt;
    if (!collides(pos.x, ny, pos.z)) {
        pos.y = ny;
        onGround = false;
    } else {
        if (vel.y < 0) onGround = true;
        vel.y = 0;
    }

    float nz = pos.z + vel.z * dt;
    if (!collides(pos.x, pos.y, nz)) {
        pos.z = nz;
    } else {
        vel.z = 0;
    }

    if (pos.y < -10) {
        position.y = 40;
        position.x = 0;
        position.z = 0;
        vel = {0, 0, 0};
    }
}

void Player::update(float dt, World& world) {
    Vector2 mouseDelta = GetMouseDelta();
    yaw -= mouseDelta.x * sensitivity;
    pitch -= mouseDelta.y * sensitivity;
    if (pitch > PI / 2 - 0.01f) pitch = PI / 2 - 0.01f;
    if (pitch < -PI / 2 + 0.01f) pitch = -PI / 2 + 0.01f;

    float forward = 0, strafe = 0;
    if (IsKeyDown(KEY_W)) forward = 1;
    if (IsKeyDown(KEY_S)) forward = -1;
    if (IsKeyDown(KEY_A)) strafe = -1;
    if (IsKeyDown(KEY_D)) strafe = 1;

    Vector3 fwd = {cosf(yaw), 0, sinf(yaw)};
    Vector3 right = {cosf(yaw + PI/2), 0, sinf(yaw + PI/2)};

    if (IsKeyPressed(KEY_SPACE) && onGround) {
        velocity.y = jumpForce;
        onGround = false;
    }
    if (IsKeyPressed(KEY_LEFT_SHIFT)) {
        flying = !flying;
    }

    float spd = speed;
    if (IsKeyDown(KEY_LEFT_CONTROL)) spd *= 2.0f;

    if (flying) {
        Vector3 up = {0, 1, 0};
        velocity.x = (fwd.x * forward + right.x * strafe) * spd;
        velocity.z = (fwd.z * forward + right.z * strafe) * spd;
        if (IsKeyDown(KEY_SPACE)) velocity.y = spd;
        else if (IsKeyDown(KEY_LEFT_SHIFT)) velocity.y = -spd;
        else velocity.y = 0;
        position.x += velocity.x * dt;
        position.y += velocity.y * dt;
        position.z += velocity.z * dt;
    } else {
        velocity.x = (fwd.x * forward + right.x * strafe) * spd;
        velocity.z = (fwd.z * forward + right.z * strafe) * spd;
        velocity.y += gravity * dt;
        collide(position, velocity, world, dt);
    }
}

void Player::spawn(World& world) {
    for (int x = -2; x <= 2; x++) {
        for (int z = -2; z <= 2; z++) {
            for (int y = 60; y > 0; y--) {
                uint8_t block = world.getBlock(x, y, z);
                if (block != 0 && getBlockInfo((BlockType)block).solid) {
                    position = {(float)x, (float)y + 2, (float)z};
                    velocity = {0, 0, 0};
                    onGround = true;
                    return;
                }
            }
        }
    }
    position = {0, 40, 0};
    velocity = {0, 0, 0};
}
