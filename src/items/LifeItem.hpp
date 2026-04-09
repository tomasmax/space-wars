#pragma once
#include "Item.hpp"

class LifeItem : public Item {
public:
    ItemType type() const override { return ItemType::Life; }
    void     init(AssetCache& cache) override;
    void     applyTo(Player& player) const override;
};
