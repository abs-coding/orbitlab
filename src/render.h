#pragma once

#include "physics.h"
#include "raylib.h"

namespace Render {
    constexpr float PIXELS_PER_AU = 150.0f;

    // Draw all bodies in the world using the given 2D camera.
    void drawWorld(const World& world, const Camera2D& camera);

    // Draw screen-space title and basic overlay labels.
    void drawOverlay(int screenWidth, int screenHeight);
}
