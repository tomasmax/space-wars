#include "EnemyManager.hpp"
#include "enemies/SimpleEnemy.hpp"
#include "enemies/ShooterEnemy.hpp"
#include "enemies/BossEnemy.hpp"
#include "../core/Constants.hpp"
#include <algorithm>
#include <cstdlib>

namespace {
constexpr float kCullY = VIRTUAL_H + 100.f;  // enemies below this are gone for good
}

void EnemyManager::init(AssetCache& cache, int level, int count) {
    enemies_.clear();

    float spawnY = -300.f;
    for (int i = 0; i < count; ++i) {
        std::unique_ptr<Enemy> e;

        if (i == count - 1) {
            // Last enemy is always the boss
            e = std::make_unique<BossEnemy>();
        } else {
            // Alternate randomly between simple and shooter
            if (std::rand() % 2 == 0)
                e = std::make_unique<SimpleEnemy>();
            else
                e = std::make_unique<ShooterEnemy>();
        }

        e->init(cache, level);

        // Random x, staggered y above the screen
        float x = (float)(std::rand() % (VIRTUAL_W - 64));
        e->pos = {x, spawnY};
        spawnY -= 200.f;

        enemies_.push_back(std::move(e));
    }
}

void EnemyManager::update(float dt) {
    for (auto& e : enemies_) e->update(dt);

    // Remove enemies whose explosion animation has finished, or that left the screen
    enemies_.erase(
        std::remove_if(enemies_.begin(), enemies_.end(),
            [](const std::unique_ptr<Enemy>& e) {
                if (e->exploding) return e->anim.isDone();
                // Cull if gone off the right or bottom edges completely
                return e->pos.y > kCullY;
            }),
        enemies_.end()
    );
}

void EnemyManager::draw() const {
    for (auto& e : enemies_) {
        e->draw();
        // Draw enemy bullets
        if (e->weapons) e->weapons->draw();
    }
}
