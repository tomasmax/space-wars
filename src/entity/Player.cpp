#include "Player.hpp"

void Player::init(AssetCache& cache) {
    hp         = 4;
    speed      = {225.f, 225.f};
    weaponMode = 0;
    iframes    = 0.f;
    dead       = false;
    score      = 0;
    pos        = {(float)(VIRTUAL_W / 2 - 32), (float)(VIRTUAL_H - 125)};

    weapons_ = WeaponSystem(&cache, 0.2f, 1);  // player, fires every 0.2s
    weapons  = &weapons_;

    // Idle (2 frames, looping)
    {
        Animation a(0.2f, true);
        a.addFrame(cache.load("data/Pertsonaia/Nave.png"));
        a.addFrame(cache.load("data/Pertsonaia/NaveUp1.png"));
        anim.add("idle", std::move(a));
    }
    // Bank right (6 frames, no-loop)
    {
        Animation a(0.09f, false);
        for (int i = 1; i <= 6; ++i)
            a.addFrame(cache.load("data/Pertsonaia/NaveRight" + std::to_string(i) + ".png"));
        anim.add("right", std::move(a));
    }
    // Bank left (6 frames, no-loop)
    {
        Animation a(0.09f, false);
        for (int i = 1; i <= 6; ++i)
            a.addFrame(cache.load("data/Pertsonaia/NaveLeft" + std::to_string(i) + ".png"));
        anim.add("left", std::move(a));
    }
    // Thrust up (7 frames, no-loop)
    {
        Animation a(0.07f, false);
        for (int i = 1; i <= 7; ++i)
            a.addFrame(cache.load("data/Pertsonaia/NaveUp" + std::to_string(i) + ".png"));
        anim.add("up", std::move(a));
    }
    // Death explosion (12 frames, no-loop)
    {
        Animation a(0.07f, false);
        for (int i = 1; i <= 12; ++i)
            a.addFrame(cache.load("data/Leherketak/Explosion" + std::to_string(i) + ".png"));
        anim.add("explode", std::move(a));
    }

    anim.select("idle");
}

void Player::update(float dt) {
    if (iframes > 0.f) iframes -= dt;
    if (iframes < 0.f) iframes = 0.f;

    if (dead) {
        anim.update(dt);
        return;
    }

    handleInput(dt);
    clampToBounds();
    weapons_.update(dt);
    anim.update(dt);
}

void Player::handleInput(float dt) {
    bool up    = IsKeyDown(KEY_UP);
    bool down  = IsKeyDown(KEY_DOWN);
    bool left  = IsKeyDown(KEY_LEFT);
    bool right = IsKeyDown(KEY_RIGHT);

    direction = {0.f, 0.f};
    if (up)    direction.y -= 1.f;
    if (down)  direction.y += 1.f;
    if (left)  direction.x -= 1.f;
    if (right) direction.x += 1.f;

    // Set animation based on input (priority: left/right > up > idle)
    if (right) {
        if (anim.current() != "right") anim.select("right");
    } else if (left) {
        if (anim.current() != "left")  anim.select("left");
    } else if (up) {
        if (anim.current() != "up")    anim.select("up");
    } else {
        anim.select("idle");
    }

    pos += direction * (speed * dt);

    // Fire
    if (IsKeyDown(KEY_SPACE)) {
        float bx = pos.x + spriteW() / 2.f - 8.f;
        float by = pos.y;
        weapons_.fire(bx, by, dt, weaponMode);
    }

    // Weapon switch
    if (IsKeyPressed(KEY_ONE))   weaponMode = 0;
    if (IsKeyPressed(KEY_TWO))   weaponMode = 1;
}

void Player::clampToBounds() {
    float w = (float)spriteW();
    float h = (float)spriteH();
    if (pos.x < 0.f)               pos.x = 0.f;
    if (pos.x > VIRTUAL_W - w)     pos.x = VIRTUAL_W - w;
    if (pos.y < 0.f)               pos.y = 0.f;
    if (pos.y > VIRTUAL_H - h)     pos.y = VIRTUAL_H - h;
}
