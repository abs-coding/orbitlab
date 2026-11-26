#pragma once

#include "vec2.h"
#include <cstdint>
#include <deque>
#include <string>

// Pure RGBA color struct so physics/body never depends on raylib.
struct ColorRGBA {
    std::uint8_t r = 255;
    std::uint8_t g = 255;
    std::uint8_t b = 255;
    std::uint8_t a = 255;
};

struct Body {
    static constexpr std::size_t MAX_TRAIL_POINTS = 1000;

    int id = 0;
    std::string name;
    double mass = 0.0;       // solar masses (Sun = 1.0)
    Vec2 position;           // AU
    Vec2 velocity;           // AU / year
    double radius = 0.0;     // display & collision radius in AU (not to scale)
    ColorRGBA color;
    std::deque<Vec2> trail;  // ring buffer of recent positions in AU

    void recordTrailPoint() {
        trail.push_back(position);
        if (trail.size() > MAX_TRAIL_POINTS) {
            trail.pop_front();
        }
    }
};
