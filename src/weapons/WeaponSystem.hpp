#pragma once
#include <vector>
#include "Bullet.hpp"
#include "../core/AssetCache.hpp"
#include "../math/Vec2.hpp"

enum class WeaponKind { Single = 0, Double = 1 };  // Double: 2 damage, wider shot
enum class Shooter { Player, Enemy };              // Player fires up, enemies fire down

// Fires and advances the bullets of one ship, rate-limited by fireRate.
class WeaponSystem {
public:
    WeaponSystem(AssetCache& cache, float fireRate, Shooter shooter);

    // muzzle is where the shot leaves the ship; the bullet is centred on its x.
    void fire(Vec2 muzzle, float dt, WeaponKind kind = WeaponKind::Single);

    void update(float dt);
    void draw() const;

    std::vector<Bullet>& bullets() { return bullets_; }

private:
    float               fireRate_;
    float               accumTime_ = 0.f;
    float               vy_;         // bullet speed along y (negative for the player)
    Texture2D*          singleTex_;
    Texture2D*          doubleTex_;
    std::vector<Bullet> bullets_;
};
