#pragma once
#include "Enemy.hpp"

// Type 1: moves diagonally and bounces off left/right walls, shoots downward.
class ShooterEnemy : public Enemy {
public:
    EnemyType type() const override { return EnemyType::Shooter; }
    void init(AssetCache& cache, int level) override;

protected:
    void behave(float dt) override;

private:
    static constexpr float kFireRate = 0.7f;
};
