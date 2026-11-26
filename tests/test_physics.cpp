#include "physics.h"
#include "scenario.h"
#include "vec2.h"

#include <cassert>
#include <cmath>
#include <iostream>

static bool approxEqual(double a, double b, double tol = 1e-9) {
    return std::abs(a - b) <= tol;
}

static void testVec2() {
    Vec2 a{ 3.0, 4.0 };
    Vec2 b{ 1.0, -2.0 };

    Vec2 sum = a + b;
    assert(approxEqual(sum.x, 4.0) && approxEqual(sum.y, 2.0));

    Vec2 diff = a - b;
    assert(approxEqual(diff.x, 2.0) && approxEqual(diff.y, 6.0));

    Vec2 scaled = a * 2.0;
    assert(approxEqual(scaled.x, 6.0) && approxEqual(scaled.y, 8.0));

    Vec2 scaledLeft = 2.0 * a;
    assert(approxEqual(scaledLeft.x, 6.0) && approxEqual(scaledLeft.y, 8.0));

    Vec2 divided = a / 2.0;
    assert(approxEqual(divided.x, 1.5) && approxEqual(divided.y, 2.0));

    assert(approxEqual(a.length(), 5.0));

    Vec2 norm = a.normalized();
    assert(approxEqual(norm.length(), 1.0));
    assert(approxEqual(norm.x, 0.6) && approxEqual(norm.y, 0.8));

    Vec2 zero{ 0.0, 0.0 };
    Vec2 zeroNorm = zero.normalized();
    assert(approxEqual(zeroNorm.x, 0.0) && approxEqual(zeroNorm.y, 0.0));

    std::cout << "[PASS] Vec2 tests\n";
}

static void testMercuryOrbit() {
    World world = Scenario::createSunAndMercury();
    assert(world.bodies.size() == 2);

    const double a = 0.387;
    // Kepler's 3rd law: T = sqrt(a^3) years (for M_sun = 1.0)
    const double period = std::sqrt(a * a * a);
    const double dt = PhysicsConstants::DEFAULT_DT;
    const int steps = static_cast<int>(std::round(period / dt));

    double minDist = 1e9;
    double maxDist = 0.0;

    for (int i = 0; i < steps; ++i) {
        world.step(dt);
        const Body& sun = world.bodies[0];
        const Body& mercury = world.bodies[1];
        double r = (mercury.position - sun.position).length();
        if (r < minDist) minDist = r;
        if (r > maxDist) maxDist = r;
    }

    const Body& sun = world.bodies[0];
    const Body& mercury = world.bodies[1];
    Vec2 startPos{ a, 0.0 };
    double returnErr = (mercury.position - sun.position - startPos).length();

    // Must return within 1% of orbital radius and stay circular
    assert(returnErr < a * 0.01);
    assert(std::abs(minDist - a) < a * 0.01);
    assert(std::abs(maxDist - a) < a * 0.01);

    std::cout << "[PASS] Mercury orbit test (period ~ " << period
              << " yr, return error = " << returnErr << " AU)\n";
}

int main() {
    testVec2();
    testMercuryOrbit();
    std::cout << "All physics tests passed.\n";
    return 0;
}
