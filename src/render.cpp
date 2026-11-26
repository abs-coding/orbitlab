#include "render.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace Render {

static Color toRaylibColor(const ColorRGBA& c, unsigned char alphaOverride) {
    return Color{ c.r, c.g, c.b, alphaOverride };
}

static Vector2 toWorldPx(const Vec2& posAU) {
    double r = posAU.length();
    if (r < 1e-12) {
        return Vector2{ 0.0f, 0.0f };
    }
    static const double shiftPow = std::pow(DISTANCE_SHIFT_AU, static_cast<double>(DISTANCE_EXPONENT));
    double rVis = std::pow(r + DISTANCE_SHIFT_AU, static_cast<double>(DISTANCE_EXPONENT)) - shiftPow;
    double scale = (rVis / r) * PIXELS_PER_AU;
    return Vector2{
        static_cast<float>(posAU.x * scale),
        static_cast<float>(posAU.y * scale)
    };
}

Font loadUiFont() {
    const char* candidates[] = {
        "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf",
        "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"
    };

    for (const char* path : candidates) {
        if (FileExists(path)) {
            Font font = LoadFontEx(path, 32, nullptr, 0);
            if (font.texture.id != 0) {
                SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
                return font;
            }
        }
    }

    return GetFontDefault();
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
                unsigned char alpha = static_cast<unsigned char>(t * 220.0f);
                DrawLineV(
                    toWorldPx(body.trail[i - 1]),
                    toWorldPx(body.trail[i]),
                    toRaylibColor(body.color, alpha)
                );
            }
        }
    }

    // 2. Draw the Sun and planets (keep planets clearly visible even when zoomed out)
    for (std::size_t i = 0; i < world.bodies.size(); ++i) {
        const Body& body = world.bodies[i];
        Vector2 pos = toWorldPx(body.position);
        float minScreenPx = (i == 0)
            ? 12.0f
            : std::clamp(static_cast<float>(body.radius * 130.0), 5.0f, 14.0f);
        float minWorldPx = minScreenPx / camera.zoom;
        float radiusPx = std::max(minWorldPx, static_cast<float>(body.radius * PIXELS_PER_AU));
        DrawCircleV(pos, radiusPx, toRaylibColor(body.color, body.color.a));
    }

    EndMode2D();
}

static void drawTextUi(const Font& font, const char* text, float x, float y, float fontSize, Color color) {
    DrawTextEx(font, text, Vector2{ x, y }, fontSize, 1.0f, color);
}

void drawOverlay(const Font& font, int screenWidth, int screenHeight,
                 double elapsedYears, double yearsPerSecond,
                 bool paused, bool showTrails) {
    // Centered title
    const char* title = "Orbit Lab";
    const float titleSize = 28.0f;
    Vector2 titleDim = MeasureTextEx(font, title, titleSize, 1.0f);
    drawTextUi(font, title, (screenWidth - titleDim.x) * 0.5f, 14.0f, titleSize, RAYWHITE);

    // Top-left simulation status
    char infoBuf[128];
    std::snprintf(infoBuf, sizeof(infoBuf), "Time: %.2f yr", elapsedYears);
    drawTextUi(font, infoBuf, 14.0f, 14.0f, 18.0f, RAYWHITE);

    std::snprintf(infoBuf, sizeof(infoBuf), "Speed: %.2f yr/s%s",
                  yearsPerSecond, paused ? "  [PAUSED]" : "");
    drawTextUi(font, infoBuf, 14.0f, 38.0f, 16.0f, paused ? YELLOW : LIGHTGRAY);

    std::snprintf(infoBuf, sizeof(infoBuf), "Trails: %s", showTrails ? "ON" : "OFF");
    drawTextUi(font, infoBuf, 14.0f, 58.0f, 16.0f, LIGHTGRAY);

    // Bottom controls & scale disclaimer
    drawTextUi(font,
               "Space: Pause  |  [ / ]: Speed  |  T: Trails  |  Wheel: Zoom  |  Right-Drag: Pan  |  R: Reset",
               14.0f, static_cast<float>(screenHeight - 28), 15.0f, GRAY);

    const char* scaleNote = "sizes not to scale";
    const float noteSize = 14.0f;
    Vector2 noteDim = MeasureTextEx(font, scaleNote, noteSize, 1.0f);
    drawTextUi(font, scaleNote,
               static_cast<float>(screenWidth) - noteDim.x - 14.0f,
               static_cast<float>(screenHeight - 27), noteSize, GRAY);
}

} // namespace Render
