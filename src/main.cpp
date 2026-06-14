#include "game.hpp"
#include <raylib.h>

int main() {
    // Initialize window
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "Minecraft Clone - raylib");
    
    // Set window state
    SetTargetFPS(60);
    
    // Create game instance
    Game game;
    
    if (!game.initialize()) {
        CloseWindow();
        return 1;
    }
    
    // Run game loop
    game.run();
    
    // Cleanup
    game.shutdown();
    CloseWindow();
    
    return 0;
}
