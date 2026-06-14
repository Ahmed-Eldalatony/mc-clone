#include "game.hpp"
#include <cmath>
#include <algorithm>
#include <raymath.h>

Game::Game() : state(STATE_PLAYING), running(false), showDebug(false), showInventory(false), selectedSlot(0) {
    // Initialize inventory
    inventory[0] = BLOCK_GRASS;
    inventory[1] = BLOCK_DIRT;
    inventory[2] = BLOCK_STONE;
    inventory[3] = BLOCK_WOOD;
    inventory[4] = BLOCK_PLANKS;
    inventory[5] = BLOCK_GLASS;
    inventory[6] = BLOCK_COBBLESTONE;
    inventory[7] = BLOCK_BRICKS;
    inventory[8] = BLOCK_GLOWSTONE;
    
    // Initialize camera
    camera.position = Vector3{0, 80, 0};
    camera.target = Vector3{0, 80, 1};
    camera.up = Vector3{0, 1, 0};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

Game::~Game() {
    shutdown();
}

bool Game::initialize() {
    if (!renderer.initialize()) {
        return false;
    }
    
    // Set player position above ground
    int groundHeight = world.getHighestBlock(0, 0);
    player.setPosition(0.5f, groundHeight + 2.0f, 0.5f);
    
    generateInitialChunks();
    
    running = true;
    return true;
}

void Game::run() {
    while (running && !WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        
        handleInput();
        update(deltaTime);
        render();
    }
}

void Game::shutdown() {
    running = false;
    renderer.shutdown();
}

void Game::handleInput() {
    if (state == STATE_PAUSED) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            togglePause();
        }
        return;
    }
    
    if (IsKeyPressed(KEY_ESCAPE)) {
        togglePause();
    }
    
    if (IsKeyPressed(KEY_F)) {
        player.toggleFlying();
    }
    
    if (IsKeyPressed(KEY_G)) {
        player.toggleNoclip();
    }
    
    if (IsKeyPressed(KEY_F3)) {
        showDebug = !showDebug;
    }
    
    if (IsKeyPressed(KEY_E)) {
        showInventory = !showInventory;
        if (showInventory) {
            state = STATE_PAUSED;
        }
    }
    
    // Hotbar selection
    if (IsKeyPressed(KEY_ONE)) selectSlot(0);
    if (IsKeyPressed(KEY_TWO)) selectSlot(1);
    if (IsKeyPressed(KEY_THREE)) selectSlot(2);
    if (IsKeyPressed(KEY_FOUR)) selectSlot(3);
    if (IsKeyPressed(KEY_FIVE)) selectSlot(4);
    if (IsKeyPressed(KEY_SIX)) selectSlot(5);
    if (IsKeyPressed(KEY_SEVEN)) selectSlot(6);
    if (IsKeyPressed(KEY_EIGHT)) selectSlot(7);
    if (IsKeyPressed(KEY_NINE)) selectSlot(8);
    
    // Mouse wheel for hotbar
    float wheel = GetMouseWheelMove();
    if (wheel != 0) {
        int newSlot = selectedSlot - static_cast<int>(wheel);
        if (newSlot < 0) newSlot = 8;
        if (newSlot > 8) newSlot = 0;
        selectSlot(newSlot);
    }
    
    // Block interaction
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        breakBlock();
    }
    
    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
        placeBlock();
    }
    
    // Middle click to pick block
    if (IsMouseButtonPressed(MOUSE_MIDDLE_BUTTON)) {
        pickBlock();
    }
}

void Game::update(float deltaTime) {
    if (state == STATE_PAUSED) return;
    
    player.update(deltaTime, world);
    player.updateCamera(camera);
    
    updateChunksAroundPlayer();
    
    // Update block picking
    Vector3 eye = player.getEyePosition();
    Vector3 dir = player.getDirection();
    
    hasTarget = false;
    for (float t = 0.1f; t <= REACH_DISTANCE; t += 0.1f) {
        Vector3 check = {
            eye.x + dir.x * t,
            eye.y + dir.y * t,
            eye.z + dir.z * t
        };
        
        int bx = static_cast<int>(std::floor(check.x));
        int by = static_cast<int>(std::floor(check.y));
        int bz = static_cast<int>(std::floor(check.z));
        
        if (world.isBlockSolid(bx, by, bz)) {
            targetedBlock = Vector3{static_cast<float>(bx), static_cast<float>(by), static_cast<float>(bz)};
            
            // Calculate face normal
            Vector3 hit = {check.x - bx, check.y - by, check.z - bz};
            if (hit.x < 0.01f) targetedFace = Vector3{-1, 0, 0};
            else if (hit.x > 0.99f) targetedFace = Vector3{1, 0, 0};
            else if (hit.y < 0.01f) targetedFace = Vector3{0, -1, 0};
            else if (hit.y > 0.99f) targetedFace = Vector3{0, 1, 0};
            else if (hit.z < 0.01f) targetedFace = Vector3{0, 0, -1};
            else targetedFace = Vector3{0, 0, 1};
            
            hasTarget = true;
            break;
        }
    }
}

