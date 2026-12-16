#pragma once
#include "IScene.hpp"
#include "../core/Game.hpp"
#include "raylib.h"

class MainMenuScene : public IScene {
public:
    explicit MainMenuScene(Game& game) : game_(game) {}

    void update(float dt) override;
    void draw()           override;

private:
    Game& game_;
};
