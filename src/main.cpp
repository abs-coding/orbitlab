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
    World world = Scenario::createSunAndMercury();
    double accumulator = 0.0;
    const double yearsPerSecond = 0.15; // ~1.6 real seconds per Mercury orbit
    const int maxStepsPerFrame = 200;

    // ── Main loop ───────────────────────────────────────────────────────
    while (!WindowShouldClose())
    {
        // Fixed-timestep physics update
        double frameTime = static_cast<double>(GetFrameTime());
        if (frameTime > 0.1) frameTime = 0.1; // clamp large frame spikes
        accumulator += frameTime * yearsPerSecond;

        int steps = 0;
        while (accumulator >= PhysicsConstants::DEFAULT_DT && steps < maxStepsPerFrame) {
            world.step(PhysicsConstants::DEFAULT_DT);
            accumulator -= PhysicsConstants::DEFAULT_DT;
            ++steps;
        }

        // Draw
        BeginDrawing();
            ClearBackground(BLACK);
            Render::drawWorld(world, camera);
            Render::drawOverlay(screenWidth, screenHeight);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
