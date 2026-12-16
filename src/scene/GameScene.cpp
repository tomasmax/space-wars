#include "GameScene.hpp"
#include "EndScene.hpp"
#include "../entity/enemies/SimpleEnemy.hpp"
#include "../entity/enemies/ShooterEnemy.hpp"
#include "../entity/enemies/BossEnemy.hpp"
#include <cstdlib>
#include <ctime>

GameScene::GameScene(Game& game) : game_(game) {}

void GameScene::onEnter() {
    std::srand((unsigned)std::time(nullptr));

    level_ = 1;

    hud_.init(game_.cache);
    initLevel(level_);

    // Background music
    music_  = LoadMusicStream("data/musica.mid");
    musicOk_ = (music_.ctxData != nullptr);
    if (musicOk_) {
        SetMusicVolume(music_, 0.6f);
        PlayMusicStream(music_);
    }
}

void GameScene::onExit() {
    if (musicOk_) {
        StopMusicStream(music_);
        UnloadMusicStream(music_);
        musicOk_ = false;
    }
}

void GameScene::initLevel(int level) {
    items_.clear();
    player_.init(game_.cache);
    enemies_.init(game_.cache, level);
    bg_.init(game_.cache, level);
}

void GameScene::update(float dt) {
    if (musicOk_) UpdateMusicStream(music_);

    handleSaveLoad();

    // Player.dead is the only game-over state. Loading a save re-inits the
    // player, which clears it, so a save made or loaded mid-explosion cannot
    // leave the scene waiting on an animation that never ends.
    if (player_.dead) {
        // Let the death explosion play out, then show the result.
        player_.update(dt);
        if (player_.anim.isDone())
            game_.replaceScene(std::make_unique<EndScene>(game_, "GAME OVER", RED, player_.score));
        return;
    }

    bg_.update(dt);
    player_.update(dt);
    enemies_.update(dt);
    items_.update(dt);
    items_.checkCollisions(player_);
    resolveCollisions();

    if (player_.hp <= 0) {
        player_.dead = true;
        player_.anim.select("explode");
        return;
    }

    // Level progression
    if (enemies_.isEmpty()) {
        level_++;
        if (level_ > 3) {
            game_.replaceScene(std::make_unique<EndScene>(game_, "YOU WIN!", GREEN, player_.score));
            return;
        }
        items_.clear();
        enemies_.init(game_.cache, level_);
        bg_.init(game_.cache, level_);
    }
}

void GameScene::resolveCollisions() {
    if (!player_.weapons) return;
    auto& playerBullets = player_.weapons->bullets();

    for (auto& enemy : enemies_.enemies()) {
        if (enemy->exploding) continue;

        // Player bullets vs enemy. Stop at the kill: a second bullet in the
        // same frame must not award score or roll another item drop.
        for (auto& bullet : playerBullets) {
            if (bullet.collided) continue;
            if (CheckCollisionRecs(bullet.bounds(), enemy->bounds())) {
                bullet.collided = true;
                enemy->takeDamage(bullet.damage);
                if (enemy->isDead()) {
                    player_.score += 5;
                    items_.spawnAt(game_.cache, enemy->pos);
                    enemy->triggerExplosion();
                    break;
                }
            }
        }
        // Killed by a bullet this frame: a dying enemy no longer rams the player.
        if (enemy->exploding) continue;

        // Enemy body vs player
        if (!player_.isInvincible() && enemy->collidesWith(player_)) {
            player_.takeDamage(1);
            player_.iframes = 2.0f;
            enemy->takeDamage(10);
            player_.score += 5;
            if (enemy->isDead()) {
                items_.spawnAt(game_.cache, enemy->pos);
                enemy->triggerExplosion();
            }
        }

        // Enemy bullets vs player
        if (!player_.isInvincible() && enemy->weapons) {
            for (auto& bullet : enemy->weapons->bullets()) {
                if (bullet.collided) continue;
                if (CheckCollisionRecs(bullet.bounds(), player_.bounds())) {
                    bullet.collided = true;
                    player_.takeDamage(1);
                    player_.iframes = 2.0f;
                }
            }
        }
    }
}

void GameScene::handleSaveLoad() {
    if (IsKeyPressed(KEY_F5)) {
        buildSaveData().save("data/savegame.dat");
    }
    if (IsKeyPressed(KEY_F6)) {
        SaveData data;
        if (data.load("data/savegame.dat"))
            applyLoadedState(data);
    }
}

SaveData GameScene::buildSaveData() const {
    SaveData d;
    d.level      = static_cast<uint8_t>(level_);
    d.score      = player_.score;
    d.hp         = player_.hp;
    d.playerX    = player_.pos.x;
    d.playerY    = player_.pos.y;
    d.weaponMode = static_cast<int32_t>(player_.weapon);

    for (auto& e : enemies_.enemies()) {
        if (e->exploding) continue;  // dying enemies would reload as zero-HP live ones
        EnemySaveEntry entry;
        entry.type = static_cast<uint8_t>(e->type());
        entry.x    = e->pos.x;
        entry.y    = e->pos.y;
        entry.hp   = e->hp;
        d.enemies.push_back(entry);
    }
    return d;
}

void GameScene::applyLoadedState(const SaveData& data) {
    level_            = data.level;
    items_.clear();

    // Re-init with saved level to get fresh background
    bg_.init(game_.cache, level_);

    player_.init(game_.cache);
    player_.score      = data.score;
    player_.hp         = data.hp;
    player_.pos        = {data.playerX, data.playerY};
    player_.weapon     = static_cast<WeaponKind>(data.weaponMode);  // range-checked by SaveData::load

    // Reconstruct enemy vector from saved entries
    enemies_.enemies().clear();
    for (auto& entry : data.enemies) {
        std::unique_ptr<Enemy> e;
        switch (entry.type) {
        case 1:  e = std::make_unique<ShooterEnemy>(); break;
        case 2:  e = std::make_unique<BossEnemy>();    break;
        default: e = std::make_unique<SimpleEnemy>();  break;
        }
        e->init(game_.cache, level_);
        e->pos = {entry.x, entry.y};
        e->hp  = entry.hp;
        enemies_.enemies().push_back(std::move(e));
    }
}

void GameScene::draw() {
    bg_.drawBack();

    // Draw enemies and their bullets
    enemies_.draw();

    // Draw items (pickups)
    items_.draw();

    // Draw player with invincibility flash
    Color playerTint = WHITE;
    if (player_.isInvincible()) {
        float t = player_.iframes;
        bool visible = ((int)(t / 0.1f) % 2 == 0);
        if (!visible) playerTint = {255, 255, 255, 80};
    }
    player_.draw(playerTint);

    // Draw player bullets
    if (player_.weapons) player_.weapons->draw();

    bg_.drawMid();
    bg_.drawFront();

    hud_.draw(player_, level_);
}
