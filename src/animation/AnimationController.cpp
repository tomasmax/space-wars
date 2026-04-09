#include "AnimationController.hpp"

void AnimationController::add(const std::string& name, Animation anim) {
    anims_.emplace(name, std::move(anim));
    if (current_.empty()) current_ = name;
}

void AnimationController::select(const std::string& name) {
    if (name == current_) return;
    auto it = anims_.find(name);
    if (it == anims_.end()) return;
    current_ = name;
    it->second.reset();
}

void AnimationController::update(float dt) {
    auto it = anims_.find(current_);
    if (it != anims_.end()) it->second.update(dt);
}

Texture2D* AnimationController::currentTexture() const {
    auto it = anims_.find(current_);
    if (it == anims_.end()) return nullptr;
    return it->second.currentTexture();
}

bool AnimationController::isDone() const {
    auto it = anims_.find(current_);
    if (it == anims_.end()) return false;
    return it->second.isDone();
}
