#pragma once
#include <vector>
#include <memory>
#include "enemies/Enemy.hpp"
#include "../core/AssetCache.hpp"

// Owns all enemies for a level and manages their lifecycle.
class EnemyManager {
public:
    // Spawn count enemies (last one is always boss).
    // Enemies are pre-queued above the screen, spaced 200px apart.
    void init(AssetCache& cache, int level, int count = 61);

    void update(float dt);
    void draw()   const;

    bool isEmpty() const { return enemies_.empty(); }

    std::vector<std::unique_ptr<Enemy>>&       enemies()       { return enemies_; }
    const std::vector<std::unique_ptr<Enemy>>& enemies() const { return enemies_; }

private:
    std::vector<std::unique_ptr<Enemy>> enemies_;
};
