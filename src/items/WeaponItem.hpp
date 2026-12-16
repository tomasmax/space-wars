#pragma once
#include "Item.hpp"

class WeaponItem : public Item {
public:
    void init(AssetCache& cache) override;
    void applyTo(Player& player) const override;
};
