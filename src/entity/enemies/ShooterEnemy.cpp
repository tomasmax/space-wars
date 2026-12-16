#include "ShooterEnemy.hpp"

void ShooterEnemy::init(AssetCache& cache, int /*level*/) {
    hp        = 2;
    speed     = {185.f, 160.f};
    direction = {1.f, 1.f};

    weapons.emplace(cache, kFireRate, Shooter::Enemy);

    {
        Animation a(0.1f, true);
        a.addFrame(cache.load("data/Gaiztoak/GTiroarekin1.png"));
        anim.add("idle", std::move(a));
    }
    addExplosionAnim(cache, false);
    anim.select("idle");
}

void ShooterEnemy::behave(float dt) {
    bounceOffSides();
    shootDown(dt);
}
