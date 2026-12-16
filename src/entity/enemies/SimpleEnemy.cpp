#include "SimpleEnemy.hpp"

void SimpleEnemy::init(AssetCache& cache, int /*level*/) {
    hp        = 2;
    speed     = {180.f, 180.f};
    direction = {0.f, 1.f};
    weapons   = nullptr;

    {
        Animation a(0.1f, true);
        a.addFrame(cache.load("data/Gaiztoak/Gaiztoa1.png"));
        a.addFrame(cache.load("data/Gaiztoak/Gaiztoa2.png"));
        anim.add("idle", std::move(a));
    }
    addExplosionAnim(cache, false);
    anim.select("idle");
}

void SimpleEnemy::update(float dt) {
    if (exploding) {
        Enemy::update(dt);
        return;
    }
    MovingEntity::update(dt);   // also advances the animation
}
