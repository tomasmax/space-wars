#pragma once
#include "Enemy.hpp"

// Type 0: moves straight down, 2 HP, does not shoot.
class SimpleEnemy : public Enemy {
public:
    EnemyType type() const override { return EnemyType::Simple; }
    void init(AssetCache& cache, int level) override;
    void update(float dt) override;
};
