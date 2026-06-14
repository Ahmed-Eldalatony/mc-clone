#pragma once

#include "world.hpp"
#include "player.hpp"
#include "renderer.hpp"
#include <raylib.h>

enum GameState {
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_MENU
};

class Game {
public:
    Game();
    ~Game();
    
    bool initialize();
    void run();
    void shutdown();
    
    void handleInput();
    void update(float deltaTime);
    void render();
    
    World& getWorld() { return world; }
    Player& getPlayer() { return player; }
    Renderer& getRenderer() { return renderer; }
    GameState getState() const { return state; }
    
    void togglePause();
    void quit();
    
    BlockType getHeldBlock() const { return inventory[selectedSlot]; }
    const BlockType* getInventory() const { return inventory; }
    void setHeldBlock(int slot, BlockType type) { inventory[slot] = type; }
    void selectSlot(int slot) { selectedSlot = slot; }
    int getSelectedSlot() const { return selectedSlot; }
    
private:
    World world;
    Player player;
    Renderer renderer;
    Camera3D camera;
    GameState state;
    bool running;
    bool showDebug;
    bool showInventory;
    
    BlockType inventory[9];
    int selectedSlot;
    
    Vector3 targetedBlock;
    Vector3 targetedFace;
    bool hasTarget;
    
    void pickBlock();
    void breakBlock();
    void placeBlock();
    void cycleBlock(int direction);
    
    void generateInitialChunks();
    void updateChunksAroundPlayer();
    
    void renderMenu();
    void renderPause();
    void renderInventory();
    void renderDebug();
};

