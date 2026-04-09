#include "core/Game.hpp"
#include "scene/MainMenuScene.hpp"
#include <memory>

int main() {
    Game game(800, 600, "Space Wars", 60);
    game.pushScene(std::make_unique<MainMenuScene>(game));

    // Apply the pending push before the run loop starts
    // (normally applied between frames, but we need it before the first frame)
    game.run();

    return 0;
}
