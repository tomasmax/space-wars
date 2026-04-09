#pragma once
#include "Item.hpp"

class WeaponItem : public Item {
public:
    ItemType type() const override { return ItemType::Weapon; }
    void     init(AssetCache& cache) override;
    void     applyTo(Player& player) const override;
};
