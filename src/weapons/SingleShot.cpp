#include "SingleShot.hpp"

void SingleShot::init(AssetCache& cache, int shooter) {
    damage = 1;
    speed  = {250.f, 250.f};

    Animation idle(0.1f, true);
    if (shooter == 1) {
        // Player bullet: fires upward
        idle.addFrame(cache.load("data/Tiroak/Bala.png"));
        direction = {0.f, -1.f};
    } else {
        // Enemy bullet: fires downward
        idle.addFrame(cache.load("data/Tiroak/BalaG.png"));
        direction = {0.f, 1.f};
    }
    anim.add("idle", std::move(idle));
    anim.select("idle");
}
