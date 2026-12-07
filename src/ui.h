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
    double yearsPerSecond = 0.25;
    bool startHovered = false;
    bool resetViewHovered = false;
    bool realTimeHovered = false;
};

namespace Ui {
    Rectangle getStartButtonRect(int screenWidth, int screenHeight);
    Rectangle getRealTimeButtonRect(int screenHeight);
    Rectangle getResetViewButtonRect(int screenHeight);

    // Returns true if the user triggered "Start Simulation".
    bool updateStartMenu(UiState& ui, int screenWidth, int screenHeight);

    // Returns true if the user clicked "Reset View" (or pressed V).
    bool checkResetView(UiState& ui, int screenHeight);

    // Checks if the user clicked "Real Time" (or pressed 1) and toggles ui.realTime.
    void updateRealTimeToggle(UiState& ui, int screenHeight);
}
