#include "Enemy.hpp"
#include "../../core/Constants.hpp"

namespace {
constexpr float kCorpseDrift = 100.f;  // px/s a wreck falls while exploding
}

void Enemy::update(float dt) {
    if (exploding) {
        anim.update(dt);
        pos.y += kCorpseDrift * dt;
        return;
    }
    MovingEntity::update(dt);  // moves and advances the animation, once
    behave(dt);
    if (weapons) weapons->update(dt);
}

void Enemy::triggerExplosion() {
    exploding = true;
    anim.select("explode");
}

void Enemy::addExplosionAnim(AssetCache& cache, bool large) {
    Animation a(0.07f, false);
    const char* prefix = large ? "data/Leherketak/LHandia" : "data/Leherketak/Explosion";
    for (int i = 1; i <= 12; ++i)
        a.addFrame(cache.load(prefix + std::to_string(i) + ".png"));
    anim.add("explode", std::move(a));
}

void Enemy::bounceOffSides() {
    const float w = (float)spriteW();
    if (pos.x <= 0.f) {
        pos.x       = 0.f;
        direction.x = 1.f;
    } else if (pos.x >= VIRTUAL_W - w) {
        pos.x       = VIRTUAL_W - w;
        direction.x = -1.f;
    }
}

void Enemy::shootDown(float dt) {
    if (!weapons) return;
    weapons->fire({pos.x + spriteW() / 2.f, pos.y + spriteH()}, dt);
}
