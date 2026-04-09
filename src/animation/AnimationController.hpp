#pragma once
#include <map>
#include <string>
#include "Animation.hpp"

// Named animation state machine. Maps string names to Animation instances.
// Mirrors the original AnimazioKontrola design.
class AnimationController {
public:
    void add(const std::string& name, Animation anim);
    void select(const std::string& name);   // switch active animation (resets it)

    void       update(float dt);
    Texture2D* currentTexture() const;
    bool       isDone()         const;
    const std::string& current() const { return current_; }

private:
    std::map<std::string, Animation> anims_;
    std::string current_;
};
