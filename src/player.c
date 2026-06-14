#include "player.h"
#include <math.h>

void player_init(Player* player) {
    player->position = (Vector3){0, 100, 0};
    player->velocity = (Vector3){0, 0, 0};
    player->yaw = 0.0f;
    player->pitch = 0.0f;
    player->onGround = false;
    player->sprinting = false;
    player->selectedBlock = BLOCK_DIRT;
    player->hotbarIndex = 0;

    // Initialize hotbar
    player->hotbar[0] = BLOCK_DIRT;
    player->hotbar[1] = BLOCK_STONE;
    player->hotbar[2] = BLOCK_WOOD;
    player->hotbar[3] = BLOCK_PLANKS;
    player->hotbar[4] = BLOCK_COBBLESTONE;
    player->hotbar[5] = BLOCK_GLASS;
    player->hotbar[6] = BLOCK_SAND;
    player->hotbar[7] = BLOCK_LEAVES;
    player->hotbar[8] = BLOCK_GRASS;
}

void player_handle_input(Player* player) {
    // Mouse look
    Vector2 mouseDelta = GetMouseDelta();
    player->yaw -= mouseDelta.x * 0.003f;
    player->pitch -= mouseDelta.y * 0.003f;

    // Clamp pitch
    if (player->pitch > 1.5f) player->pitch = 1.5f;
    if (player->pitch < -1.5f) player->pitch = -1.5f;

    // Sprint
    player->sprinting = IsKeyDown(KEY_LEFT_SHIFT);

    // Hotbar selection
    if (IsKeyPressed(KEY_ONE)) player->hotbarIndex = 0;
    if (IsKeyPressed(KEY_TWO)) player->hotbarIndex = 1;
    if (IsKeyPressed(KEY_THREE)) player->hotbarIndex = 2;
    if (IsKeyPressed(KEY_FOUR)) player->hotbarIndex = 3;
    if (IsKeyPressed(KEY_FIVE)) player->hotbarIndex = 4;
    if (IsKeyPressed(KEY_SIX)) player->hotbarIndex = 5;
    if (IsKeyPressed(KEY_SEVEN)) player->hotbarIndex = 6;
    if (IsKeyPressed(KEY_EIGHT)) player->hotbarIndex = 7;
    if (IsKeyPressed(KEY_NINE)) player->hotbarIndex = 8;

    // Scroll wheel for hotbar
    int wheel = (int)GetMouseWheelMove();
    if (wheel != 0) {
        player->hotbarIndex -= wheel;
        if (player->hotbarIndex < 0) player->hotbarIndex = 8;
        if (player->hotbarIndex > 8) player->hotbarIndex = 0;
    }

    player->selectedBlock = (BlockType)player->hotbar[player->hotbarIndex];
}

