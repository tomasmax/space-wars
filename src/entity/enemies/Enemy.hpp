#pragma once
#include "../Ship.hpp"
#include "../../core/AssetCache.hpp"

enum class EnemyType { Simple = 0, Shooter = 1, Boss = 2 };

class Enemy : public Ship {
public:
    bool exploding = false;  // death animation playing; removed when it ends

    virtual EnemyType type()                             const = 0;
    virtual void      init(AssetCache& cache, int level)       = 0;

    // Moves, animates and fires one frame. Per-type steering goes in behave().
    void update(float dt) override;

    // Starts the death animation; the enemy is removed once it finishes.
    void triggerExplosion();

    ~Enemy() override = default;

protected:
    // Per-type steering and firing. Called once per live frame, after movement.
    virtual void behave(float /*dt*/) {}

    void addExplosionAnim(AssetCache& cache, bool large = false);
    void bounceOffSides();     // reverses direction.x at the screen edges
    void shootDown(float dt);  // one shot from the bottom-centre of the sprite
};
