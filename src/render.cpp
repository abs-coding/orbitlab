#include "render.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace Render {

// Anthropic-inspired warm editorial palette over pure black space
namespace Theme {
    constexpr Color PARCHMENT   = { 244, 240, 234, 255 }; // #F4F0EA
    constexpr Color WARM_STONE  = { 172, 164, 152, 255 }; // #ACA498
    constexpr Color MUTED_STONE = { 120, 113, 104, 255 }; // #787168
    constexpr Color TERRACOTTA  = { 217, 119,  87, 255 }; // #D97757
    constexpr Color CARD_BG     = {  24,  22,  20, 228 }; // #181614
    constexpr Color CARD_HOVER  = {  38,  34,  30, 240 }; // #26221E
    constexpr Color CARD_BORDER = {  62,  56,  50, 255 }; // #3E3832
}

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

static float toVisualRadiusPx(double rAU) {
    if (rAU < 1e-12) return 0.0f;
    static const double shiftPow = std::pow(DISTANCE_SHIFT_AU, static_cast<double>(DISTANCE_EXPONENT));
    double rVis = std::pow(rAU + DISTANCE_SHIFT_AU, static_cast<double>(DISTANCE_EXPONENT)) - shiftPow;
    return static_cast<float>(rVis * PIXELS_PER_AU);
}

static Font tryLoadFirstFont(const char* const* paths, int count, int size, bool& outOwns) {
    for (int i = 0; i < count; ++i) {
        if (FileExists(paths[i])) {
            Font font = LoadFontEx(paths[i], size, nullptr, 0);
            if (font.texture.id != 0) {
                SetTextureFilter(font.texture, TEXTURE_FILTER_BILINEAR);
                outOwns = true;
                return font;
            }
        }
    }
    outOwns = false;
    return GetFontDefault();
}

