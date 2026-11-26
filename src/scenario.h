#pragma once

#include "physics.h"

namespace Scenario {
    // Creates a two-body simulation with the Sun and Mercury.
    World createSunAndMercury();

    // Creates the full Solar System (Sun + all 8 planets) using spec data.
    World createSolarSystem();
}
