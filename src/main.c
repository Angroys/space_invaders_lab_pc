#include "raylib.h"

int main(void) {
    InitWindow(800, 600, "Space Invaders");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("It works", 320, 280, 30, WHITE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
