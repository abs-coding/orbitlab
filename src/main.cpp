#include "physics.h"
#include "render.h"
#include "scenario.h"
#include "raylib.h"

int main()
{
    // ── Window setup ────────────────────────────────────────────────────
    const int screenWidth  = 1024;
    const int screenHeight = 768;
    InitWindow(screenWidth, screenHeight, "Orbit Lab - Solar System Simulation");
    SetTargetFPS(60);

    // ── Camera setup (centered at origin) ───────────────────────────────
    Camera2D camera{};
    camera.offset   = { screenWidth / 2.0f, screenHeight / 2.0f };
    camera.target   = { 0.0f, 0.0f };
    camera.rotation = 0.0f;
    camera.zoom     = 1.0f;

    // ── Simulation setup ────────────────────────────────────────────────
    World world = Scenario::createSolarSystem();
    double accumulator = 0.0;
    double yearsPerSecond = 0.25;
    bool paused = false;
    bool showTrails = true;
    const int maxStepsPerFrame = 200;

    // ── Main loop ───────────────────────────────────────────────────────
    while (!WindowShouldClose())
    {
        // 1. Read input
        if (IsKeyPressed(KEY_SPACE)) {
            paused = !paused;
        }
        if (IsKeyPressed(KEY_RIGHT_BRACKET)) {
            yearsPerSecond *= 1.5;
            if (yearsPerSecond > 20.0) yearsPerSecond = 20.0;
        }
        if (IsKeyPressed(KEY_LEFT_BRACKET)) {
            yearsPerSecond /= 1.5;
            if (yearsPerSecond < 0.01) yearsPerSecond = 0.01;
        }
        if (IsKeyPressed(KEY_T)) {
            showTrails = !showTrails;
        }
        if (IsKeyPressed(KEY_R)) {
            world = Scenario::createSolarSystem();
            accumulator = 0.0;
        }

        // 2. Fixed-timestep physics update
        if (!paused) {
            double frameTime = static_cast<double>(GetFrameTime());
            if (frameTime > 0.1) frameTime = 0.1; // clamp large frame spikes
            accumulator += frameTime * yearsPerSecond;

            int steps = 0;
            while (accumulator >= PhysicsConstants::DEFAULT_DT && steps < maxStepsPerFrame) {
                world.step(PhysicsConstants::DEFAULT_DT);
                accumulator -= PhysicsConstants::DEFAULT_DT;
                ++steps;
            }
        }

        // 3. Draw
        BeginDrawing();
            ClearBackground(BLACK);
            Render::drawWorld(world, camera, showTrails);
            Render::drawOverlay(screenWidth, screenHeight,
                                world.elapsedYears, yearsPerSecond,
                                paused, showTrails);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
