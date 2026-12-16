#include "ItemManager.hpp"
#include "LifeItem.hpp"
#include "WeaponItem.hpp"
#include "../entity/Player.hpp"
#include <algorithm>
#include <cstdlib>

void ItemManager::spawnAt(AssetCache& cache, Vec2 pos) {
    cache_ = &cache;
    if (std::rand() % 10 != 0) return;  // 10% chance

    std::unique_ptr<Item> item;
    if (std::rand() % 2 == 0)
        item = std::make_unique<LifeItem>();
    else
        item = std::make_unique<WeaponItem>();

    item->init(cache);
    item->pos = pos;
    items_.push_back(std::move(item));
}

void ItemManager::update(float dt) {
    for (auto& item : items_) item->update(dt);
}

void ItemManager::draw() const {
    for (auto& item : items_) item->draw();
}

void ItemManager::checkCollisions(Player& player) {
    items_.erase(
        std::remove_if(items_.begin(), items_.end(),
            [&player](const std::unique_ptr<Item>& item) {
                if (item->collidesWith(player)) {
                    item->applyTo(player);
                    return true;
                }
                return false;
            }),
        items_.end()
    );
}
