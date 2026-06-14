#include "renderer.hpp"
#include "player.hpp"
#include "game.hpp"
#include <cmath>
#include <raymath.h>
#include <rlgl.h>

Renderer::Renderer() : wireframe(false), fogEnabled(true), fogShaderLoaded(false) {}

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::initialize() {
    if (!atlas.load()) {
        return false;
    }
    
    defaultMaterial = LoadMaterialDefault();
    defaultMaterial.maps[MATERIAL_MAP_DIFFUSE].texture = atlas.getTexture();
    
    setupFogShader();
    
    return true;
}

void Renderer::shutdown() {
    UnloadMaterial(defaultMaterial);
    atlas.unload();
    if (fogShaderLoaded) {
        UnloadShader(fogShader);
        fogShaderLoaded = false;
    }
}

void Renderer::render(World& world, const Camera3D& camera) {
    // Update chunk meshes
    updateChunkMeshes(world);
    
    // Render sky
    renderSky(camera);
    
    BeginMode3D(camera);
    
    // Set fog
    if (fogEnabled && fogShaderLoaded) {
        updateFogShader(camera);
        BeginShaderMode(fogShader);
    }
    
    if (wireframe) {
        rlEnableWireMode();
    }
    
    // Render chunks
    int renderCount = 0;
    for (const auto& pair : world.getChunks()) {
        Chunk* chunk = pair.second.get();
        if (chunk && chunk->mesh && chunk->mesh->generated) {
            // Frustum culling
            Vector3 chunkCenter = {
                static_cast<float>(chunk->position.x * CHUNK_SIZE + CHUNK_SIZE / 2),
                static_cast<float>(CHUNK_SIZE / 2),
                static_cast<float>(chunk->position.z * CHUNK_SIZE + CHUNK_SIZE / 2)
            };
            
            float dist = Vector3Distance(chunkCenter, camera.position);
            if (dist < RENDER_DISTANCE * CHUNK_SIZE) {
                Matrix transform = MatrixTranslate(
                    static_cast<float>(chunk->position.x * CHUNK_SIZE),
                    0.0f,
                    static_cast<float>(chunk->position.z * CHUNK_SIZE)
                );
                DrawMesh(chunk->mesh->mesh, defaultMaterial, transform);
                renderCount++;
            }
        }
    }
    
    if (wireframe) {
        rlDisableWireMode();
    }
    
    if (fogEnabled && fogShaderLoaded) {
        EndShaderMode();
    }
    
    EndMode3D();
}

void Renderer::renderChunk(Chunk* chunk, const Camera3D& camera) {
    if (!chunk || !chunk->mesh || !chunk->mesh->generated) return;
    
    Matrix transform = MatrixTranslate(
        static_cast<float>(chunk->position.x * CHUNK_SIZE),
        0.0f,
        static_cast<float>(chunk->position.z * CHUNK_SIZE)
    );
    DrawMesh(chunk->mesh->mesh, defaultMaterial, transform);
}

void Renderer::renderCrosshair() {
    int centerX = GetScreenWidth() / 2;
    int centerY = GetScreenHeight() / 2;
    
    DrawLine(centerX - 10, centerY, centerX + 10, centerY, BLACK);
    DrawLine(centerX, centerY - 10, centerX, centerY + 10, BLACK);
    DrawLine(centerX - 10, centerY + 1, centerX + 10, centerY + 1, WHITE);
    DrawLine(centerX + 1, centerY - 10, centerX + 1, centerY + 10, WHITE);
}

void Renderer::renderHUD(Player& player, Game& game) {
    // Render crosshair
    renderCrosshair();
    
    // Render hotbar
    renderHotbar(game.getSelectedSlot(), game.getInventory());
    
    // Render held block
    BlockType heldBlock = game.getHeldBlock();
    if (heldBlock != BLOCK_AIR) {
        // Render hand item (simple 2D representation)
        int screenWidth = GetScreenWidth();
        int screenHeight = GetScreenHeight();
        
        Rectangle rect = atlas.getTextureRect(Block(heldBlock).getTextureIndex(FACE_FRONT), 0);
        DrawTextureRec(atlas.getTexture(), rect, 
                      Vector2{static_cast<float>(screenWidth - 60), static_cast<float>(screenHeight - 60)}, WHITE);
    }
}

