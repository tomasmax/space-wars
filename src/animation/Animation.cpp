#include "Animation.hpp"

void Animation::update(float dt) {
    if (done_ || frames_.empty()) return;

    accumTime_ += dt;
    while (accumTime_ >= frameDuration_) {
        accumTime_ -= frameDuration_;
        currentFrame_++;
        if (currentFrame_ >= static_cast<int>(frames_.size())) {
            if (loop_) {
                currentFrame_ = 0;
            } else {
                currentFrame_ = static_cast<int>(frames_.size()) - 1;
                done_ = true;
                break;
            }
        }
    }
}

void Animation::reset() {
    currentFrame_ = 0;
    accumTime_    = 0.f;
    done_         = false;
}

Texture2D* Animation::currentTexture() const {
    if (frames_.empty()) return nullptr;
    return frames_[currentFrame_];
}
