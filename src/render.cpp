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
            Font font = LoadFontEx(path, 48, nullptr, 0);
            if (font.texture.id != 0) {
                SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
                return font;
            }
        }
    }

    return GetFontDefault();
}

static void drawSunDetailed(Vector2 pos, float radiusPx) {
    // Soft outer corona / radial glow
    DrawCircleV(pos, radiusPx * 2.20f, Color{ 255, 129,   0,  24 });
    DrawCircleV(pos, radiusPx * 1.65f, Color{ 255, 150,  25,  50 });
    DrawCircleV(pos, radiusPx * 1.26f, Color{ 255, 175,  50,  95 });

    // Primary Sun disc (#ff8100)
    DrawCircleV(pos, radiusPx, Color{ 255, 129, 0, 255 });

    // Inner photosphere and bright hot core
    DrawCircleV(pos, radiusPx * 0.78f, Color{ 255, 170,  45, 165 });
    DrawCircleV(pos, radiusPx * 0.48f, Color{ 255, 222, 120, 195 });

    // Subtle surface granulation / sunspots
    DrawCircleV(Vector2{ pos.x - radiusPx * 0.32f, pos.y + radiusPx * 0.18f },
                radiusPx * 0.11f, Color{ 210, 90, 0, 110 });
    DrawCircleV(Vector2{ pos.x + radiusPx * 0.28f, pos.y - radiusPx * 0.25f },
                radiusPx * 0.08f, Color{ 210, 90, 0, 100 });
    DrawCircleV(Vector2{ pos.x + radiusPx * 0.15f, pos.y + radiusPx * 0.36f },
                radiusPx * 0.07f, Color{ 255, 240, 180, 130 });
}

static void drawEarthDetailed(Vector2 pos, float radiusPx) {
    // Soft blue atmosphere halo
    DrawCircleV(pos, radiusPx * 1.24f, Color{  90, 180, 255,  45 });
    DrawCircleV(pos, radiusPx * 1.10f, Color{ 120, 200, 255,  70 });

    // Ocean base
    DrawCircleV(pos, radiusPx, Color{ 35, 115, 220, 255 });

    // Continents (all kept strictly inside the disc)
    const Color landDark  = {  58, 155,  78, 240 };
    const Color landLight = {  92, 182,  98, 200 };
    DrawCircleV(Vector2{ pos.x - radiusPx * 0.34f, pos.y - radiusPx * 0.10f }, radiusPx * 0.24f, landDark);
    DrawCircleV(Vector2{ pos.x - radiusPx * 0.26f, pos.y + radiusPx * 0.26f }, radiusPx * 0.18f, landDark);
    DrawCircleV(Vector2{ pos.x + radiusPx * 0.28f, pos.y - radiusPx * 0.18f }, radiusPx * 0.26f, landDark);
    DrawCircleV(Vector2{ pos.x + radiusPx * 0.22f, pos.y + radiusPx * 0.22f }, radiusPx * 0.19f, landLight);
    DrawCircleV(Vector2{ pos.x + radiusPx * 0.32f, pos.y - radiusPx * 0.20f }, radiusPx * 0.14f, landLight);

    // Polar ice cap
    DrawCircleV(Vector2{ pos.x, pos.y - radiusPx * 0.72f }, radiusPx * 0.18f, Color{ 240, 248, 255, 210 });

    // Cloud wisps
    const Color cloud = { 255, 255, 255, 120 };
    DrawCircleV(Vector2{ pos.x - radiusPx * 0.10f, pos.y - radiusPx * 0.38f }, radiusPx * 0.16f, cloud);
    DrawCircleV(Vector2{ pos.x + radiusPx * 0.35f, pos.y + radiusPx * 0.05f }, radiusPx * 0.14f, cloud);
    DrawCircleV(Vector2{ pos.x - radiusPx * 0.35f, pos.y + radiusPx * 0.38f }, radiusPx * 0.13f, cloud);

    // Subtle sunlit highlight facing the Sun at origin (0, 0)
    float dist = std::sqrt(pos.x * pos.x + pos.y * pos.y);
    if (dist > 1e-4f) {
        float nx = -pos.x / dist;
        float ny = -pos.y / dist;
        DrawCircleV(Vector2{ pos.x + nx * radiusPx * 0.28f, pos.y + ny * radiusPx * 0.28f },
                    radiusPx * 0.55f, Color{ 255, 255, 255, 32 });
    }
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
        float minScreenPx = (body.name == "Sun")
            ? 12.0f
            : std::clamp(static_cast<float>(body.radius * 130.0), 5.0f, 14.0f);
        float minWorldPx = minScreenPx / camera.zoom;
        float radiusPx = std::max(minWorldPx, static_cast<float>(body.radius * PIXELS_PER_AU));

        if (body.name == "Sun") {
            drawSunDetailed(pos, radiusPx);
        } else if (body.name == "Earth") {
            drawEarthDetailed(pos, radiusPx);
        } else {
            DrawCircleV(pos, radiusPx, toRaylibColor(body.color, body.color.a));
        }
    }

    EndMode2D();
}

