#pragma once
#include "Enemy.hpp"

// Type 2: 100 HP, descends to the top of the screen, then patrols horizontally and shoots.
class BossEnemy : public Enemy {
public:
    EnemyType type() const override { return EnemyType::Boss; }
    void init(AssetCache& cache, int level) override;

protected:
    void behave(float dt) override;

private:
    bool descended_ = false;  // true once the boss has reached the patrol row
    static constexpr float kFireRate = 0.7f;
    static constexpr float kPatrolY  = 4.f;
};
