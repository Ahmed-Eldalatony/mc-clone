#pragma once
#include <raylib.h>

class World;

class Player {
public:
    Vector3 position;
    Vector3 velocity;
    float yaw;
    float pitch;
    float speed;
    float sensitivity;
    float gravity;
    float jumpForce;
    bool onGround;
    bool flying;

    Player();

    void update(float dt, World& world);
    void getLookVector(Vector3& out) const;
    Camera3D getCamera() const;
    void spawn(World& world);

private:
    bool isBlocked(float x, float y, float z, World& world);
    void collide(Vector3& pos, Vector3& vel, World& world, float dt);
};