static void drawTextUi(const Font& font, const char* text, float x, float y, float fontSize, Color color) {
    DrawTextEx(font, text, Vector2{ x, y }, fontSize, 1.0f, color);
}

static void drawButton(const Font& font, Rectangle rect, const char* label,
                       bool hovered, bool active) {
    Color bg = active
        ? Color{ 255, 129, 0, 235 }
        : (hovered ? Color{ 55, 55, 70, 230 } : Color{ 30, 30, 40, 210 });
    Color border = (active || hovered) ? Color{ 255, 129, 0, 255 } : Color{ 110, 110, 130, 255 };
    Color textColor = active ? BLACK : RAYWHITE;

    DrawRectangleRounded(rect, 0.25f, 6, bg);
    DrawRectangleRoundedLinesEx(rect, 0.25f, 6, 1.5f, border);

    const float fontSize = 15.0f;
    Vector2 dim = MeasureTextEx(font, label, fontSize, 1.0f);
    drawTextUi(font, label,
               rect.x + (rect.width - dim.x) * 0.5f,
               rect.y + (rect.height - dim.y) * 0.5f,
               fontSize, textColor);
}

void drawOverlay(const Font& font, int screenWidth, int screenHeight,
                 double elapsedYears, const UiState& ui) {
    // Centered title
    const char* title = "Orbit Lab";
    const float titleSize = 28.0f;
    Vector2 titleDim = MeasureTextEx(font, title, titleSize, 1.0f);
    drawTextUi(font, title, (screenWidth - titleDim.x) * 0.5f, 14.0f, titleSize, RAYWHITE);

    // Top-left simulation status
    char infoBuf[128];
    if (ui.realTime) {
        double elapsedSeconds = elapsedYears * 31557600.0;
        std::snprintf(infoBuf, sizeof(infoBuf), "Time: %.1f s (%.6f yr)", elapsedSeconds, elapsedYears);
    } else {
        std::snprintf(infoBuf, sizeof(infoBuf), "Time: %.2f yr", elapsedYears);
    }
    drawTextUi(font, infoBuf, 14.0f, 14.0f, 18.0f, RAYWHITE);

    if (ui.realTime) {
        std::snprintf(infoBuf, sizeof(infoBuf), "Speed: 1x Real-Time (1s = 1s)%s",
                      ui.paused ? "  [PAUSED]" : "");
        drawTextUi(font, infoBuf, 14.0f, 38.0f, 16.0f,
                   ui.paused ? YELLOW : Color{ 255, 175, 80, 255 });
    } else {
        std::snprintf(infoBuf, sizeof(infoBuf), "Speed: %.2f yr/s%s",
                      ui.yearsPerSecond, ui.paused ? "  [PAUSED]" : "");
        drawTextUi(font, infoBuf, 14.0f, 38.0f, 16.0f, ui.paused ? YELLOW : LIGHTGRAY);
    }

    std::snprintf(infoBuf, sizeof(infoBuf), "Trails: %s", ui.showTrails ? "ON" : "OFF");
    drawTextUi(font, infoBuf, 14.0f, 58.0f, 16.0f, LIGHTGRAY);

    // Top-right buttons
    drawButton(font, Ui::getRealTimeButtonRect(screenWidth),
               ui.realTime ? "Real Time: ON (1)" : "Real Time (1)",
               ui.realTimeHovered, ui.realTime);
    drawButton(font, Ui::getResetViewButtonRect(screenWidth),
               "Reset View (V)",
               ui.resetViewHovered, false);

    // Bottom controls & scale disclaimer
    drawTextUi(font,
               "Space: Pause  |  [ / ]: Speed  |  1: Real-Time  |  T: Trails  |  Wheel: Zoom  |  Right-Drag: Pan  |  V: Reset View  |  R: Reset Sim",
               14.0f, static_cast<float>(screenHeight - 28), 14.0f, GRAY);

    const char* scaleNote = "sizes not to scale";
    const float noteSize = 14.0f;
    Vector2 noteDim = MeasureTextEx(font, scaleNote, noteSize, 1.0f);
    drawTextUi(font, scaleNote,
               static_cast<float>(screenWidth) - noteDim.x - 14.0f,
               static_cast<float>(screenHeight - 27), noteSize, GRAY);
}

