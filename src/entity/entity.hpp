#pragma once

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

class Entity {
public:
    Entity(SDL_Texture* t, SDL_FPoint p) : tex(t), pos(p) {}

    virtual ~Entity() { SDL_DestroyTexture(tex); };

    float getX() { return pos.x; }
    float getY() { return pos.y; }
    SDL_Texture *getTexture() { return tex; }
protected:
    SDL_FPoint pos;
    SDL_Texture* tex;
    bool active = true;
};