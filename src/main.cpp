#include <raylib.h>
#include "game.h"

int main() {
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 450;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Title");
    SetTargetFPS(60);

    Game game;

    Camera3D camera = Camera3D();
    camera.position = {0, 10, 10};
    camera.target = Vector3();
    camera.up = {0, 1, 0};
    camera.fovy = 45.0;
    camera.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(WHITE);

        BeginMode3D(camera);

        game.Draw();
        game.HandleInput();

        EndMode3D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}