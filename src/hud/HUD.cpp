#include "HUD.hpp"
#include "../entity/Player.hpp"
#include "../core/Constants.hpp"
#include <string>

HUD::~HUD() {
    if (font_.texture.id != 0)
        UnloadFont(font_);
    // lifeFrames_ are non-owning; AssetCache handles unload
}

void HUD::init(AssetCache& cache) {
    font_ = LoadFontEx("data/fuentes/Anton-Regular.ttf", 24, nullptr, 0);

    for (int i = 0; i < 4; ++i)
        lifeFrames_[i] = cache.load("data/Bizitza/" + std::to_string(i) + ".png");
}

void HUD::draw(const Player& player, int level) const {
    // Score — top left
    std::string scoreStr = "SCORE: " + std::to_string(player.score);
    DrawTextEx(font_, scoreStr.c_str(), {10.f, 10.f}, 22.f, 1.f, YELLOW);

    // Level — top center
    std::string lvlStr = "LEVEL " + std::to_string(level);
    float lvlW = MeasureTextEx(font_, lvlStr.c_str(), 22.f, 1.f).x;
    DrawTextEx(font_, lvlStr.c_str(), {(VIRTUAL_W - lvlW) / 2.f, 10.f}, 22.f, 1.f, WHITE);

    // Life bar — top right: hp=4→frame3, hp=3→frame2, hp=2→frame1, hp<=1→frame0
    int frameIdx = (player.hp > 0) ? (player.hp - 1) : 0;
    if (frameIdx > 3) frameIdx = 3;
    if (lifeFrames_[frameIdx]) {
        float lifeX = VIRTUAL_W - lifeFrames_[frameIdx]->width - 10.f;
        DrawTextureV(*lifeFrames_[frameIdx], {lifeX, 10.f}, WHITE);
    }

    // Weapon indicator — bottom left
    const char* weaponLabel = (player.weapon == WeaponKind::Double)
        ? "[1] SINGLE  [2] *DOUBLE*"
        : "[1] *SINGLE*  [2] DOUBLE";
    DrawTextEx(font_, weaponLabel, {10.f, VIRTUAL_H - 30.f}, 18.f, 1.f, LIGHTGRAY);
}
