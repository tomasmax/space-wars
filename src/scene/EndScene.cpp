#include "EndScene.hpp"
#include "MainMenuScene.hpp"
#include "../core/Constants.hpp"
#include <memory>
#include <string>

void EndScene::update(float /*dt*/) {
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
        game_.replaceScene(std::make_unique<MainMenuScene>(game_));
}

void EndScene::draw() {
    const Font& font = game_.font();

    float tw = MeasureTextEx(font, title_, 56.f, 2.f).x;
    DrawTextEx(font, title_,
               {(VIRTUAL_W - tw) / 2.f, VIRTUAL_H / 2.f - 80.f},
               56.f, 2.f, titleColor_);

    std::string scoreStr = "Final Score: " + std::to_string(score_);
    float sw = MeasureTextEx(font, scoreStr.c_str(), 28.f, 1.f).x;
    DrawTextEx(font, scoreStr.c_str(),
               {(VIRTUAL_W - sw) / 2.f, VIRTUAL_H / 2.f},
               28.f, 1.f, YELLOW);

    const char* prompt = "Press ENTER to return to menu";
    float pw = MeasureTextEx(font, prompt, 20.f, 1.f).x;
    DrawTextEx(font, prompt,
               {(VIRTUAL_W - pw) / 2.f, VIRTUAL_H / 2.f + 60.f},
               20.f, 1.f, WHITE);
}
