#include "BossEnemy.hpp"
#include "../../core/Constants.hpp"

void BossEnemy::init(AssetCache& cache, int level) {
    hp         = 100;
    speed      = {150.f, 150.f};
    direction  = {0.f, 1.f};   // initially moves down
    descended_ = false;

    weapons_ = WeaponSystem(&cache, kFireRate, 2);
    weapons  = &weapons_;

    // Boss sprite depends on level (1, 2, or 3)
    int lvl = (level < 1) ? 1 : (level > 3 ? 3 : level);
    {
        Animation a(0.1f, true);
        a.addFrame(cache.load("data/Gaiztoak/Finala" + std::to_string(lvl) + ".png"));
        anim.add("idle", std::move(a));
    }
    addExplosionAnim(cache, true);   // large explosion for boss
    anim.select("idle");
}

void BossEnemy::update(float dt) {
    if (exploding) {
        Enemy::update(dt);
        return;
    }

    if (!descended_) {
        // Descend until reaching patrol row
        MovingEntity::update(dt);   // also advances the animation
        if (pos.y >= kPatrolY) {
            pos.y      = kPatrolY;
            direction  = {1.f, 0.f};   // start horizontal patrol
            descended_ = true;
        }
        return;
    }

    // Horizontal patrol
    MovingEntity::update(dt);   // also advances the animation

    int w = spriteW();
    if (pos.x <= 0.f) {
        pos.x       = 0.f;
        direction.x = 1.f;
    } else if (pos.x >= VIRTUAL_W - w) {
        pos.x       = (float)(VIRTUAL_W - w);
        direction.x = -1.f;
    }

    // Fire from center-bottom
    float bx = pos.x + w / 2.f - 8.f;
    float by = pos.y + spriteH();
    weapons_.fire(bx, by, dt, 0);
    weapons_.update(dt);
}
