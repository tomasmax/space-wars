#pragma once

// Abstract base for all game scenes (menu, gameplay, game-over, win).
class IScene {
public:
    virtual ~IScene() = default;
    virtual void onEnter() {}
    virtual void onExit()  {}
    virtual void update(float dt) = 0;
    virtual void draw()           = 0;
};
