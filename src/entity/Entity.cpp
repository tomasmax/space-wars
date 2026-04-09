#include "Entity.hpp"

void Entity::draw(Color tint) const {
    Texture2D* tex = anim.currentTexture();
    if (!tex || tex->id == 0) return;
    DrawTextureV(*tex, {pos.x, pos.y}, tint);
}

Rectangle Entity::bounds() const {
    Texture2D* tex = anim.currentTexture();
    if (!tex || tex->id == 0) return {pos.x, pos.y, 0, 0};
    return {pos.x, pos.y, (float)tex->width, (float)tex->height};
}

bool Entity::collidesWith(const Entity& other) const {
    return CheckCollisionRecs(bounds(), other.bounds());
}

int Entity::spriteW() const {
    Texture2D* tex = anim.currentTexture();
    return tex ? tex->width : 0;
}

int Entity::spriteH() const {
    Texture2D* tex = anim.currentTexture();
    return tex ? tex->height : 0;
}
