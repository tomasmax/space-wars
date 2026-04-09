#pragma once
#include "raylib.h"
#include "../core/AssetCache.hpp"

class Player;

class HUD {
public:
    void init(AssetCache& cache);
    void draw(const Player& player, int level) const;

    ~HUD();

private:
    Font       font_         = {};
    Texture2D* lifeFrames_[4] = {};  // non-owning ptrs into AssetCache
};
