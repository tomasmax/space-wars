#pragma once
#include "IScene.hpp"
#include "../core/Game.hpp"
#include "../entity/Player.hpp"
#include "../entity/EnemyManager.hpp"
#include "../world/Background.hpp"
#include "../hud/HUD.hpp"
#include "../items/ItemManager.hpp"
#include "../save/SaveData.hpp"
#include "raylib.h"

class GameScene : public IScene {
public:
    explicit GameScene(Game& game);

    void onEnter() override;
    void onExit()  override;
    void update(float dt) override;
    void draw()           override;

private:
    Game&        game_;
    Player       player_;
    EnemyManager enemies_;
    Background   bg_;
    HUD          hud_;
    ItemManager  items_;
    Music        music_  = {};
    bool         musicOk_ = false;

    int   level_       = 1;
    bool  gameOver_    = false;
    bool  won_         = false;

    void initLevel(int level);
    void resolveCollisions();
    void handleSaveLoad();
    void applyLoadedState(const SaveData& data);
    SaveData buildSaveData() const;
};
