#pragma once
#include <vector>
#include <string>
#include "../entity/MovingEntity.hpp"
#include "../core/AssetCache.hpp"
#include "LevelConfig.hpp"

struct StarLayer {
    std::vector<MovingEntity> stars;
    float speed;
};

class Background {
public:
    void init(AssetCache& cache, int level);
    void update(float dt);
    void drawBack()   const;  // small stars (behind everything)
    void drawMid()    const;  // medium stars
    void drawFront()  const;  // large stars (in front)

private:
    Texture2D* bgTex_   = nullptr;
    float      bgScrollY_ = 0.f;  // current Y offset of background image

    StarLayer small_;   // 34 stars, 240 px/s
    StarLayer medium_;  // 16 stars, 290 px/s
    StarLayer large_;   //  8 stars, 325 px/s

    void buildStarLayer(AssetCache& cache, StarLayer& layer,
                        int count, float speed,
                        const std::string& tex1, const std::string& tex2);
    void updateStarLayer(StarLayer& layer, float dt);
    void drawStarLayer(const StarLayer& layer) const;
};
