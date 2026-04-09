#pragma once
#include <vector>
#include "raylib.h"

// A single animation strip: a sequence of texture frames played at a fixed rate.
// Holds non-owning pointers into AssetCache.
class Animation {
public:
    Animation() = default;
    Animation(float frameDuration, bool loop)
        : frameDuration_(frameDuration), loop_(loop) {}

    void addFrame(Texture2D* tex) { frames_.push_back(tex); }

    void update(float dt);
    void reset();

    Texture2D* currentTexture() const;
    bool       isDone()         const { return done_; }
    int        frameCount()     const { return static_cast<int>(frames_.size()); }

private:
    std::vector<Texture2D*> frames_;
    float frameDuration_ = 0.1f;
    float accumTime_     = 0.f;
    int   currentFrame_  = 0;
    bool  loop_          = true;
    bool  done_          = false;
};
