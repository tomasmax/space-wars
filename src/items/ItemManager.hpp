#pragma once
#include <vector>
#include <memory>
#include "Item.hpp"

class Player;

class ItemManager {
public:
    // 10% chance to spawn a random item at pos
    void spawnAt(AssetCache& cache, Vec2 pos);

    void update(float dt);
    void draw()   const;
    void checkCollisions(Player& player);

    void clear() { items_.clear(); }

private:
    AssetCache*                     cache_ = nullptr;
    std::vector<std::unique_ptr<Item>> items_;
};
