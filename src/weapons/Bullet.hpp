#pragma once
#include "raylib.h"
#include "../math/Vec2.hpp"

// A projectile. Plain data: the sprite is owned by AssetCache and only borrowed.
struct Bullet {
    Vec2       pos;
    Vec2       vel;
    Texture2D* tex      = nullptr;
    int        damage   = 1;
    bool       collided = false;

    Rectangle bounds() const {
        return {pos.x, pos.y,
                tex ? (float)tex->width  : 0.f,
                tex ? (float)tex->height : 0.f};
    }
};
