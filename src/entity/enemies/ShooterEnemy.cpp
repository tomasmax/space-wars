#include "ShooterEnemy.hpp"
#include "../../core/Constants.hpp"

void ShooterEnemy::init(AssetCache& cache, int /*level*/) {
    hp        = 2;
    speed     = {185.f, 160.f};
    direction = {1.f, 1.f};

    weapons_ = WeaponSystem(&cache, kFireRate, 2);  // enemy shooter
    weapons  = &weapons_;

    {
        Animation a(0.1f, true);
        a.addFrame(cache.load("data/Gaiztoak/GTiroarekin1.png"));
        anim.add("idle", std::move(a));
    }
    addExplosionAnim(cache, false);
    anim.select("idle");
}

void ShooterEnemy::update(float dt) {
    if (exploding) {
        Enemy::update(dt);
        return;
    }

    MovingEntity::update(dt);   // also advances the animation

    // Bounce off left/right walls
    int w = spriteW();
    if (pos.x <= 0.f) {
        pos.x        = 0.f;
        direction.x  = 1.f;
    } else if (pos.x >= VIRTUAL_W - w) {
        pos.x        = (float)(VIRTUAL_W - w);
        direction.x  = -1.f;
    }

    // Fire downward from bottom-center of sprite
    float bx = pos.x + w / 2.f - 8.f;
    float by = pos.y + spriteH();
    weapons_.fire(bx, by, dt, 0);  // SingleShot, enemy
    weapons_.update(dt);
}
