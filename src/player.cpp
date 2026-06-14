#include "player.hpp"
#include <cmath>

Player::Player() : position{0, 80, 0}, velocity{0, 0, 0}, yaw(0), pitch(0), onGround(false), flying(false), noclip(false) {}

void Player::update(float deltaTime, World& world) {
    handleInput(deltaTime);
    applyPhysics(deltaTime, world);
}

void Player::updateCamera(Camera3D& camera) {
    Vector3 eye = getEyePosition();
    Vector3 dir = getDirection();
    
    camera.position = eye;
    camera.target = Vector3{eye.x + dir.x, eye.y + dir.y, eye.z + dir.z};
    camera.up = Vector3{0, 1, 0};
}

void Player::setPosition(float x, float y, float z) {
    position = Vector3{x, y, z};
}

Vector3 Player::getEyePosition() const {
    return Vector3{position.x, position.y + PLAYER_HEIGHT - 0.2f, position.z};
}

Vector3 Player::getDirection() const {
    float cy = std::cos(pitch);
    float sy = std::sin(pitch);
    float cx = std::cos(yaw);
    float sx = std::sin(yaw);
    
    return Vector3{
        cx * cy,
        sy,
        sx * cy
    };
}

void Player::moveForward(float amount) {
    float cx = std::cos(yaw);
    float sx = std::sin(yaw);
    position.x += cx * amount;
    position.z += sx * amount;
}

void Player::moveRight(float amount) {
    float cx = std::cos(yaw + PI / 2.0f);
    float sx = std::sin(yaw + PI / 2.0f);
    position.x += cx * amount;
    position.z += sx * amount;
}

void Player::moveUp(float amount) {
    position.y += amount;
}

void Player::jump() {
    if (onGround && !flying) {
        velocity.y = JUMP_FORCE;
        onGround = false;
    }
}

void Player::toggleFlying() {
    flying = !flying;
    if (flying) {
        velocity = Vector3{0, 0, 0};
    }
}

void Player::toggleNoclip() {
    noclip = !noclip;
}

void Player::handleInput(float deltaTime) {
    float speed = flying ? FLY_SPEED : WALK_SPEED;
    float moveSpeed = speed * deltaTime;
    
    if (IsKeyDown(KEY_W)) {
        moveForward(moveSpeed);
    }
    if (IsKeyDown(KEY_S)) {
        moveForward(-moveSpeed);
    }
    if (IsKeyDown(KEY_A)) {
        moveRight(-moveSpeed);
    }
    if (IsKeyDown(KEY_D)) {
        moveRight(moveSpeed);
    }
    
    if (flying) {
        if (IsKeyDown(KEY_SPACE)) {
            moveUp(moveSpeed);
        }
        if (IsKeyDown(KEY_LEFT_SHIFT)) {
            moveUp(-moveSpeed);
        }
    } else {
        if (IsKeyPressed(KEY_SPACE)) {
            jump();
        }
    }
    
    // Mouse look
    if (IsWindowFocused()) {
        Vector2 mouseDelta = GetMouseDelta();
        yaw -= mouseDelta.x * 0.003f;
        pitch -= mouseDelta.y * 0.003f;
        
        // Clamp pitch
        pitch = clamp(pitch, -PI / 2.0f + 0.01f, PI / 2.0f - 0.01f);
        
        // Normalize yaw
        if (yaw > 2.0f * PI) yaw -= 2.0f * PI;
        if (yaw < 0) yaw += 2.0f * PI;
        
        HideCursor();
        DisableCursor();
    }
}

void Player::applyPhysics(float deltaTime, World& world) {
    if (noclip) return;
    
    if (!flying) {
        // Apply gravity
        velocity.y -= GRAVITY * deltaTime;
        
        // Apply drag
        velocity.x *= 0.9f;
        velocity.z *= 0.9f;
    } else {
        velocity = Vector3{0, 0, 0};
    }
    
    // Apply velocity
    Vector3 newPos = {
        position.x + velocity.x * deltaTime,
        position.y + velocity.y * deltaTime,
        position.z + velocity.z * deltaTime
    };
    
    // Collision detection
    if (checkCollision(newPos, world)) {
        resolveCollision(newPos, position, world);
    }
    
    position = newPos;
    
    // Check if on ground
    onGround = false;
    Vector3 groundPos = {
        position.x,
        position.y - 0.01f,
        position.z
    };
    if (checkCollision(groundPos, world)) {
        onGround = true;
        velocity.y = 0;
    }
    
    // Terminal velocity
    if (velocity.y < -50.0f) {
        velocity.y = -50.0f;
    }
}

bool Player::checkCollision(const Vector3& pos, World& world) const {
    BoundingBox box = getBoundingBox(pos);
    
    int minX = static_cast<int>(std::floor(box.min.x));
    int maxX = static_cast<int>(std::floor(box.max.x));
    int minY = static_cast<int>(std::floor(box.min.y));
    int maxY = static_cast<int>(std::floor(box.max.y));
    int minZ = static_cast<int>(std::floor(box.min.z));
    int maxZ = static_cast<int>(std::floor(box.max.z));
    
    for (int x = minX; x <= maxX; x++) {
        for (int y = minY; y <= maxY; y++) {
            for (int z = minZ; z <= maxZ; z++) {
                if (world.isBlockSolid(x, y, z)) {
                    Vector3 blockMin = {static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
                    Vector3 blockMax = {static_cast<float>(x + 1), static_cast<float>(y + 1), static_cast<float>(z + 1)};
                    
                    if (box.min.x < blockMax.x && box.max.x > blockMin.x &&
                        box.min.y < blockMax.y && box.max.y > blockMin.y &&
                        box.min.z < blockMax.z && box.max.z > blockMin.z) {
                        return true;
                    }
                }
            }
        }
    }
    
    return false;
}

void Player::resolveCollision(Vector3& newPos, const Vector3& oldPos, World& world) {
    // Try X axis
    Vector3 testPos = {newPos.x, oldPos.y, oldPos.z};
    if (!checkCollision(testPos, world)) {
        newPos.x = testPos.x;
        newPos.y = testPos.y;
        newPos.z = testPos.z;
        velocity.x = 0;
    }
    
    // Try Y axis
    testPos = {newPos.x, newPos.y, oldPos.z};
    if (!checkCollision(testPos, world)) {
        newPos.y = testPos.y;
        newPos.z = testPos.z;
        velocity.y = 0;
    } else {
        velocity.y = 0;
    }
    
    // Try Z axis
    testPos = {newPos.x, newPos.y, newPos.z};
    if (!checkCollision(testPos, world)) {
        newPos.z = testPos.z;
        velocity.z = 0;
    }
    
    // If still colliding, go back to old position
    if (checkCollision(newPos, world)) {
        newPos = oldPos;
        velocity = Vector3{0, 0, 0};
    }
}

BoundingBox Player::getBoundingBox(const Vector3& pos) const {
    float halfWidth = PLAYER_WIDTH / 2.0f;
    return BoundingBox{
        Vector3{pos.x - halfWidth, pos.y, pos.z - halfWidth},
        Vector3{pos.x + halfWidth, pos.y + PLAYER_HEIGHT, pos.z + halfWidth}
    };
}
