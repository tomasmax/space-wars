#include "DoubleShot.hpp"

void DoubleShot::init(AssetCache& cache, int shooter) {
    damage = 2;
    speed  = {250.f, 250.f};

    Animation idle(0.1f, true);
    idle.addFrame(cache.load("data/Tiroak/BalaBikoitza.png"));

    direction = (shooter == 1) ? Vec2{0.f, -1.f} : Vec2{0.f, 1.f};
    anim.add("idle", std::move(idle));
    anim.select("idle");
}
