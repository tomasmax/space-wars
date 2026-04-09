#include "MainMenuScene.hpp"
#include "GameScene.hpp"
#include "../core/Constants.hpp"
#include <memory>

void MainMenuScene::onEnter() {
    font_ = LoadFontEx("data/fuentes/impact.ttf", 48, nullptr, 0);
}

void MainMenuScene::onExit() {
    UnloadFont(font_);
}

void MainMenuScene::update(float /*dt*/) {
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
        game_.replaceScene(std::make_unique<GameScene>(game_));
}

void MainMenuScene::draw() {
    // Title
    const char* title = "SPACE WARS";
    float titleSize = 56.f;
    float tw = MeasureTextEx(font_, title, titleSize, 2.f).x;
    DrawTextEx(font_, title,
               {(VIRTUAL_W - tw) / 2.f, VIRTUAL_H / 2.f - 80.f},
               titleSize, 2.f, YELLOW);

    // Subtitle
    const char* sub = "Press ENTER or SPACE to play";
    float sw = MeasureTextEx(font_, sub, 24.f, 1.f).x;
    DrawTextEx(font_, sub,
               {(VIRTUAL_W - sw) / 2.f, VIRTUAL_H / 2.f},
               24.f, 1.f, WHITE);

    // Controls hint
    const char* ctrl = "Arrow keys: move   SPACE: fire   1/2: weapon   F5: save   F6: load";
    float cw = MeasureTextEx(font_, ctrl, 16.f, 1.f).x;
    DrawTextEx(font_, ctrl,
               {(VIRTUAL_W - cw) / 2.f, VIRTUAL_H - 60.f},
               16.f, 1.f, LIGHTGRAY);
}
