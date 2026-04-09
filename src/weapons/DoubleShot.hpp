#pragma once
#include "Bullet.hpp"

class DoubleShot : public Bullet {
public:
    void init(AssetCache& cache, int shooter) override;
};
