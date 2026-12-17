#include "Game.hpp"
#include "Constants.hpp"
#include <algorithm>

namespace {
// Longest step the simulation takes in one frame. Stops a stall (window drag,
// breakpoint, slow first frame) from teleporting enemies or skipping animation.
constexpr float kMaxFrameTime = 1.f / 20.f;
}

Game::Game(int windowW, int windowH, const char* title, int fps) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(windowW, windowH, title);
    // Asset paths are relative to the executable, not to wherever it was
    // launched from (Finder/`open` start apps with cwd = "/").
    ChangeDirectory(GetApplicationDirectory());
    SetTargetFPS(fps);
    InitAudioDevice();
    target_ = LoadRenderTexture(VIRTUAL_W, VIRTUAL_H);
    SetTextureFilter(target_.texture, TEXTURE_FILTER_BILINEAR);
    font_   = LoadFontEx("data/fuentes/Anton-Regular.ttf", 48, nullptr, 0);
}

Game::~Game() {
    // Pop all scenes cleanly
    while (!scenes_.empty()) {
        scenes_.back()->onExit();
        scenes_.pop_back();
    }
    // Textures must be freed while the GL context still exists. Left to the
    // member destructor they would be released after CloseWindow().
    cache.unloadAll();
    UnloadFont(font_);
    UnloadRenderTexture(target_);
    CloseAudioDevice();
    CloseWindow();
}

void Game::run() {
    applyPendingAction();  // apply any scene pushed before run() was called
    while (!WindowShouldClose() && hasScene()) {
        float dt = std::min(GetFrameTime(), kMaxFrameTime);

        // Update top scene
        if (!scenes_.empty())
            scenes_.back()->update(dt);

        // Draw: render into virtual 800x600, then scale to window
        BeginTextureMode(target_);
            ClearBackground(BLACK);
            if (!scenes_.empty())
                scenes_.back()->draw();
        EndTextureMode();

        BeginDrawing();
            ClearBackground(BLACK);
            drawScaled();
        EndDrawing();

        applyPendingAction();
    }
}

void Game::pushScene(std::unique_ptr<IScene> scene) {
    pendingAction_ = PendingAction::Push;
    pendingScene_  = std::move(scene);
}

void Game::popScene() {
    pendingAction_ = PendingAction::Pop;
}

void Game::replaceScene(std::unique_ptr<IScene> scene) {
    pendingAction_ = PendingAction::Replace;
    pendingScene_  = std::move(scene);
}

void Game::applyPendingAction() {
    if (pendingAction_ == PendingAction::None) return;

    switch (pendingAction_) {
    case PendingAction::Push:
        if (!scenes_.empty()) scenes_.back()->onExit();
        scenes_.push_back(std::move(pendingScene_));
        scenes_.back()->onEnter();
        break;

    case PendingAction::Pop:
        if (!scenes_.empty()) {
            scenes_.back()->onExit();
            scenes_.pop_back();
        }
        if (!scenes_.empty()) scenes_.back()->onEnter();
        break;

    case PendingAction::Replace:
        if (!scenes_.empty()) {
            scenes_.back()->onExit();
            scenes_.pop_back();
        }
        scenes_.push_back(std::move(pendingScene_));
        scenes_.back()->onEnter();
        break;

    default: break;
    }

    pendingAction_ = PendingAction::None;
}

void Game::drawScaled() {
    // Scale the virtual 800x600 render texture to fill the window with letterboxing.
    int winW = GetScreenWidth();
    int winH = GetScreenHeight();

    float scaleX = (float)winW / VIRTUAL_W;
    float scaleY = (float)winH / VIRTUAL_H;
    float scale  = (scaleX < scaleY) ? scaleX : scaleY;

    float dstW = VIRTUAL_W * scale;
    float dstH = VIRTUAL_H * scale;
    float offX = (winW - dstW) * 0.5f;
    float offY = (winH - dstH) * 0.5f;

    // Source rect: note Raylib render textures are flipped on Y
    Rectangle src = {0, 0, (float)VIRTUAL_W, -(float)VIRTUAL_H};
    Rectangle dst = {offX, offY, dstW, dstH};
    DrawTexturePro(target_.texture, src, dst, {0, 0}, 0.f, WHITE);
}
