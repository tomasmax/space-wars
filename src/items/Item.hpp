#pragma once
#include "../entity/MovingEntity.hpp"
#include "../core/AssetCache.hpp"
#include "../core/Constants.hpp"

class Player;

class Item : public MovingEntity {
public:
    virtual void init(AssetCache& cache)       = 0;
    virtual void applyTo(Player& player) const = 0;

    void update(float dt) override;  // bounces off all walls

    ~Item() override = default;
};
