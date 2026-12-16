#pragma once
#include "../Ship.hpp"
#include "../../core/AssetCache.hpp"

enum class EnemyType { Simple = 0, Shooter = 1, Boss = 2 };

class Enemy : public Ship {
public:
    bool exploding = false;  // explosion animation playing; remove when done

    virtual EnemyType type()              const = 0;
    virtual void      init(AssetCache& cache, int level) = 0;
    // update may advance weapon system too
    void update(float dt) override;

    // Starts the death animation; the enemy is removed once it finishes.
    void triggerExplosion();

    ~Enemy() override = default;

protected:
    // Shared explosion animation setup helper
    void addExplosionAnim(AssetCache& cache, bool large = false);
};
