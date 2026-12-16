#include "MainMenuScene.hpp"
#include "GameScene.hpp"
#include "../core/Constants.hpp"
#include <memory>

void MainMenuScene::update(float /*dt*/) {
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
        game_.replaceScene(std::make_unique<GameScene>(game_));
}

void MainMenuScene::draw() {
    const Font& font = game_.font();

    // Title
    const char* title = "SPACE WARS";
    float tw = MeasureTextEx(font, title, 56.f, 2.f).x;
    DrawTextEx(font, title,
               {(VIRTUAL_W - tw) / 2.f, VIRTUAL_H / 2.f - 80.f},
               56.f, 2.f, YELLOW);

    // Subtitle
    const char* sub = "Press ENTER or SPACE to play";
    float sw = MeasureTextEx(font, sub, 24.f, 1.f).x;
    DrawTextEx(font, sub,
               {(VIRTUAL_W - sw) / 2.f, VIRTUAL_H / 2.f},
               24.f, 1.f, WHITE);

    // Controls hint
    const char* ctrl = "Arrow keys: move   SPACE: fire   1/2: weapon   F5: save   F6: load";
    float cw = MeasureTextEx(font, ctrl, 16.f, 1.f).x;
    DrawTextEx(font, ctrl,
               {(VIRTUAL_W - cw) / 2.f, VIRTUAL_H - 60.f},
               16.f, 1.f, LIGHTGRAY);
}
