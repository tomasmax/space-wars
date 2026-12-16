#pragma once
#include <vector>
#include "raylib.h"
#include "../core/AssetCache.hpp"
#include "../math/Vec2.hpp"

// Level backdrop image and three parallax layers of twinkling stars.
class Background {
public:
    void init(AssetCache& cache, int level);
    void update(float dt);
    void drawBack()  const;  // backdrop image and the smallest stars
    void drawMid()   const;  // medium stars
    void drawFront() const;  // largest stars, drawn over the ships

private:
    // Stars in one layer share a speed and a two-frame twinkle. They are
    // created together, so one shared timeline is enough.
    struct StarLayer {
        float             speed     = 0.f;             // px/s, straight down
        Texture2D*        frames[2] = {nullptr, nullptr};
        std::vector<Vec2> stars;
    };

    Texture2D* bgTex_      = nullptr;
    float      bgScrollY_  = 0.f;   // vertical offset of the backdrop image
    float      twinkle_    = 0.f;   // seconds since init, drives the star frame

    StarLayer small_;   // 34 stars, 240 px/s
    StarLayer medium_;  // 16 stars, 290 px/s
    StarLayer large_;   //  8 stars, 325 px/s

    static void buildLayer(AssetCache& cache, StarLayer& layer, int count, float speed,
                           const char* frame1, const char* frame2);
    static void updateLayer(StarLayer& layer, float dt);
    void        drawLayer(const StarLayer& layer) const;
};
