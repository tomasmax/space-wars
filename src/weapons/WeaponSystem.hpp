#pragma once
#include <vector>
#include <memory>
#include "Bullet.hpp"
#include "../core/AssetCache.hpp"
#include "../core/Constants.hpp"

// Manages a collection of bullets and fire-rate timing.
// Shooter type (1=player, 2=enemy) determines bullet direction.
class WeaponSystem {
public:
    WeaponSystem() : cache_(nullptr), fireRate_(0.2f), shooter_(1) {}
    WeaponSystem(AssetCache* cache, float fireRate, int shooter)
        : cache_(cache), fireRate_(fireRate), shooter_(shooter) {}

    // weaponType: 0 = SingleShot, 1 = DoubleShot
    void fire(float x, float y, float dt, int weaponType = 0);

    void update(float dt);
    void draw()  const;

    std::vector<std::unique_ptr<Bullet>>& bullets() { return bullets_; }

private:
    AssetCache*                      cache_;
    float                            fireRate_;
    int                              shooter_;
    float                            accumTime_ = 0.f;
    std::vector<std::unique_ptr<Bullet>> bullets_;
};
