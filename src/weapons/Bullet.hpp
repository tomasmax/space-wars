#pragma once
#include "../entity/MovingEntity.hpp"
#include "../core/AssetCache.hpp"

// Base bullet class. Extends MovingEntity with damage and collision state.
class Bullet : public MovingEntity {
public:
    int  damage   = 1;
    bool collided = false;

    // shooter: 1 = player (fires up), 2 = enemy (fires down)
    virtual void init(AssetCache& cache, int shooter) = 0;

    virtual ~Bullet() = default;
};
