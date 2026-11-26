#pragma once

#include "body.h"
#include <vector>

namespace PhysicsConstants {
    constexpr double PI = 3.14159265358979323846;
    constexpr double G  = 4.0 * PI * PI;   // AU^3 / (solar_mass * year^2)
    constexpr double EPS = 1e-4;           // softening length in AU
    constexpr double DEFAULT_DT = 0.0005;  // fixed timestep in years
}

class World {
public:
    static constexpr int TRAIL_SAMPLE_INTERVAL = 10; // record trail every N steps

    std::vector<Body> bodies;
    double elapsedYears = 0.0;
    int stepCount = 0;

    // Advance the simulation by one fixed timestep dt (in years)
    // using semi-implicit Euler integration.
    void step(double dt);

private:
    std::vector<Vec2> computeAccelerations() const;
};
