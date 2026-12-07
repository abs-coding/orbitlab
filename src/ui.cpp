#include "ui.h"

namespace Ui {

Rectangle getStartButtonRect(int screenWidth, int screenHeight) {
    const float w = 270.0f;
    const float h = 58.0f;
    return Rectangle{
        (screenWidth - w) * 0.5f,
        screenHeight * 0.5f + 36.0f,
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

} // namespace Ui
