#include <raylib.h>
#include "game.h"

int main() {
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 450;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Spaceship 3D");
    SetTargetFPS(60);

    Game game;

    Camera3D camera = Camera3D();
    camera.position = {-4.0, 8.0, 6.0};
    camera.target = {0.0, 0.0, -1.0};
    camera.up = {0, 1, 0};
    camera.fovy = 45.0;
    camera.projection = CAMERA_PERSPECTIVE;

    while (!WindowShouldClose()) {
        UpdateMusicStream(game.music);
        BeginDrawing();
        ClearBackground(WHITE);

        BeginMode3D(camera);

        game.Draw();
        game.Update();

        EndMode3D();
        game.DrawScore();
        game.DrawGameOver();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}