void Game::render() {
    BeginDrawing();
    
    ClearBackground(Color{135, 206, 235, 255});
    
    // 3D rendering
    renderer.render(world, camera);
    
    // Block highlight
    if (hasTarget) {
        renderer.renderBlockHighlight(targetedBlock, camera);
    }
    
    // 2D HUD
    renderer.renderHUD(player, *this);
    
    // Debug info
    if (showDebug) {
        renderer.renderDebugInfo(GetFPS(), 
                                 static_cast<int>(world.getChunks().size()), 
                                 static_cast<int>(world.getChunks().size()), 
                                 0);
    }
    
    // Pause menu
    if (state == STATE_PAUSED) {
        renderPause();
    }
    
    // Inventory
    if (showInventory) {
        renderInventory();
    }
    
    EndDrawing();
}

void Game::togglePause() {
    if (state == STATE_PAUSED) {
        state = STATE_PLAYING;
        showInventory = false;
    } else {
        state = STATE_PAUSED;
    }
}

void Game::quit() {
    running = false;
}

void Game::pickBlock() {
    if (hasTarget) {
        int bx = static_cast<int>(targetedBlock.x);
        int by = static_cast<int>(targetedBlock.y);
        int bz = static_cast<int>(targetedBlock.z);
        
        BlockType type = world.getBlockType(bx, by, bz);
        if (type != BLOCK_AIR) {
            inventory[selectedSlot] = type;
        }
    }
}

void Game::breakBlock() {
    if (hasTarget) {
        int bx = static_cast<int>(targetedBlock.x);
        int by = static_cast<int>(targetedBlock.y);
        int bz = static_cast<int>(targetedBlock.z);
        
        world.setBlock(bx, by, bz, BLOCK_AIR);
        
        // Update chunk mesh
        Vec2Int cPos = worldToChunk(bx, bz);
        Chunk* chunk = world.getChunk(cPos.x, cPos.z);
        if (chunk) {
            chunk->markDirty();
        }
    }
}

void Game::placeBlock() {
    if (hasTarget && inventory[selectedSlot] != BLOCK_AIR) {
        int bx = static_cast<int>(targetedBlock.x + targetedFace.x);
        int by = static_cast<int>(targetedBlock.y + targetedFace.y);
        int bz = static_cast<int>(targetedBlock.z + targetedFace.z);
        
        // Don't place block inside player
        Vector3 playerPos = player.position;
        Vector3 blockPos = {static_cast<float>(bx), static_cast<float>(by), static_cast<float>(bz)};
        float dist = Vector3Distance(playerPos, blockPos);
        if (dist < 1.5f) return;
        
        world.setBlock(bx, by, bz, inventory[selectedSlot]);
        
        // Update chunk mesh
        Vec2Int cPos = worldToChunk(bx, bz);
        Chunk* chunk = world.getChunk(cPos.x, cPos.z);
        if (chunk) {
            chunk->markDirty();
        }
    }
}

void Game::cycleBlock(int direction) {
    // Not implemented
}

void Game::generateInitialChunks() {
    Vec2Int playerChunk = worldToChunk(static_cast<int>(player.position.x), static_cast<int>(player.position.z));
    world.updateChunks(playerChunk.x, playerChunk.z);
}

void Game::updateChunksAroundPlayer() {
    Vec2Int playerChunk = worldToChunk(static_cast<int>(player.position.x), static_cast<int>(player.position.z));
    world.updateChunks(playerChunk.x, playerChunk.z);
}

void Game::renderMenu() {
    // Not implemented
}

void Game::renderPause() {
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    
    DrawRectangle(0, 0, screenWidth, screenHeight, Color{0, 0, 0, 150});
    
    const char* title = "PAUSED";
    int titleWidth = MeasureText(title, 40);
    DrawText(title, (screenWidth - titleWidth) / 2, screenHeight / 2 - 50, 40, WHITE);
    
    const char* subtitle = "Press ESC to resume";
    int subtitleWidth = MeasureText(subtitle, 20);
    DrawText(subtitle, (screenWidth - subtitleWidth) / 2, screenHeight / 2 + 10, 20, LIGHTGRAY);
}

void Game::renderInventory() {
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();
    
    int cols = 9;
    int rows = 3;
    int slotSize = 60;
    int gap = 10;
    int totalWidth = cols * slotSize + (cols - 1) * gap;
    int totalHeight = rows * slotSize + (rows - 1) * gap;
    int startX = (screenWidth - totalWidth) / 2;
    int startY = (screenHeight - totalHeight) / 2;
    
    DrawRectangle(0, 0, screenWidth, screenHeight, Color{0, 0, 0, 200});
    
    DrawRectangle(startX - 20, startY - 40, totalWidth + 40, totalHeight + 60, Color{50, 50, 50, 255});
    DrawText("Inventory", startX, startY - 30, 20, WHITE);
    
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            int x = startX + col * (slotSize + gap);
            int y = startY + row * (slotSize + gap);
            
            DrawRectangle(x, y, slotSize, slotSize, Color{70, 70, 70, 255});
            DrawRectangleLines(x, y, slotSize, slotSize, DARKGRAY);
        }
    }
}

void Game::renderDebug() {
    // Not implemented
}
