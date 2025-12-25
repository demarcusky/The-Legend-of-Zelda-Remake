#pragma once

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <anim.hpp>

enum Direction {UP, DOWN, LEFT, RIGHT};

class Entity {
public:
    AnimState anim;

    Entity(SDL_Texture* t, SDL_FPoint p) : tex(t) {
        pos.x = p.x * 64;
        pos.y = p.y * 64;
    }

    virtual ~Entity() { SDL_DestroyTexture(tex); };

    virtual void update(float dt) = 0;

    float getX() { return pos.x; }
    float getY() { return pos.y; }
    SDL_Texture *getTexture() { return tex; }
    bool isActive() { return active; }
protected:
    SDL_FPoint pos;
    SDL_Texture* tex;
    bool active = true;
};