#include "render.h"
#include <cstdio>

namespace Render {

static Color toRaylibColor(const ColorRGBA& c, unsigned char alphaOverride) {
    return Color{ c.r, c.g, c.b, alphaOverride };
}

static Vector2 toScreenWorld(const Vec2& posAU) {
    return Vector2{
        static_cast<float>(posAU.x * PIXELS_PER_AU),
        static_cast<float>(posAU.y * PIXELS_PER_AU)
    };
}

void drawWorld(const World& world, const Camera2D& camera, bool showTrails) {
    BeginMode2D(camera);

    // 1. Draw fading trails underneath the bodies
    if (showTrails) {
        for (const Body& body : world.bodies) {
            const std::size_t count = body.trail.size();
            if (count < 2) continue;

            for (std::size_t i = 1; i < count; ++i) {
                float t = static_cast<float>(i) / static_cast<float>(count - 1);
                unsigned char alpha = static_cast<unsigned char>(t * 180.0f);
                DrawLineV(
                    toScreenWorld(body.trail[i - 1]),
                    toScreenWorld(body.trail[i]),
                    toRaylibColor(body.color, alpha)
                );
            }
        }
    }

    // 2. Draw the Sun and planets
    for (const Body& body : world.bodies) {
        Vector2 pos = toScreenWorld(body.position);
        float radiusPx = static_cast<float>(body.radius * PIXELS_PER_AU);
        DrawCircleV(pos, radiusPx, toRaylibColor(body.color, body.color.a));
    }

    EndMode2D();
}

void drawOverlay(int screenWidth, int screenHeight,
                 double elapsedYears, double yearsPerSecond,
                 bool paused, bool showTrails) {
    // Centered title
    const char* title = "Orbit Lab";
    const int titleFontSize = 28;
    int titleWidth = MeasureText(title, titleFontSize);
    DrawText(title, (screenWidth - titleWidth) / 2, 16, titleFontSize, RAYWHITE);

    // Top-left simulation status
    char infoBuf[128];
    std::snprintf(infoBuf, sizeof(infoBuf), "Time: %.2f yr", elapsedYears);
    DrawText(infoBuf, 12, 14, 18, RAYWHITE);

    std::snprintf(infoBuf, sizeof(infoBuf), "Speed: %.2f yr/s%s",
                  yearsPerSecond, paused ? "  [PAUSED]" : "");
    DrawText(infoBuf, 12, 38, 16, paused ? YELLOW : LIGHTGRAY);

    std::snprintf(infoBuf, sizeof(infoBuf), "Trails: %s", showTrails ? "ON" : "OFF");
    DrawText(infoBuf, 12, 60, 16, LIGHTGRAY);

    // Bottom controls & scale disclaimer
    DrawText("Space: Pause  |  [ / ]: Speed  |  T: Trails  |  R: Reset  |  ESC: Exit",
             12, screenHeight - 28, 15, GRAY);

    const char* scaleNote = "sizes not to scale";
    const int noteFontSize = 14;
    int noteWidth = MeasureText(scaleNote, noteFontSize);
    DrawText(scaleNote, screenWidth - noteWidth - 12, screenHeight - 26, noteFontSize, GRAY);
}

} // namespace Render
