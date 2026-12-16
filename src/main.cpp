#include "core/Constants.hpp"
#include "core/Game.hpp"
#include "scene/MainMenuScene.hpp"
#include <cstdlib>
#include <ctime>
#include <memory>

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Game game(VIRTUAL_W, VIRTUAL_H, "Space Wars", 60);
    game.pushScene(std::make_unique<MainMenuScene>(game));
    game.run();

    return 0;
}
