#pragma once

#include "physics.h"
#include "ui.h"
#include "raylib.h"

namespace Render {
    constexpr float PIXELS_PER_AU = 150.0f;
    constexpr float DEFAULT_OVERVIEW_ZOOM = 0.45f; // fits Neptune (30.07 AU) comfortably in 1280x860
    constexpr float MIN_ZOOM = 0.25f;              // prevents planets from collapsing onto each other
    constexpr float MAX_ZOOM = 4.5f;               // close-up of inner planets without filling screen
    constexpr float DISTANCE_EXPONENT = 0.52f;     // visual radial compression (physics stays linear AU)
    constexpr double DISTANCE_SHIFT_AU = 0.08;     // keeps derivative finite near origin so Sun stays centered

    // Load a crisp sans-serif system font (falls back to raylib default if unavailable).
    Font loadUiFont();

    // Draw all bodies (and optional fading trails) using the given 2D camera.
    void drawWorld(const World& world, const Camera2D& camera, bool showTrails);

    // Draw screen-space title, simulation status, Reset View button, and controls.
    void drawOverlay(const Font& font, int screenWidth, int screenHeight,
                     double elapsedYears, const UiState& ui);

    // Draw the start menu overlay on top of the background scene.
    void drawStartMenu(const Font& font, int screenWidth, int screenHeight,
                       const UiState& ui);
}
