#pragma once
#include "raylib.h"

class Player {
public:
    Player();
    ~Player() = default;

    void Update(float dt);
    void Draw();

    Vector3 GetPosition() const { return position_; }
    Vector3 GetEyePosition() const;
    Vector3 GetDirection() const;
Vector3 GetForward() const;

void SetPosition(Vector3 pos) { position_ = pos; }

float GetWidth() const { return width_; }
    float GetHeight() const { return height_; }

    bool IsOnGround() const { return onGround_; }

    Camera3D GetCamera() const { return camera_; }

private:
    Vector3 position_;
    Vector3 velocity_;
    Camera3D camera_;
    float yaw_ = 0.0f;
    float pitch_ = 0.0f;
    float width_ = 0.6f;
    float height_ = 1.8f;
    float eyeHeight_ = 1.62f;
    bool onGround_ = false;
    float moveSpeed_ = 4.317f;
    float jumpSpeed_ = 8.0f;
    float gravity_ = 28.0f;

    void HandleInput(float dt);
    void ApplyPhysics(float dt);
    void UpdateCamera();
    void CheckCollisions();
    void ResolveCollisionAxis(float& pos, float& vel, float size, int axis);
};