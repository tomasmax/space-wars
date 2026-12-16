#include "Item.hpp"

void Item::update(float dt) {
    MovingEntity::update(dt);   // also advances the animation

    int w = spriteW();
    int h = spriteH();

    if (pos.x <= 0.f)               { pos.x = 0.f;               direction.x = -direction.x; }
    if (pos.x >= VIRTUAL_W - w)     { pos.x = (float)(VIRTUAL_W - w); direction.x = -direction.x; }
    if (pos.y <= 0.f)               { pos.y = 0.f;               direction.y = -direction.y; }
    if (pos.y >= VIRTUAL_H - h)     { pos.y = (float)(VIRTUAL_H - h); direction.y = -direction.y; }
}
