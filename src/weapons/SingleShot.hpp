#pragma once
#include "Bullet.hpp"

class SingleShot : public Bullet {
public:
    void init(AssetCache& cache, int shooter) override;
};
