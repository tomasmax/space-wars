#pragma once
#include "Ship.hpp"
#include "../core/AssetCache.hpp"
#include "../core/Constants.hpp"

class Player : public Ship {
public:
    int   score      = 0;
    float iframes    = 0.f;   // invincibility seconds remaining
    int   weaponMode = 0;     // 0 = SingleShot, 1 = DoubleShot
    bool  dead       = false; // death explosion playing

    void init(AssetCache& cache);
    void update(float dt) override;

    bool isInvincible() const { return iframes > 0.f; }

private:
    WeaponSystem weapons_;

    void handleInput(float dt);
    void clampToBounds();
};
