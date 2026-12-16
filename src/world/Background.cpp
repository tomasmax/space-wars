#include "Background.hpp"
#include "LevelConfig.hpp"
#include "../core/Constants.hpp"
#include <algorithm>
#include <cstdlib>

namespace {
// Speed of the background's entry scroll in px/s. Matches the previous
// 0.3 px per frame at 60 fps, but no longer depends on the frame rate.
constexpr float kEntryScrollSpeed = 18.f;
}

void Background::init(AssetCache& cache, int level) {
    auto cfg = getLevelConfig(level);
    bgTex_    = cache.load(cfg.bgPath);
    bgScrollY_ = (float)-bgTex_->height;

    buildStarLayer(cache, small_,   34, 240.f,
                   "data/Izarrak/izarTxikia1.PNG", "data/Izarrak/izarTxikia2.PNG");
    buildStarLayer(cache, medium_,  16, 290.f,
                   "data/Izarrak/izarErtaina1.PNG", "data/Izarrak/izarErtaina2.PNG");
    buildStarLayer(cache, large_,    8, 325.f,
                   "data/Izarrak/izarHandia1.PNG", "data/Izarrak/izarHandia2.PNG");
}

void Background::buildStarLayer(AssetCache& cache, StarLayer& layer,
                                 int count, float speed,
                                 const std::string& tex1, const std::string& tex2) {
    layer.speed = speed;
    layer.stars.resize(count);

    Texture2D* t1 = cache.load(tex1);
    Texture2D* t2 = cache.load(tex2);

    for (auto& star : layer.stars) {
        // Alternate 2-frame animation
        Animation a(0.2f, true);
        a.addFrame(t1);
        a.addFrame(t2);
        star.anim.add("idle", std::move(a));
        star.anim.select("idle");

        star.direction = {0.f, 1.f};
        star.speed     = {speed, speed};
        star.pos.x     = (float)(std::rand() % VIRTUAL_W);
        star.pos.y     = (float)(std::rand() % VIRTUAL_H);
    }
}

void Background::update(float dt) {
    // Scroll background image from top to bottom (slow dramatic entrance)
    if (bgScrollY_ < 0.f)
        bgScrollY_ = std::min(0.f, bgScrollY_ + kEntryScrollSpeed * dt);

    updateStarLayer(small_,  dt);
    updateStarLayer(medium_, dt);
    updateStarLayer(large_,  dt);
}

void Background::updateStarLayer(StarLayer& layer, float dt) {
    for (auto& star : layer.stars) {
        star.update(dt);
        // Wrap when star exits bottom
        if (star.pos.y > VIRTUAL_H) {
            star.pos.y = 0.f;
            star.pos.x = (float)(std::rand() % VIRTUAL_W);
        }
    }
}

void Background::drawBack() const {
    if (bgTex_ && bgTex_->id != 0)
        DrawTextureV(*bgTex_, {0.f, bgScrollY_}, WHITE);
    drawStarLayer(small_);
}

void Background::drawMid() const {
    drawStarLayer(medium_);
}

void Background::drawFront() const {
    drawStarLayer(large_);
}

void Background::drawStarLayer(const StarLayer& layer) const {
    for (auto& star : layer.stars) star.draw();
}
