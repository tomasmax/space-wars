#pragma once
#include "raylib.h"
#include "../math/Vec2.hpp"
#include "../animation/AnimationController.hpp"

// Base 2D game object: has a position, an animation controller, and can draw/collide.
class Entity {
public:
    Vec2               pos;
    AnimationController anim;

    virtual ~Entity() = default;

    virtual void update(float dt) { anim.update(dt); }

    // Draw current animation frame at pos. tint = WHITE for normal drawing.
    void draw(Color tint = WHITE) const;

    // Axis-aligned bounding box using current sprite dimensions.
    Rectangle bounds() const;

    bool collidesWith(const Entity& other) const;

    int spriteW() const;
    int spriteH() const;
};
