#include "scenario.h"
#include <cmath>
#include <vector>

namespace Scenario {

namespace {
    struct PlanetSpec {
        const char* name;
        double distanceAU;
        double massSolar;
        double displayRadiusAU; // compressed visual scale (not to scale)
        ColorRGBA color;
    };

    Body makePlanet(int id, const PlanetSpec& spec, double centralMass) {
        const double v = std::sqrt(PhysicsConstants::G * centralMass / spec.distanceAU);
        Body b;
        b.id       = id;
        b.name     = spec.name;
        b.mass     = spec.massSolar;
        b.position = { spec.distanceAU, 0.0 };
        // Negative y velocity in screen coords (+y down) gives counter-clockwise orbit
        // as viewed from above the ecliptic north pole.
        b.velocity = { 0.0, -v };
        b.radius   = spec.displayRadiusAU;
        b.color    = spec.color;
        b.recordTrailPoint();
        return b;
    }
} // namespace

World createSunAndMercury() {
    World world;

    Body sun;
    sun.id       = 0;
    sun.name     = "Sun";
    sun.mass     = 1.0;
    sun.position = { 0.0, 0.0 };
    sun.velocity = { 0.0, 0.0 };
    sun.radius   = 0.16; // ~24 px at 150 px/AU (not to scale)
    sun.color    = { 255, 129, 0, 255 }; // #ff8100
    sun.recordTrailPoint();
    world.bodies.push_back(sun);

    const PlanetSpec mercurySpec{ "Mercury", 0.387, 1.66e-7, 0.024, { 169, 163, 158, 255 } };
    world.bodies.push_back(makePlanet(1, mercurySpec, sun.mass));

    return world;
}

World createSolarSystem() {
    World world;

    Body sun;
    sun.id       = 0;
    sun.name     = "Sun";
    sun.mass     = 1.0;
    sun.position = { 0.0, 0.0 };
    sun.velocity = { 0.0, 0.0 };
    sun.radius   = 0.16; // ~24 px at 150 px/AU (not to scale)
    sun.color    = { 255, 129, 0, 255 }; // #ff8100
    world.bodies.push_back(sun);

    // Exact distances and masses from spec section 4, in real-life sequence.
    // Display radii preserve relative size ordering while staying visible.
    const std::vector<PlanetSpec> planets = {
        { "Mercury", 0.387, 1.66e-7, 0.024, { 169, 163, 158, 255 } }, // rocky grey-brown
        { "Venus",   0.723, 2.45e-6, 0.042, { 230, 195, 130, 255 } }, // pale golden clouds
        { "Earth",   1.000, 3.00e-6, 0.045, {  45, 130, 230, 255 } }, // blue water planet
        { "Mars",    1.524, 3.23e-7, 0.030, { 210,  95,  60, 255 } }, // rusty red-orange
        { "Jupiter", 5.203, 9.50e-4, 0.110, { 215, 175, 130, 255 } }, // warm tan/ochre
        { "Saturn",  9.537, 2.86e-4, 0.095, { 230, 210, 155, 255 } }, // pale gold
        { "Uranus",  19.19, 4.36e-5, 0.076, { 130, 215, 225, 255 } }, // pale cyan ice
        { "Neptune", 30.07, 5.15e-5, 0.072, {  65, 105, 225, 255 } }, // deep azure blue
    };

    Vec2 totalMomentum{ 0.0, 0.0 };
    for (std::size_t i = 0; i < planets.size(); ++i) {
        Body planet = makePlanet(static_cast<int>(i + 1), planets[i], sun.mass);
        totalMomentum += planet.velocity * planet.mass;
        world.bodies.push_back(planet);
    }

    // Give the Sun a small opposite velocity so total momentum is zero and the system does not drift.
    world.bodies[0].velocity = -1.0 * (totalMomentum / world.bodies[0].mass);
    world.bodies[0].recordTrailPoint();

    return world;
}

} // namespace Scenario
