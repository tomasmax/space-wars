#pragma once
#include <optional>
#include "MovingEntity.hpp"
#include "../weapons/WeaponSystem.hpp"

// A ship: moving entity with hit points and an optional weapon system.
class Ship : public MovingEntity {
public:
    int hp = 1;

    // Emplaced by the subclass's init() for ships that shoot.
    std::optional<WeaponSystem> weapons;

    void takeDamage(int amount) { hp -= amount; if (hp < 0) hp = 0; }
    bool isDead()          const { return hp <= 0; }

    ~Ship() override = default;
};
