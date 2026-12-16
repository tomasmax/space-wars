#include "BossEnemy.hpp"
#include "../../core/Constants.hpp"

void BossEnemy::init(AssetCache& cache, int level) {
    hp         = 100;
    speed      = {150.f, 150.f};
    direction  = {0.f, 1.f};   // initially moves down
    descended_ = false;

    weapons.emplace(cache, kFireRate, Shooter::Enemy);

    // Boss sprite depends on level (1, 2, or 3)
    int lvl = (level < 1) ? 1 : (level > LAST_LEVEL ? LAST_LEVEL : level);
    {
        Animation a(0.1f, true);
        a.addFrame(cache.load("data/Gaiztoak/Finala" + std::to_string(lvl) + ".png"));
        anim.add("idle", std::move(a));
    }
    addExplosionAnim(cache, true);   // large explosion for boss
    anim.select("idle");
}

void BossEnemy::behave(float dt) {
    if (!descended_) {
        // Descend until reaching the patrol row, then start patrolling.
        if (pos.y >= kPatrolY) {
            pos.y      = kPatrolY;
            direction  = {1.f, 0.f};
            descended_ = true;
        }
        return;
    }
    bounceOffSides();
    shootDown(dt);
}
