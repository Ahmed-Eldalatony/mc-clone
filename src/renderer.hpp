#pragma once

#include "chunk.hpp"
#include "texture_atlas.hpp"
#include "world.hpp"
#include <raylib.h>

class Renderer {
public:
    Renderer();
    ~Renderer();
    
    bool initialize();
    void shutdown();
    
    void render(World& world, const Camera3D& camera);
    void renderChunk(Chunk* chunk, const Camera3D& camera);
    void renderCrosshair();
    void renderHUD(class Player& player, class Game& game);
    void renderHotbar(int selectedSlot, const BlockType* inventory);
    void renderBlockHighlight(const Vector3& position, const Camera3D& camera);
    void renderDebugInfo(float fps, int chunkCount, int renderCount, int blockCount);
    void renderSky(const Camera3D& camera);
    void renderHand(const BlockType heldItem, const Camera3D& camera);
    
    void updateChunkMeshes(World& world);
    
    TextureAtlas& getTextureAtlas() { return atlas; }
    
    void toggleWireframe() { wireframe = !wireframe; }
    void toggleFog() { fogEnabled = !fogEnabled; }
    
private:
    TextureAtlas atlas;
    Material defaultMaterial;
    bool wireframe;
    bool fogEnabled;
    Shader fogShader;
    bool fogShaderLoaded;
    
    void setupFogShader();
    void updateFogShader(const Camera3D& camera);
};

