#include "physics.h"
#include "render.h"
#include "scenario.h"
#include "ui.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>

static Camera2D makeDefaultCamera(int screenWidth, int screenHeight) {
    Camera2D camera{};
    camera.offset   = { screenWidth / 2.0f, screenHeight / 2.0f };
    camera.target   = { 0.0f, 0.0f };
    camera.rotation = 0.0f;
    camera.zoom     = Render::DEFAULT_OVERVIEW_ZOOM;
    return camera;
}

int main()
{
    // ── Window & Font setup ─────────────────────────────────────────────
    const int initialWidth  = 1280;
    const int initialHeight = 860;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(initialWidth, initialHeight, "Orbit Lab - Solar System Simulation");
    SetWindowMinSize(800, 600);
    SetTargetFPS(60);

    int prevWidth  = GetScreenWidth();
    int prevHeight = GetScreenHeight();

    Font uiFont = Render::loadUiFont();
    const bool ownsCustomFont = (uiFont.texture.id != GetFontDefault().texture.id);

    // ── Camera & Simulation setup ───────────────────────────────────────
    Camera2D camera = makeDefaultCamera(prevWidth, prevHeight);
    World world = Scenario::createSolarSystem();
    UiState ui;
    double accumulator = 0.0;
    const int maxStepsPerFrame = 200;

    // ── Main loop ───────────────────────────────────────────────────────
    while (!WindowShouldClose())
    {
        const int screenWidth  = GetScreenWidth();
        const int screenHeight = GetScreenHeight();

        // Keep view centered when the user resizes or maximizes the window
        if (screenWidth != prevWidth || screenHeight != prevHeight) {
            camera.offset.x += (screenWidth  - prevWidth)  * 0.5f;
            camera.offset.y += (screenHeight - prevHeight) * 0.5f;
            prevWidth  = screenWidth;
            prevHeight = screenHeight;
        }

        if (ui.screen == AppScreen::StartMenu) {
            // 1. Start menu input (slow background preview continues gently)
            if (Ui::updateStartMenu(ui, screenWidth, screenHeight)) {
                world = Scenario::createSolarSystem();
                camera = makeDefaultCamera(screenWidth, screenHeight);
                accumulator = 0.0;
            }
        } else {
            // 1. Simulation keyboard & mouse input
            if (IsKeyPressed(KEY_SPACE)) {
                ui.paused = !ui.paused;
            }
            if (IsKeyPressed(KEY_RIGHT_BRACKET)) {
                ui.yearsPerSecond *= 1.5;
                if (ui.yearsPerSecond > 20.0) ui.yearsPerSecond = 20.0;
            }
            if (IsKeyPressed(KEY_LEFT_BRACKET)) {
                ui.yearsPerSecond /= 1.5;
                if (ui.yearsPerSecond < 0.01) ui.yearsPerSecond = 0.01;
            }
            if (IsKeyPressed(KEY_T)) {
                ui.showTrails = !ui.showTrails;
            }
            if (IsKeyPressed(KEY_R)) {
                world = Scenario::createSolarSystem();
                camera = makeDefaultCamera(screenWidth, screenHeight);
                accumulator = 0.0;
            }
            if (Ui::checkResetView(ui, screenWidth)) {
                camera = makeDefaultCamera(screenWidth, screenHeight);
            }
            Ui::updateRealTimeToggle(ui, screenWidth);

            // Right-mouse drag to pan
            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                Vector2 delta = GetMouseDelta();
                camera.target.x -= delta.x / camera.zoom;
                camera.target.y -= delta.y / camera.zoom;
            }

            // Mouse wheel to zoom toward the cursor (within sensible min/max bounds)
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) {
                float scaleFactor = 1.0f + (0.15f * std::abs(wheel));
                float newZoom = (wheel > 0.0f)
                    ? camera.zoom * scaleFactor
                    : camera.zoom / scaleFactor;
                newZoom = std::clamp(newZoom, Render::MIN_ZOOM, Render::MAX_ZOOM);

                if (newZoom != camera.zoom) {
                    Vector2 mousePos = GetMousePosition();
                    Vector2 mouseWorldPos = GetScreenToWorld2D(mousePos, camera);
                    camera.offset = mousePos;
                    camera.target = mouseWorldPos;
                    camera.zoom   = newZoom;
                }
            }

            // 2. Physics update
            if (!ui.paused) {
                double frameTime = static_cast<double>(GetFrameTime());
                if (frameTime > 0.1) frameTime = 0.1; // clamp large frame spikes

                if (ui.realTime) {
                    // 1x real-world speed: 1 real second = 1 / 31,557,600 year
                    constexpr double REALTIME_YEARS_PER_SEC = 1.0 / 31557600.0;
                    world.step(frameTime * REALTIME_YEARS_PER_SEC);
                } else {
                    accumulator += frameTime * ui.yearsPerSecond;
                    int steps = 0;
                    while (accumulator >= PhysicsConstants::DEFAULT_DT && steps < maxStepsPerFrame) {
                        world.step(PhysicsConstants::DEFAULT_DT);
                        accumulator -= PhysicsConstants::DEFAULT_DT;
                        ++steps;
                    }
                }
            }
        }

        // 3. Draw
        BeginDrawing();
            ClearBackground(BLACK);
            if (ui.screen == AppScreen::StartMenu) {
                Render::drawStartMenu(uiFont, screenWidth, screenHeight, ui);
            } else {
                Render::drawWorld(world, camera, ui.showTrails);
                Render::drawOverlay(uiFont, screenWidth, screenHeight,
                                    world.elapsedYears, ui);
            }
        EndDrawing();
    }

    if (ownsCustomFont) {
        UnloadFont(uiFont);
    }
    CloseWindow();
    return 0;
}
