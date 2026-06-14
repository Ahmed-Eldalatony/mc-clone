#include "renderer.h"
#include <math.h>

static Camera3D camera;
static int screenWidth;
static int screenHeight;

void renderer_init(int width, int height) {
    screenWidth = width;
    screenHeight = height;

    camera.position = (Vector3){0, 0, 0};
    camera.target = (Vector3){0, 0, -1};
    camera.up = (Vector3){0, 1, 0};
    camera.fovy = 70.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void renderer_begin(void) {
    BeginDrawing();
    ClearBackground(SKYBLUE);
    BeginMode3D(camera);
}

void renderer_end(void) {
    EndMode3D();
    EndDrawing();
}

void renderer_draw_world(World* world, Texture2D texture) {
    world_render(world, texture);
}

void renderer_draw_player(Player* player) {
    // Update camera position
    camera.position = player->position;
    camera.position.y += PLAYER_HEIGHT - 0.2f;

    // Calculate camera target
    camera.target = (Vector3){
        camera.position.x + cosf(player->pitch) * sinf(player->yaw),
        camera.position.y + sinf(player->pitch),
        camera.position.z + cosf(player->pitch) * cosf(player->yaw)
    };
}

void renderer_draw_sky(void) {
    // Draw sky gradient
    DrawRectangleGradientV(0, 0, screenWidth, screenHeight / 2,
        (Color){135, 206, 235, 255},
        (Color){200, 230, 255, 255});

    // Draw sun
    Vector2 sunPos = {screenWidth * 0.8f, screenHeight * 0.15f};
    DrawCircleV(sunPos, 40, (Color){255, 255, 200, 255});
    DrawCircleV(sunPos, 35, (Color){255, 255, 150, 255});
}

void renderer_cleanup(void) {
    // Cleanup if needed
}
