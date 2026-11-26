#pragma once

#include "physics.h"
#include "raylib.h"

namespace Render {
    constexpr float PIXELS_PER_AU = 150.0f;
    constexpr float DEFAULT_OVERVIEW_ZOOM = 0.085f; // fits Neptune (30.07 AU) in 768px height

    // Load a crisp sans-serif system font (falls back to raylib default if unavailable).
    Font loadUiFont();

    // Draw all bodies (and optional fading trails) using the given 2D camera.
    void drawWorld(const World& world, const Camera2D& camera, bool showTrails);

    // Draw screen-space title, simulation status, and controls.
    void drawOverlay(const Font& font, int screenWidth, int screenHeight,
                     double elapsedYears, double yearsPerSecond,
                     bool paused, bool showTrails);
}