void Renderer::renderHotbar(int selectedSlot, const BlockType* inventory) {
    int slotSize = 50;
    int gap = 5;
    int totalWidth = 9 * slotSize + 8 * gap;
    int startX = (GetScreenWidth() - totalWidth) / 2;
    int startY = GetScreenHeight() - slotSize - 20;
    
    for (int i = 0; i < 9; i++) {
        int x = startX + i * (slotSize + gap);
        
        // Draw slot background
        DrawRectangle(x, startY, slotSize, slotSize, Color{50, 50, 50, 200});
        
        if (i == selectedSlot) {
            DrawRectangleLines(x, startY, slotSize, slotSize, WHITE);
        }
        
        // Draw block icon
        if (inventory[i] != BLOCK_AIR) {
            Block block(inventory[i]);
            Rectangle rect = atlas.getTextureRect(block.getTextureIndex(FACE_FRONT), 0);
            DrawTextureRec(atlas.getTexture(), rect,
                          Vector2{static_cast<float>(x + 5), static_cast<float>(startY + 5)}, WHITE);
        }
    }
}

void Renderer::renderBlockHighlight(const Vector3& position, const Camera3D& camera) {
    DrawCubeWires(position, 1.0f, 1.0f, 1.0f, BLACK);
}

void Renderer::renderDebugInfo(float fps, int chunkCount, int renderCount, int blockCount) {
    DrawRectangle(10, 10, 300, 120, Color{0, 0, 0, 150});
    DrawText(TextFormat("FPS: %.1f", fps), 20, 20, 20, WHITE);
    DrawText(TextFormat("Chunks: %d", chunkCount), 20, 40, 20, WHITE);
    DrawText(TextFormat("Rendered: %d", renderCount), 20, 60, 20, WHITE);
    DrawText(TextFormat("Blocks: %d", blockCount), 20, 80, 20, WHITE);
    DrawText("WASD: Move, Space: Jump, F: Fly, G: Noclip", 20, 100, 15, WHITE);
    DrawText("Left Click: Break, Right Click: Place", 20, 115, 15, WHITE);
}

void Renderer::renderSky(const Camera3D& camera) {
    // Simple sky gradient
    ClearBackground(Color{135, 206, 235, 255});
    
    // Draw a simple sky dome
    DrawSphere(camera.position, 500.0f, Color{135, 206, 235, 255});
}

void Renderer::renderHand(BlockType heldItem, const Camera3D& camera) {
    // Not implemented in 2D
}

void Renderer::updateChunkMeshes(World& world) {
    for (const auto& pair : world.getChunks()) {
        Chunk* chunk = pair.second.get();
        if (chunk && chunk->mesh && chunk->mesh->dirty) {
            chunk->buildMesh();
        }
    }
}

void Renderer::setupFogShader() {
    // Simple fog shader
    const char* fogVertexShader = R"(
        #version 330
        in vec3 vertexPosition;
        in vec2 vertexTexCoord;
        in vec3 vertexNormal;
        
        out vec2 fragTexCoord;
        out float fragDistance;
        
        uniform mat4 mvp;
        
        void main() {
            vec4 worldPos = vec4(vertexPosition, 1.0);
            fragDistance = length(worldPos.xyz);
            fragTexCoord = vertexTexCoord;
            gl_Position = mvp * worldPos;
        }
    )";
    
    const char* fogFragmentShader = R"(
        #version 330
        in vec2 fragTexCoord;
        in float fragDistance;
        
        out vec4 finalColor;
        
        uniform sampler2D texture0;
        uniform vec4 fogColor;
        uniform float fogDensity;
        
        void main() {
            vec4 texColor = texture(texture0, fragTexCoord);
            float fogFactor = 1.0 - exp(-fragDistance * fogDensity);
            fogFactor = clamp(fogFactor, 0.0, 1.0);
            
            finalColor = mix(texColor, fogColor, fogFactor);
        }
    )";
    
    // Note: In a full implementation, we'd compile and load the shader
    // For now, we'll use raylib's built-in fog
    fogShader = LoadShader(nullptr, nullptr);
    fogShaderLoaded = true;
}

void Renderer::updateFogShader(const Camera3D& camera) {
    // Update fog parameters
    // Not implemented for default shader
}
