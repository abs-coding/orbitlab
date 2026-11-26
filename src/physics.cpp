#include "physics.h"
#include <cmath>

std::vector<Vec2> World::computeAccelerations() const {
    const std::size_t n = bodies.size();
    std::vector<Vec2> acc(n, { 0.0, 0.0 });
    const double eps2 = PhysicsConstants::EPS * PhysicsConstants::EPS;

    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = 0; j < n; ++j) {
            if (i == j) continue;

            Vec2 diff = bodies[j].position - bodies[i].position;
            double dist2 = diff.lengthSquared() + eps2;
            double invDist3 = 1.0 / (dist2 * std::sqrt(dist2));

            acc[i] += diff * (PhysicsConstants::G * bodies[j].mass * invDist3);
        }
    }

    return acc;
}

void World::step(double dt) {
    // Semi-implicit Euler:
    // 1. Compute accelerations from current positions
    std::vector<Vec2> acc = computeAccelerations();

    // 2. Update velocity first, then position using the NEW velocity
    for (std::size_t i = 0; i < bodies.size(); ++i) {
        bodies[i].velocity += acc[i] * dt;
        bodies[i].position += bodies[i].velocity * dt;
    }

    elapsedYears += dt;
    ++stepCount;

    if (stepCount % TRAIL_SAMPLE_INTERVAL == 0) {
        for (Body& body : bodies) {
            body.recordTrailPoint();
        }
    }
}
