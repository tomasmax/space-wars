#pragma once
#include "IScene.hpp"
#include "../core/Game.hpp"
#include "raylib.h"

// Result screen shown when a run ends, either by losing or by winning.
class EndScene : public IScene {
public:
    EndScene(Game& game, const char* title, Color titleColor, int score)
        : game_(game), title_(title), titleColor_(titleColor), score_(score) {}

    void update(float dt) override;
    void draw()           override;

private:
    Game&       game_;
    const char* title_;
    Color       titleColor_;
    int         score_;
};
