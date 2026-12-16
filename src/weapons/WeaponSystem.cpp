#include "WeaponSystem.hpp"
#include "../core/Constants.hpp"
#include <algorithm>

namespace {
constexpr float kBulletSpeed = 250.f;
}

WeaponSystem::WeaponSystem(AssetCache& cache, float fireRate, Shooter shooter)
    : fireRate_(fireRate),
      vy_(shooter == Shooter::Player ? -kBulletSpeed : kBulletSpeed),
      singleTex_(cache.load(shooter == Shooter::Player ? "data/Tiroak/Bala.png"
                                                       : "data/Tiroak/BalaG.png")),
      doubleTex_(cache.load("data/Tiroak/BalaBikoitza.png")) {}

void WeaponSystem::fire(Vec2 muzzle, float dt, WeaponKind kind) {
    accumTime_ += dt;
    if (accumTime_ < fireRate_) return;
    accumTime_ = 0.f;

    const bool dbl = kind == WeaponKind::Double;
    Bullet b;
    b.tex    = dbl ? doubleTex_ : singleTex_;
    b.damage = dbl ? 2 : 1;
    b.vel    = {0.f, vy_};
    b.pos    = {muzzle.x - b.tex->width / 2.f, muzzle.y};
    bullets_.push_back(b);
}

void WeaponSystem::update(float dt) {
    for (auto& b : bullets_) b.pos += b.vel * dt;

    // Drop bullets that hit something or left the screen.
    bullets_.erase(
        std::remove_if(bullets_.begin(), bullets_.end(), [](const Bullet& b) {
            return b.collided
                || b.pos.y < -b.bounds().height
                || b.pos.y > VIRTUAL_H;
        }),
        bullets_.end());
}

void WeaponSystem::draw() const {
    for (const auto& b : bullets_) DrawTextureV(*b.tex, {b.pos.x, b.pos.y}, WHITE);
}
