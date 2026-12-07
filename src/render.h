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

    struct UiFonts {
        Font display{}; // editorial serif for headings (Anthropic-style)
        Font body{};    // clean sans-serif for telemetry and controls
        bool ownsDisplay = false;
        bool ownsBody = false;
    };

    // Load editorial serif + clean sans-serif system fonts.
    UiFonts loadUiFonts();
    void unloadUiFonts(UiFonts& fonts);

    // Draw background starfield, orbital chart guides, trails, bodies, and labels.
    void drawWorld(const World& world, const Camera2D& camera, const UiFonts& fonts,
                   int screenWidth, int screenHeight, bool showTrails);

    // Draw screen-space title, telemetry, bottom-left options, and controls.
    void drawOverlay(const UiFonts& fonts, int screenWidth, int screenHeight,
                     double elapsedYears, const UiState& ui);

    // Draw the solid-black Anthropic-styled Start Menu.
    void drawStartMenu(const UiFonts& fonts, int screenWidth, int screenHeight,
                       const UiState& ui);
}