void player_update(Player* player, World* world, float delta) {
    // Calculate movement direction
    float moveX = 0;
    float moveZ = 0;

    if (IsKeyDown(KEY_W)) moveZ += 1;
    if (IsKeyDown(KEY_S)) moveZ -= 1;
    if (IsKeyDown(KEY_A)) moveX -= 1;
    if (IsKeyDown(KEY_D)) moveX += 1;

    // Normalize movement
    float length = sqrtf(moveX * moveX + moveZ * moveZ);
    if (length > 0) {
        moveX /= length;
        moveZ /= length;
    }

    // Apply rotation to movement
    float sinYaw = sinf(player->yaw);
    float cosYaw = cosf(player->yaw);
    float finalX = moveX * cosYaw - moveZ * sinYaw;
    float finalZ = moveX * sinYaw + moveZ * cosYaw;

    // Apply speed
    float speed = player->sprinting ? PLAYER_SPRINT_SPEED : PLAYER_SPEED;
    player->velocity.x = finalX * speed;
    player->velocity.z = finalZ * speed;

    // Apply gravity
    player->velocity.y -= GRAVITY * delta;

    // Jump
    if (IsKeyPressed(KEY_SPACE) && player->onGround) {
        player->velocity.y = PLAYER_JUMP_FORCE;
        player->onGround = false;
    }

    // Move with collision detection
    Vector3 newPos = player->position;

    // X movement
    newPos.x += player->velocity.x * delta;
    if (world_get_block(world, (int)(newPos.x + PLAYER_WIDTH / 2), (int)newPos.y, (int)newPos.z) != BLOCK_AIR ||
        world_get_block(world, (int)(newPos.x - PLAYER_WIDTH / 2), (int)newPos.y, (int)newPos.z) != BLOCK_AIR) {
        newPos.x = player->position.x;
        player->velocity.x = 0;
    }

    // Z movement
    newPos.z += player->velocity.z * delta;
    if (world_get_block(world, (int)newPos.x, (int)newPos.y, (int)(newPos.z + PLAYER_WIDTH / 2)) != BLOCK_AIR ||
        world_get_block(world, (int)newPos.x, (int)newPos.y, (int)(newPos.z - PLAYER_WIDTH / 2)) != BLOCK_AIR) {
        newPos.z = player->position.z;
        player->velocity.z = 0;
    }

    // Y movement
    newPos.y += player->velocity.y * delta;
    player->onGround = false;

    if (player->velocity.y < 0) {
        // Falling - check below
        if (world_get_block(world, (int)newPos.x, (int)(newPos.y - 0.1f), (int)newPos.z) != BLOCK_AIR) {
            newPos.y = (int)newPos.y + 0.1f;
            player->velocity.y = 0;
            player->onGround = true;
        }
    } else if (player->velocity.y > 0) {
        // Jumping - check above
        if (world_get_block(world, (int)newPos.x, (int)(newPos.y + PLAYER_HEIGHT), (int)newPos.z) != BLOCK_AIR) {
            newPos.y = player->position.y;
            player->velocity.y = 0;
        }
    }

    player->position = newPos;
}

Ray player_get_look_ray(Player* player) {
    Ray ray;
    ray.position = player->position;
    ray.position.y += PLAYER_HEIGHT - 0.2f;

    ray.direction = (Vector3){
        cosf(player->pitch) * sinf(player->yaw),
        sinf(player->pitch),
        cosf(player->pitch) * cosf(player->yaw)
    };

    return ray;
}

bool player_place_block(Player* player, World* world) {
    Ray ray = player_get_look_ray(player);

    // Simple raycasting
    for (float t = 0; t < PLAYER_REACH; t += 0.1f) {
        int x = (int)(ray.position.x + ray.direction.x * t);
        int y = (int)(ray.position.y + ray.direction.y * t);
        int z = (int)(ray.position.z + ray.direction.z * t);

        BlockType block = world_get_block(world, x, y, z);
        if (block != BLOCK_AIR && block != BLOCK_WATER) {
            // Place block at previous position
            int placeX = (int)(ray.position.x + ray.direction.x * (t - 0.1f));
            int placeY = (int)(ray.position.y + ray.direction.y * (t - 0.1f));
            int placeZ = (int)(ray.position.z + ray.direction.z * (t - 0.1f));

            // Don't place inside player
            float distX = fabsf((float)placeX - player->position.x);
            float distZ = fabsf((float)placeZ - player->position.z);
            if (distX < PLAYER_WIDTH && distZ < PLAYER_WIDTH &&
                placeY >= (int)player->position.y && placeY <= (int)(player->position.y + PLAYER_HEIGHT)) {
                return false;
            }

            world_set_block(world, placeX, placeY, placeZ, player->selectedBlock);
            return true;
        }
    }
    return false;
}

bool player_break_block(Player* player, World* world) {
    Ray ray = player_get_look_ray(player);

    for (float t = 0; t < PLAYER_REACH; t += 0.1f) {
        int x = (int)(ray.position.x + ray.direction.x * t);
        int y = (int)(ray.position.y + ray.direction.y * t);
        int z = (int)(ray.position.z + ray.direction.z * t);

        BlockType block = world_get_block(world, x, y, z);
        if (block != BLOCK_AIR && block != BLOCK_WATER && block != BLOCK_BEDROCK) {
            world_set_block(world, x, y, z, BLOCK_AIR);
            return true;
        }
    }
    return false;
}
