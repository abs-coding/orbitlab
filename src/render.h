#pragma once

#include "physics.h"
#include "raylib.h"

namespace Render {
    constexpr float PIXELS_PER_AU = 150.0f;

    // Draw all bodies (and optional fading trails) using the given 2D camera.
    void drawWorld(const World& world, const Camera2D& camera, bool showTrails);

    // Draw screen-space title, simulation status, and controls.
    void drawOverlay(int screenWidth, int screenHeight,
                     double elapsedYears, double yearsPerSecond,
                     bool paused, bool showTrails);
}