UiFonts loadUiFonts() {
    UiFonts fonts;
    const char* serifCandidates[] = {
        "/usr/share/fonts/truetype/liberation/LiberationSerif-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf",
        "/usr/share/fonts/truetype/freefont/FreeSerif.ttf"
    };
    const char* sansCandidates[] = {
        "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf",
        "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    };

    fonts.display = tryLoadFirstFont(serifCandidates, 3, 64, fonts.ownsDisplay);
    fonts.body    = tryLoadFirstFont(sansCandidates, 4, 32, fonts.ownsBody);
    return fonts;
}

void unloadUiFonts(UiFonts& fonts) {
    if (fonts.ownsDisplay) UnloadFont(fonts.display);
    if (fonts.ownsBody)    UnloadFont(fonts.body);
    fonts.ownsDisplay = false;
    fonts.ownsBody    = false;
}

static void drawStarfield(int screenWidth, int screenHeight) {
    // Deterministic subtle background stars for a clean astronomical chart feel
    constexpr int STAR_COUNT = 130;
    for (int i = 0; i < STAR_COUNT; ++i) {
        unsigned int h1 = static_cast<unsigned int>(i * 2654435761u + 1013904223u);
        unsigned int h2 = static_cast<unsigned int>(i * 2246822519u + 3266489917u);
        float x = static_cast<float>(h1 % static_cast<unsigned int>(screenWidth));
        float y = static_cast<float>(h2 % static_cast<unsigned int>(screenHeight));
        unsigned char alpha = static_cast<unsigned char>(22 + (h1 >> 24) % 52);
        float size = ((h2 >> 28) == 0) ? 1.5f : 1.0f;
        DrawCircleV(Vector2{ x, y }, size, Color{ 244, 240, 234, alpha });
    }
}

static void drawSunDetailed(Vector2 pos, float radiusPx) {
    // Soft outer corona / radial glow
    DrawCircleV(pos, radiusPx * 2.30f, Color{ 255, 129,   0,  22 });
    DrawCircleV(pos, radiusPx * 1.70f, Color{ 255, 150,  25,  48 });
    DrawCircleV(pos, radiusPx * 1.28f, Color{ 255, 175,  50,  95 });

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

static void drawSunlitHighlight(Vector2 pos, float radiusPx) {
    float dist = std::sqrt(pos.x * pos.x + pos.y * pos.y);
    if (dist > 1e-4f) {
        float nx = -pos.x / dist;
        float ny = -pos.y / dist;
        DrawCircleV(Vector2{ pos.x + nx * radiusPx * 0.26f, pos.y + ny * radiusPx * 0.26f },
                    radiusPx * 0.56f, Color{ 255, 255, 255, 34 });
    }
}

static void drawHorizontalBand(Vector2 pos, float radiusPx, float yFrac, float halfHeightFrac, Color color) {
    float maxXFrac = std::sqrt(std::max(0.0f, 1.0f - yFrac * yFrac)) * 0.92f;
    if (maxXFrac <= 0.05f) return;
    float w = maxXFrac * 2.0f * radiusPx;
    float h = halfHeightFrac * 2.0f * radiusPx;
    Rectangle rect{
        pos.x - w * 0.5f,
        pos.y + yFrac * radiusPx - h * 0.5f,
        w,
        h
    };
    DrawRectangleRounded(rect, 0.8f, 6, color);
}

static void drawRingArc(Vector2 pos, float rx, float ry, float tiltRad,
                        float startAngle, float endAngle, float thickness, Color color) {
    constexpr int SEGMENTS = 28;
    const float cosT = std::cos(tiltRad);
    const float sinT = std::sin(tiltRad);

    auto evalPoint = [&](float a) {
        float lx = rx * std::cos(a);
        float ly = ry * std::sin(a);
        return Vector2{
            pos.x + lx * cosT - ly * sinT,
            pos.y + lx * sinT + ly * cosT
        };
    };

    Vector2 prev = evalPoint(startAngle);
    for (int i = 1; i <= SEGMENTS; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(SEGMENTS);
        float angle = startAngle + (endAngle - startAngle) * t;
        Vector2 curr = evalPoint(angle);
        DrawLineEx(prev, curr, thickness, color);
        prev = curr;
    }
}

static void drawPlanetDetailed(const Body& body, Vector2 pos, float radiusPx) {
    const Color base = toRaylibColor(body.color, body.color.a);

    if (body.name == "Mercury") {
        DrawCircleV(pos, radiusPx, base);
        DrawCircleV(Vector2{ pos.x - radiusPx * 0.30f, pos.y - radiusPx * 0.18f },
                    radiusPx * 0.22f, Color{ 130, 124, 118, 220 });
        DrawCircleV(Vector2{ pos.x + radiusPx * 0.28f, pos.y + radiusPx * 0.24f },
                    radiusPx * 0.17f, Color{ 130, 124, 118, 220 });
        DrawCircleV(Vector2{ pos.x + radiusPx * 0.12f, pos.y - radiusPx * 0.36f },
                    radiusPx * 0.12f, Color{ 195, 188, 182, 170 });
    } else if (body.name == "Venus") {
        DrawCircleV(pos, radiusPx, base);
        drawHorizontalBand(pos, radiusPx, -0.28f, 0.13f, Color{ 245, 220, 165, 155 });
        drawHorizontalBand(pos, radiusPx,  0.18f, 0.14f, Color{ 200, 160,  95, 140 });
    } else if (body.name == "Earth") {
        // Clean blue water planet with subtle atmosphere halo
        DrawCircleV(pos, radiusPx * 1.16f, Color{  90, 180, 255,  45 });
        DrawCircleV(pos, radiusPx, base);
    } else if (body.name == "Mars") {
        DrawCircleV(pos, radiusPx, base);
        DrawCircleV(Vector2{ pos.x - radiusPx * 0.22f, pos.y + radiusPx * 0.12f },
                    radiusPx * 0.30f, Color{ 165,  68,  42, 180 });
        DrawCircleV(Vector2{ pos.x, pos.y - radiusPx * 0.74f },
                    radiusPx * 0.15f, Color{ 245, 240, 235, 200 });
    } else if (body.name == "Jupiter") {
        DrawCircleV(pos, radiusPx, base);
        drawHorizontalBand(pos, radiusPx, -0.40f, 0.10f, Color{ 240, 220, 190, 185 });
        drawHorizontalBand(pos, radiusPx, -0.08f, 0.11f, Color{ 185, 125,  80, 185 });
        drawHorizontalBand(pos, radiusPx,  0.28f, 0.09f, Color{ 238, 215, 180, 175 });
        // Great Red Spot
        DrawCircleV(Vector2{ pos.x + radiusPx * 0.26f, pos.y + radiusPx * 0.26f },
                    radiusPx * 0.16f, Color{ 198,  86,  56, 225 });
    } else if (body.name == "Saturn") {
        constexpr float PI_F = 3.14159265f;
        const float tilt = -0.35f;
        const float rxOuter = radiusPx * 2.05f;
        const float ryOuter = radiusPx * 0.56f;
        const float rxInner = radiusPx * 1.55f;
        const float ryInner = radiusPx * 0.42f;

        drawRingArc(pos, rxOuter, ryOuter, tilt, PI_F, 2.0f * PI_F, radiusPx * 0.18f, Color{ 215, 195, 145, 185 });
        drawRingArc(pos, rxInner, ryInner, tilt, PI_F, 2.0f * PI_F, radiusPx * 0.14f, Color{ 185, 165, 120, 170 });

        DrawCircleV(pos, radiusPx, base);
        drawHorizontalBand(pos, radiusPx,  0.08f, 0.10f, Color{ 205, 182, 125, 150 });
        drawHorizontalBand(pos, radiusPx, -0.30f, 0.08f, Color{ 245, 230, 185, 140 });

        drawRingArc(pos, rxOuter, ryOuter, tilt, 0.0f, PI_F, radiusPx * 0.18f, Color{ 225, 205, 155, 215 });
        drawRingArc(pos, rxInner, ryInner, tilt, 0.0f, PI_F, radiusPx * 0.14f, Color{ 195, 175, 130, 195 });
    } else if (body.name == "Uranus") {
        constexpr float PI_F = 3.14159265f;
        const float tilt = 1.32f;
        const float rx = radiusPx * 1.65f;
        const float ry = radiusPx * 0.42f;

        drawRingArc(pos, rx, ry, tilt, PI_F, 2.0f * PI_F, radiusPx * 0.09f, Color{ 180, 235, 245, 145 });
        DrawCircleV(pos, radiusPx, base);
        drawHorizontalBand(pos, radiusPx, 0.12f, 0.10f, Color{ 165, 230, 240, 120 });
        drawRingArc(pos, rx, ry, tilt, 0.0f, PI_F, radiusPx * 0.09f, Color{ 195, 242, 250, 175 });
    } else if (body.name == "Neptune") {
        DrawCircleV(pos, radiusPx, base);
        drawHorizontalBand(pos, radiusPx, -0.22f, 0.10f, Color{  95, 140, 245, 165 });
        drawHorizontalBand(pos, radiusPx,  0.22f, 0.09f, Color{  45,  78, 190, 165 });
        DrawCircleV(Vector2{ pos.x - radiusPx * 0.24f, pos.y + radiusPx * 0.14f },
                    radiusPx * 0.15f, Color{  35,  60, 155, 210 });
    } else {
        DrawCircleV(pos, radiusPx, base);
    }

    drawSunlitHighlight(pos, radiusPx);
}

void drawWorld(const World& world, const Camera2D& camera, const UiFonts& fonts,
               int screenWidth, int screenHeight, bool showTrails) {
    drawStarfield(screenWidth, screenHeight);

    BeginMode2D(camera);

    // 1. Subtle 2D astronomical chart orbital guide rings
    const double orbitRadiiAU[] = { 0.387, 0.723, 1.000, 1.524, 5.203, 9.537, 19.19, 30.07 };
    for (double rAU : orbitRadiiAU) {
        float rVisPx = toVisualRadiusPx(rAU);
        DrawCircleLinesV(Vector2{ 0.0f, 0.0f }, rVisPx, Color{ 244, 240, 234, 20 });
    }

    // 2. Draw fading trails underneath the bodies
    if (showTrails) {
        for (const Body& body : world.bodies) {
            const std::size_t count = body.trail.size();
            if (count < 2) continue;

            for (std::size_t i = 1; i < count; ++i) {
                float t = static_cast<float>(i) / static_cast<float>(count - 1);
                unsigned char alpha = static_cast<unsigned char>(t * 210.0f);
                DrawLineV(
                    toWorldPx(body.trail[i - 1]),
                    toWorldPx(body.trail[i]),
                    toRaylibColor(body.color, alpha)
                );
            }
        }
    }

    // 3. Draw the Sun, planets, and subtle map labels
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
        } else {
            drawPlanetDetailed(body, pos, radiusPx);

            // Crisp map label scaled cleanly to screen pixels
            float labelSize = 12.0f / camera.zoom;
            float offset = radiusPx + (5.0f / camera.zoom);
            DrawTextEx(fonts.body, body.name.c_str(),
                       Vector2{ pos.x + offset, pos.y - labelSize * 0.5f },
                       labelSize, 0.5f / camera.zoom, Color{ 195, 188, 176, 195 });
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
        ? Theme::TERRACOTTA
        : (hovered ? Theme::CARD_HOVER : Theme::CARD_BG);
    Color border = (active || hovered) ? Theme::TERRACOTTA : Theme::CARD_BORDER;
    Color textColor = active ? BLACK : Theme::PARCHMENT;

    DrawRectangleRounded(rect, 0.28f, 8, bg);
    DrawRectangleRoundedLinesEx(rect, 0.28f, 8, 1.5f, border);

    const float fontSize = 14.5f;
    Vector2 dim = MeasureTextEx(font, label, fontSize, 1.0f);
    drawTextUi(font, label,
               rect.x + (rect.width - dim.x) * 0.5f,
               rect.y + (rect.height - dim.y) * 0.5f,
               fontSize, textColor);
}

void drawOverlay(const UiFonts& fonts, int screenWidth, int screenHeight,
                 double elapsedYears, const UiState& ui) {
    // Centered editorial serif title
    const char* title = "Orbit Lab";
    const float titleSize = 30.0f;
    Vector2 titleDim = MeasureTextEx(fonts.display, title, titleSize, 1.0f);
    drawTextUi(fonts.display, title, (screenWidth - titleDim.x) * 0.5f, 14.0f, titleSize, Theme::PARCHMENT);

    // Top-left warm telemetry card
    Rectangle hudCard{ 14.0f, 14.0f, 232.0f, 76.0f };
    DrawRectangleRounded(hudCard, 0.16f, 8, Theme::CARD_BG);
    DrawRectangleRoundedLinesEx(hudCard, 0.16f, 8, 1.0f, Theme::CARD_BORDER);

    char infoBuf[128];
    if (ui.realTime) {
        double elapsedSeconds = elapsedYears * 31557600.0;
        std::snprintf(infoBuf, sizeof(infoBuf), "Time: %.1f s (%.6f yr)", elapsedSeconds, elapsedYears);
    } else {
        std::snprintf(infoBuf, sizeof(infoBuf), "Time: %.2f yr", elapsedYears);
    }
    drawTextUi(fonts.body, infoBuf, 26.0f, 22.0f, 16.0f, Theme::PARCHMENT);

    if (ui.realTime) {
        std::snprintf(infoBuf, sizeof(infoBuf), "Speed: 1x Real-Time%s",
                      ui.paused ? "  [PAUSED]" : "");
        drawTextUi(fonts.body, infoBuf, 26.0f, 44.0f, 15.0f,
                   ui.paused ? YELLOW : Theme::TERRACOTTA);
    } else {
        std::snprintf(infoBuf, sizeof(infoBuf), "Speed: %.2f yr/s%s",
                      ui.yearsPerSecond, ui.paused ? "  [PAUSED]" : "");
        drawTextUi(fonts.body, infoBuf, 26.0f, 44.0f, 15.0f, ui.paused ? YELLOW : Theme::WARM_STONE);
    }

    std::snprintf(infoBuf, sizeof(infoBuf), "Trails: %s", ui.showTrails ? "ON" : "OFF");
    drawTextUi(fonts.body, infoBuf, 26.0f, 64.0f, 15.0f, Theme::WARM_STONE);

    // Bottom-left option buttons
    drawButton(fonts.body, Ui::getRealTimeButtonRect(screenHeight),
               ui.realTime ? "Real Time: ON (1)" : "Real Time (1)",
               ui.realTimeHovered, ui.realTime);
    drawButton(fonts.body, Ui::getResetViewButtonRect(screenHeight),
               "Reset View (V)",
               ui.resetViewHovered, false);

    // Bottom controls & scale disclaimer
    drawTextUi(fonts.body,
               "Space: Pause  ·  [ / ]: Speed  ·  1: Real-Time  ·  T: Trails  ·  Wheel: Zoom  ·  Right-Drag: Pan  ·  V: Reset View  ·  R: Reset Sim",
               16.0f, static_cast<float>(screenHeight - 26), 14.0f, Theme::MUTED_STONE);

    const char* scaleNote = "sizes not to scale";
    const float noteSize = 14.0f;
    Vector2 noteDim = MeasureTextEx(fonts.body, scaleNote, noteSize, 1.0f);
    drawTextUi(fonts.body, scaleNote,
               static_cast<float>(screenWidth) - noteDim.x - 16.0f,
               static_cast<float>(screenHeight - 26), noteSize, Theme::MUTED_STONE);
}

void drawStartMenu(const UiFonts& fonts, int screenWidth, int screenHeight,
                   const UiState& ui) {
    // Solid black canvas with subtle starfield
    DrawRectangle(0, 0, screenWidth, screenHeight, BLACK);
    drawStarfield(screenWidth, screenHeight);

    // Editorial serif Title
    const char* title = "Orbit Lab";
    const float titleSize = 58.0f;
    Vector2 titleDim = MeasureTextEx(fonts.display, title, titleSize, 1.0f);
    drawTextUi(fonts.display, title,
               (screenWidth - titleDim.x) * 0.5f,
               screenHeight * 0.5f - 122.0f,
               titleSize, Theme::PARCHMENT);

    // Subtitle
    const char* subtitle = "2D Solar System & Newton's Gravity Simulation";
    const float subSize = 19.0f;
    Vector2 subDim = MeasureTextEx(fonts.body, subtitle, subSize, 1.0f);
    drawTextUi(fonts.body, subtitle,
               (screenWidth - subDim.x) * 0.5f,
               screenHeight * 0.5f - 46.0f,
               subSize, Theme::WARM_STONE);

    // Start button (Anthropic terracotta accent)
    Rectangle startBtn = Ui::getStartButtonRect(screenWidth, screenHeight);
    Color fill = ui.startHovered ? Theme::TERRACOTTA : Theme::CARD_BG;
    Color border = Theme::TERRACOTTA;
    DrawRectangleRounded(startBtn, 0.28f, 8, fill);
    DrawRectangleRoundedLinesEx(startBtn, 0.28f, 8, 1.5f, border);

    const char* btnLabel = "Start Simulation";
    const float btnFontSize = 20.0f;
    Vector2 btnDim = MeasureTextEx(fonts.body, btnLabel, btnFontSize, 1.0f);
    drawTextUi(fonts.body, btnLabel,
               startBtn.x + (startBtn.width - btnDim.x) * 0.5f,
               startBtn.y + (startBtn.height - btnDim.y) * 0.5f,
               btnFontSize, ui.startHovered ? BLACK : Theme::PARCHMENT);

    // Hint below button
    const char* hint = "Press Enter or click Start  ·  sizes not to scale";
    const float hintSize = 14.5f;
    Vector2 hintDim = MeasureTextEx(fonts.body, hint, hintSize, 1.0f);
    drawTextUi(fonts.body, hint,
               (screenWidth - hintDim.x) * 0.5f,
               startBtn.y + startBtn.height + 22.0f,
               hintSize, Theme::MUTED_STONE);
}

} // namespace Render
