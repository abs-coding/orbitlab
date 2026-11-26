#pragma once

#include <cmath>

struct Vec2 {
    double x = 0.0;
    double y = 0.0;

    Vec2 operator+(const Vec2& other) const { return { x + other.x, y + other.y }; }
    Vec2 operator-(const Vec2& other) const { return { x - other.x, y - other.y }; }
    Vec2 operator*(double scalar) const      { return { x * scalar, y * scalar }; }
    Vec2 operator/(double scalar) const      { return { x / scalar, y / scalar }; }

    Vec2& operator+=(const Vec2& other) { x += other.x; y += other.y; return *this; }
    Vec2& operator-=(const Vec2& other) { x -= other.x; y -= other.y; return *this; }
    Vec2& operator*=(double scalar)     { x *= scalar; y *= scalar; return *this; }
    Vec2& operator/=(double scalar)     { x /= scalar; y /= scalar; return *this; }

    double lengthSquared() const { return x * x + y * y; }
    double length() const        { return std::sqrt(lengthSquared()); }

    Vec2 normalized() const {
        double len = length();
        if (len == 0.0) return { 0.0, 0.0 };
        return { x / len, y / len };
    }
};

inline Vec2 operator*(double scalar, const Vec2& v) {
    return { v.x * scalar, v.y * scalar };
}
