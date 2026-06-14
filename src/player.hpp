#pragma once

#include "utils.hpp"
#include "world.hpp"
#include <raylib.h>

class Player {
public:
    Vector3 position;
    Vector3 velocity;
    float yaw;
    float pitch;
    bool onGround;
    bool flying;
    bool noclip;
    
    Player();
    
    void update(float deltaTime, World& world);
    void updateCamera(Camera3D& camera);
    
    void setPosition(float x, float y, float z);
    Vector3 getEyePosition() const;
    Vector3 getDirection() const;
    
    void moveForward(float amount);
    void moveRight(float amount);
    void moveUp(float amount);
    void jump();
    void toggleFlying();
    void toggleNoclip();
    
private:
    void handleInput(float deltaTime);
    void applyPhysics(float deltaTime, World& world);
    bool checkCollision(const Vector3& pos, World& world) const;
    void resolveCollision(Vector3& newPos, const Vector3& oldPos, World& world);
    
    BoundingBox getBoundingBox(const Vector3& pos) const;
};

