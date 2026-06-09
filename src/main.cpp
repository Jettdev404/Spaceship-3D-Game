#include <raylib.h>

int main() {
    const int screen_width = 800;
    const int screen_height = 450;

    InitWindow(screen_width, screen_height, "Title");
    SetTargetFPS(60);

    Camera3D camera = Camera3D();
    camera.position = {0, 10, 10};
    camera.target = Vector3();
    camera.up = {0, 1, 0};
    camera.fovy = 45.0;
    camera.projection = CAMERA_PERSPECTIVE;

    Vector3 position = Vector3();
    Vector3 direction = Vector3();
    Vector3 size = {1, 1, 1};
    float speed = 5;

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        // input
        direction.x = int(IsKeyDown(KEY_RIGHT)) - int(IsKeyDown(KEY_LEFT));
        direction.z = int(IsKeyDown(KEY_DOWN)) - int(IsKeyDown(KEY_UP));

        // movement
        position.x += direction.x * speed * deltaTime;
        position.z += direction.z * speed * deltaTime;

        BeginDrawing();
        ClearBackground(WHITE);

        BeginMode3D(camera);

        DrawGrid(10, 1);
        DrawCubeV(position, size, RED);

        EndMode3D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}