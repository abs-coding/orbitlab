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
    bool realTime = false;
    bool showHelp = false;
    double yearsPerSecond = 0.25;
    bool startHovered = false;
};

namespace Ui {
    Rectangle getStartButtonRect(int screenWidth, int screenHeight);

    // Returns true if the user triggered "Start Simulation".
    bool updateStartMenu(UiState& ui, int screenWidth, int screenHeight);
}
