#include "LifeItem.hpp"
#include "../entity/Player.hpp"

void LifeItem::init(AssetCache& cache) {
    speed     = {120.f, 120.f};
    direction = {1.f, 1.f};

    Animation a(0.2f, true);
    a.addFrame(cache.load("data/Itemak/Ibizitza.png"));
    anim.add("idle", std::move(a));
    anim.select("idle");
}

void LifeItem::applyTo(Player& player) const {
    if (player.hp < PLAYER_MAX_HP) player.hp++;
}
