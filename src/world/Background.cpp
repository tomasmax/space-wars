#include "Background.hpp"
#include "../core/Constants.hpp"
#include <algorithm>
#include <cstdlib>
#include <string>

namespace {
// Entry scroll of the backdrop in px/s. Matches the old 0.3 px per frame at 60 fps.
constexpr float kEntryScrollSpeed = 18.f;
constexpr float kTwinkleTime      = 0.2f;  // seconds per star frame

std::string backdropPath(int level) {
    const int l = std::clamp(level, 1, LAST_LEVEL);
    return "data/Fondoak/Fondo" + std::to_string(l) + ".png";
}
}  // namespace

void Background::init(AssetCache& cache, int level) {
    bgTex_     = cache.load(backdropPath(level));
    bgScrollY_ = -(float)bgTex_->height;
    twinkle_   = 0.f;

    buildLayer(cache, small_,  34, 240.f,
               "data/Izarrak/izarTxikia1.png", "data/Izarrak/izarTxikia2.png");
    buildLayer(cache, medium_, 16, 290.f,
               "data/Izarrak/izarErtaina1.png", "data/Izarrak/izarErtaina2.png");
    buildLayer(cache, large_,   8, 325.f,
               "data/Izarrak/izarHandia1.png", "data/Izarrak/izarHandia2.png");
}

void Background::buildLayer(AssetCache& cache, StarLayer& layer, int count, float speed,
                            const char* frame1, const char* frame2) {
    layer.speed     = speed;
    layer.frames[0] = cache.load(frame1);
    layer.frames[1] = cache.load(frame2);
    layer.stars.clear();
    for (int i = 0; i < count; ++i) {
        const float x = (float)(std::rand() % VIRTUAL_W);
        const float y = (float)(std::rand() % VIRTUAL_H);
        layer.stars.push_back({x, y});
    }
}

void Background::update(float dt) {
    // Scroll the backdrop from top to bottom (slow, dramatic entrance)
    if (bgScrollY_ < 0.f)
        bgScrollY_ = std::min(0.f, bgScrollY_ + kEntryScrollSpeed * dt);

    twinkle_ += dt;
    updateLayer(small_,  dt);
    updateLayer(medium_, dt);
    updateLayer(large_,  dt);
}

void Background::updateLayer(StarLayer& layer, float dt) {
    for (auto& s : layer.stars) {
        s.y += layer.speed * dt;
        // Wrap to the top with a new column when a star leaves the bottom
        if (s.y > VIRTUAL_H) {
            s.y = 0.f;
            s.x = (float)(std::rand() % VIRTUAL_W);
        }
    }
}

void Background::drawBack() const {
    if (bgTex_ && bgTex_->id != 0)
        DrawTextureV(*bgTex_, {0.f, bgScrollY_}, WHITE);
    drawLayer(small_);
}

void Background::drawMid() const {
    drawLayer(medium_);
}

void Background::drawFront() const {
    drawLayer(large_);
}

void Background::drawLayer(const StarLayer& layer) const {
    const int frame = static_cast<int>(twinkle_ / kTwinkleTime) % 2;
    const Texture2D& tex = *layer.frames[frame];
    for (const auto& s : layer.stars)
        DrawTextureV(tex, {s.x, s.y}, WHITE);
}
