#include "scenario.h"
#include <cmath>

namespace Scenario {

World createSunAndMercury() {
    World world;

    // Sun: at origin, mass = 1.0 solar mass, color #ff8100
    Body sun;
    sun.id       = 0;
    sun.name     = "Sun";
    sun.mass     = 1.0;
    sun.position = { 0.0, 0.0 };
    sun.velocity = { 0.0, 0.0 };
    sun.radius   = 0.16; // ~24 px at 150 px/AU (not to scale)
    sun.color    = { 255, 129, 0, 255 };
    world.bodies.push_back(sun);

    // Mercury: distance = 0.387 AU, mass = 1.66e-7 solar masses
    // Circular orbital speed v = sqrt(G * M_sun / a)
    const double a = 0.387;
    const double v = std::sqrt(PhysicsConstants::G * sun.mass / a);

    Body mercury;
    mercury.id       = 1;
    mercury.name     = "Mercury";
    mercury.mass     = 1.66e-7;
    mercury.position = { a, 0.0 };
    mercury.velocity = { 0.0, v };
    mercury.radius   = 0.035; // ~5.25 px at 150 px/AU (scaled down relative to Sun, not to scale)
    mercury.color    = { 169, 163, 158, 255 }; // Mercury's rocky grey-brown
    world.bodies.push_back(mercury);

    return world;
}

} // namespace Scenario
