#include "raylib.h"

int main()
{
    // ── Window setup ────────────────────────────────────────────────────
    const int screenWidth  = 1024;
    const int screenHeight = 768;
    InitWindow(screenWidth, screenHeight, "Orbit Lab – Solar System Simulation");
    SetTargetFPS(60);

    // ── Sun properties ──────────────────────────────────────────────────
    // Color #ff8100 → R=255, G=129, B=0
    const Color sunColor = { 255, 129, 0, 255 };
    const float sunRadius = 35.0f;  // display radius in pixels (not to scale)

    // ── Main loop ───────────────────────────────────────────────────────
    while (!WindowShouldClose())    // ESC or close button
    {
        BeginDrawing();
            ClearBackground(BLACK);

            // Draw the Sun at the center of the window
            DrawCircle(screenWidth / 2, screenHeight / 2, sunRadius, sunColor);

            // Label
            DrawText("Orbit Lab", 10, 10, 20, RAYWHITE);
            DrawText("Press ESC to exit", 10, screenHeight - 30, 16, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