void drawStartMenu(const Font& font, int screenWidth, int screenHeight,
                   const UiState& ui) {
    // Solid black background
    DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);

    // Title
    const char* title = "Orbit Lab";
    const float titleSize = 54.0f;
    Vector2 titleDim = MeasureTextEx(font, title, titleSize, 1.0f);
    drawTextUi(font, title,
               (screenWidth - titleDim.x) * 0.5f,
               screenHeight * 0.5f - 115.0f,
               titleSize, RAYWHITE);

    // Subtitle
    const char* subtitle = "2D Solar System & Newton's Gravity Simulation";
    const float subSize = 20.0f;
    Vector2 subDim = MeasureTextEx(font, subtitle, subSize, 1.0f);
    drawTextUi(font, subtitle,
               (screenWidth - subDim.x) * 0.5f,
               screenHeight * 0.5f - 45.0f,
               subSize, LIGHTGRAY);

    // Start button
    Rectangle startBtn = Ui::getStartButtonRect(screenWidth, screenHeight);
    Color fill = ui.startHovered ? Color{ 255, 129, 0, 255 } : Color{ 40, 40, 52, 240 };
    Color border = Color{ 255, 129, 0, 255 };
    DrawRectangleRounded(startBtn, 0.25f, 8, fill);
    DrawRectangleRoundedLinesEx(startBtn, 0.25f, 8, 2.0f, border);

    const char* btnLabel = "Start Simulation";
    const float btnFontSize = 22.0f;
    Vector2 btnDim = MeasureTextEx(font, btnLabel, btnFontSize, 1.0f);
    drawTextUi(font, btnLabel,
               startBtn.x + (startBtn.width - btnDim.x) * 0.5f,
               startBtn.y + (startBtn.height - btnDim.y) * 0.5f,
               btnFontSize, ui.startHovered ? BLACK : RAYWHITE);

    // Hint below button
    const char* hint = "Press Enter or click Start  |  sizes not to scale";
    const float hintSize = 15.0f;
    Vector2 hintDim = MeasureTextEx(font, hint, hintSize, 1.0f);
    drawTextUi(font, hint,
               (screenWidth - hintDim.x) * 0.5f,
               startBtn.y + startBtn.height + 22.0f,
               hintSize, GRAY);
}

} // namespace Render
