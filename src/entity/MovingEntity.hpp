#pragma once
#include "Entity.hpp"

// Adds directional movement to Entity.
// pos += direction * (speed * dt)  —  component-wise, matching original physics.
class MovingEntity : public Entity {
public:
    Vec2 direction;  // unit-ish direction vector, e.g. (0, 1) = down
    Vec2 speed;      // pixels/second per axis (usually same x and y)

    void update(float dt) override {
        pos += direction * (speed * dt);
        Entity::update(dt);
    }
};
