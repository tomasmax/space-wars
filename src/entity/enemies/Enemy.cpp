#include "Enemy.hpp"

void Enemy::update(float dt) {
    if (exploding) {
        anim.update(dt);
        // Drift the corpse downward while explosion plays
        pos.y += 100.f * dt;
        return;
    }
    // Subclasses call MovingEntity::update via their own override
    MovingEntity::update(dt);
    if (weapons) weapons->update(dt);
}

void Enemy::addExplosionAnim(AssetCache& cache, bool large) {
    Animation a(0.07f, false);
    if (large) {
        for (int i = 1; i <= 12; ++i)
            a.addFrame(cache.load("data/Leherketak/LHandia" + std::to_string(i) + ".png"));
        anim.add("explode", std::move(a));
    } else {
        for (int i = 1; i <= 12; ++i)
            a.addFrame(cache.load("data/Leherketak/Explosion" + std::to_string(i) + ".png"));
        anim.add("explode", std::move(a));
    }
}

void Enemy::triggerExplosion() {
    exploding = true;
    anim.select("explode");
}
