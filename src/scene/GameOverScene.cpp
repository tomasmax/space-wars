#include "GameOverScene.hpp"
#include "MainMenuScene.hpp"
#include "../core/Constants.hpp"
#include <memory>
#include <string>

void GameOverScene::onEnter() {
    font_ = LoadFontEx("data/fuentes/impact.ttf", 48, nullptr, 0);
}

void GameOverScene::onExit() {
    UnloadFont(font_);
}

void GameOverScene::update(float /*dt*/) {
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
        game_.replaceScene(std::make_unique<MainMenuScene>(game_));
}

void GameOverScene::draw() {
    const char* title = "GAME OVER";
    float tw = MeasureTextEx(font_, title, 56.f, 2.f).x;
    DrawTextEx(font_, title,
               {(VIRTUAL_W - tw) / 2.f, VIRTUAL_H / 2.f - 80.f},
               56.f, 2.f, RED);

    std::string scoreStr = "Final Score: " + std::to_string(score_);
    float sw = MeasureTextEx(font_, scoreStr.c_str(), 28.f, 1.f).x;
    DrawTextEx(font_, scoreStr.c_str(),
               {(VIRTUAL_W - sw) / 2.f, VIRTUAL_H / 2.f},
               28.f, 1.f, YELLOW);

    const char* prompt = "Press ENTER to return to menu";
    float pw = MeasureTextEx(font_, prompt, 20.f, 1.f).x;
    DrawTextEx(font_, prompt,
               {(VIRTUAL_W - pw) / 2.f, VIRTUAL_H / 2.f + 60.f},
               20.f, 1.f, WHITE);
}
