#pragma once
#include "MovingEntity.hpp"
#include "../weapons/WeaponSystem.hpp"

// A ship: moving entity with hit points and a weapon system.
class Ship : public MovingEntity {
public:
    int hp = 1;

    // Weapons are set up by subclass init()
    WeaponSystem* weapons = nullptr;  // non-owning; subclass owns the WeaponSystem

    void takeDamage(int amount) { hp -= amount; if (hp < 0) hp = 0; }
    bool isDead()          const { return hp <= 0; }

    ~Ship() override = default;
};
