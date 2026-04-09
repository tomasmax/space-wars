#pragma once
#include "IScene.hpp"
#include "../core/Game.hpp"
#include "raylib.h"

class WinScene : public IScene {
public:
    WinScene(Game& game, int finalScore)
        : game_(game), score_(finalScore) {}

    void onEnter() override;
    void onExit()  override;
    void update(float dt) override;
    void draw()           override;

private:
    Game& game_;
    int   score_;
    Font  font_ = {};
};
