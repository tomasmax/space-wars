#pragma once
#include "Enemy.hpp"

// Type 1: moves diagonally and bounces off left/right walls, shoots downward.
class ShooterEnemy : public Enemy {
public:
    EnemyType type() const override { return EnemyType::Shooter; }
    void init(AssetCache& cache, int level) override;
    void update(float dt) override;

private:
    WeaponSystem weapons_;
    float        fireTimer_ = 0.f;
    static constexpr float kFireRate = 0.7f;
};
