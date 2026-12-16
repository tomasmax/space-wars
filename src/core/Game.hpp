#pragma once
#include <memory>
#include <vector>
#include "raylib.h"
#include "AssetCache.hpp"
#include "../scene/IScene.hpp"

// Central game coordinator.
// Owns the window, virtual render target, shared resources and scene stack.
// Scenes call pushScene/popScene/replaceScene to request transitions;
// transitions are applied between frames to avoid invalidating the current scene.
class Game {
public:
    AssetCache cache;

    explicit Game(int windowW, int windowH, const char* title, int fps = 60);
    ~Game();

    void run();

    // Scene management — safe to call from inside IScene::update()
    void pushScene(std::unique_ptr<IScene> scene);
    void popScene();
    void replaceScene(std::unique_ptr<IScene> scene);

    bool hasScene() const { return !scenes_.empty(); }

    // Font shared by the menu and result screens.
    const Font& font() const { return font_; }

private:
    RenderTexture2D target_;   // virtual 800x600 render surface
    Font            font_ = {};

    std::vector<std::unique_ptr<IScene>> scenes_;  // back = top of stack

    enum class PendingAction { None, Push, Pop, Replace };
    PendingAction            pendingAction_ = PendingAction::None;
    std::unique_ptr<IScene>  pendingScene_;

    void applyPendingAction();
    void drawScaled();  // blit target_ to actual window with letterbox
};
