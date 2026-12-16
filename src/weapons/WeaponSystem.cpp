#include "WeaponSystem.hpp"
#include <algorithm>
#include "SingleShot.hpp"
#include "DoubleShot.hpp"

void WeaponSystem::fire(float x, float y, float dt, int weaponType) {
    accumTime_ += dt;
    if (accumTime_ < fireRate_) return;
    accumTime_ = 0.f;

    std::unique_ptr<Bullet> b;
    if (weaponType == 1)
        b = std::make_unique<DoubleShot>();
    else
        b = std::make_unique<SingleShot>();

    b->init(*cache_, shooter_);
    b->pos = {x, y};
    bullets_.push_back(std::move(b));
}

void WeaponSystem::update(float dt) {
    for (auto& b : bullets_) b->update(dt);

    // Remove bullets that are off-screen or have collided
    auto& v = bullets_;
    v.erase(
        std::remove_if(v.begin(), v.end(), [](const std::unique_ptr<Bullet>& b) {
            return b->collided
                || b->pos.y < -(b->spriteH())
                || b->pos.y > VIRTUAL_H;
        }),
        v.end()
    );
}

void WeaponSystem::draw() const {
    for (auto& b : bullets_) b->draw();
}
