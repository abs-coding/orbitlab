#include "ui.h"

namespace Ui {

Rectangle getStartButtonRect(int screenWidth, int screenHeight) {
    const float w = 250.0f;
    const float h = 54.0f;
    return Rectangle{
        (screenWidth - w) * 0.5f,
        screenHeight * 0.5f + 20.0f,
        w,
        h
    };
}

Rectangle getResetViewButtonRect(int screenWidth) {
    const float w = 138.0f;
    const float h = 32.0f;
    return Rectangle{
        static_cast<float>(screenWidth) - w - 14.0f,
        14.0f,
        w,
        h
    };
}

Rectangle getRealTimeButtonRect(int screenWidth) {
    const float w = 148.0f;
    const float h = 32.0f;
    Rectangle resetRect = getResetViewButtonRect(screenWidth);
    return Rectangle{
        resetRect.x - w - 10.0f,
        14.0f,
        w,
        h
    };
}

bool updateStartMenu(UiState& ui, int screenWidth, int screenHeight) {
    Rectangle btn = getStartButtonRect(screenWidth, screenHeight);
    Vector2 mouse = GetMousePosition();
    ui.startHovered = CheckCollisionPointRec(mouse, btn);

    bool clicked = ui.startHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool keyStart = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE);

    if (clicked || keyStart) {
        ui.screen = AppScreen::Simulation;
        return true;
    }
    return false;
}

bool checkResetView(UiState& ui, int screenWidth) {
    Rectangle btn = getResetViewButtonRect(screenWidth);
    Vector2 mouse = GetMousePosition();
    ui.resetViewHovered = CheckCollisionPointRec(mouse, btn);

    bool clicked = ui.resetViewHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool keyResetView = IsKeyPressed(KEY_V);
    return clicked || keyResetView;
}

void updateRealTimeToggle(UiState& ui, int screenWidth) {
    Rectangle btn = getRealTimeButtonRect(screenWidth);
    Vector2 mouse = GetMousePosition();
    ui.realTimeHovered = CheckCollisionPointRec(mouse, btn);

    bool clicked = ui.realTimeHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool keyToggle = IsKeyPressed(KEY_ONE);
    if (clicked || keyToggle) {
        ui.realTime = !ui.realTime;
    }
}

} // namespace Ui
