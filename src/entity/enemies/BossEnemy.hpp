#pragma once
#include "Enemy.hpp"

// Type 2: 100 HP, descends to top of screen then patrols horizontally, shoots.
class BossEnemy : public Enemy {
public:
    EnemyType type() const override { return EnemyType::Boss; }
    void init(AssetCache& cache, int level) override;
    void update(float dt) override;

private:
    WeaponSystem weapons_;
    bool         descended_ = false;   // true once boss has reached patrol Y
    static constexpr float kFireRate  = 0.7f;
    static constexpr float kPatrolY   = 4.f;
};
