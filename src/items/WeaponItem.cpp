#include "WeaponItem.hpp"
#include "../entity/Player.hpp"

void WeaponItem::init(AssetCache& cache) {
    speed     = {120.f, 120.f};
    direction = {1.f, 1.f};

    Animation a(0.2f, true);
    a.addFrame(cache.load("data/Itemak/Iarma.png"));
    anim.add("idle", std::move(a));
    anim.select("idle");
}

void WeaponItem::applyTo(Player& player) const {
    player.weaponMode = 1;  // upgrade to double shot
}
