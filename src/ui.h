#pragma once

#include "raylib.h"

enum class AppScreen {
    StartMenu,
    Simulation
};

struct UiState {
    AppScreen screen = AppScreen::StartMenu;
    bool paused = false;
    bool showTrails = true;
    double yearsPerSecond = 0.25;
    bool startHovered = false;
    bool resetViewHovered = false;
};

namespace Ui {
    Rectangle getStartButtonRect(int screenWidth, int screenHeight);
    Rectangle getResetViewButtonRect(int screenWidth);

    // Returns true if the user triggered "Start Simulation".
    bool updateStartMenu(UiState& ui, int screenWidth, int screenHeight);

    // Returns true if the user clicked "Reset View" (or pressed V).
    bool checkResetView(UiState& ui, int screenWidth);
}
