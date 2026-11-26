#include "render.h"

namespace Render {

static Color toRaylibColor(const ColorRGBA& c) {
    return Color{ c.r, c.g, c.b, c.a };
}

void drawWorld(const World& world, const Camera2D& camera) {
    BeginMode2D(camera);

    for (const Body& body : world.bodies) {
        Vector2 screenPos = {
            static_cast<float>(body.position.x * PIXELS_PER_AU),
            static_cast<float>(body.position.y * PIXELS_PER_AU)
        };
        float radiusPx = static_cast<float>(body.radius * PIXELS_PER_AU);
        DrawCircleV(screenPos, radiusPx, toRaylibColor(body.color));
    }

    EndMode2D();
}

void drawOverlay(int screenWidth, int screenHeight) {
    const char* title = "Orbit Lab";
    const int titleFontSize = 28;
    int titleWidth = MeasureText(title, titleFontSize);
    DrawText(title, (screenWidth - titleWidth) / 2, 16, titleFontSize, RAYWHITE);

    DrawText("Press ESC to exit", 12, screenHeight - 28, 16, GRAY);

    const char* scaleNote = "sizes not to scale";
    const int noteFontSize = 14;
    int noteWidth = MeasureText(scaleNote, noteFontSize);
    DrawText(scaleNote, screenWidth - noteWidth - 12, screenHeight - 26, noteFontSize, GRAY);
}

} // namespace Render
