#pragma once
#include <cmath>

struct Vec2 {
    float x = 0.f, y = 0.f;

    Vec2() = default;
    constexpr Vec2(float x, float y) : x(x), y(y) {}

    Vec2 operator+(const Vec2& o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(const Vec2& o) const { return {x - o.x, y - o.y}; }
    // Component-wise multiply (matches original Bektore2D behaviour)
    Vec2 operator*(const Vec2& o) const { return {x * o.x, y * o.y}; }
    Vec2 operator*(float s)        const { return {x * s,   y * s};   }
    Vec2 operator/(float s)        const { return {x / s,   y / s};   }
    Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    Vec2& operator*=(float s)       { x *= s;   y *= s;   return *this; }

    float length()   const { return std::sqrt(x*x + y*y); }
    Vec2  unit()     const { float l = length(); return l > 0 ? *this / l : Vec2{0,0}; }

    // Clamp each component independently
    Vec2 clamp(const Vec2& lo, const Vec2& hi) const {
        return {
            x < lo.x ? lo.x : (x > hi.x ? hi.x : x),
            y < lo.y ? lo.y : (y > hi.y ? hi.y : y)
        };
    }
};

inline Vec2 operator*(float s, const Vec2& v) { return {s * v.x, s * v.y}; }
