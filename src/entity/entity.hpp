#pragma once

#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <anim.hpp>

enum Direction {UP, DOWN, LEFT, RIGHT};

class Entity {
public:
    AnimState anim;

    Entity(SDL_FPoint p) {
        pos.x = p.x * 64;
        pos.y = p.y * 64;
    }

    virtual void update(float dt) = 0;

    float getX() { return pos.x; }
    float getY() { return pos.y; }
    Direction getDirection() { return facing; }
    bool isActive() { return active; }
protected:
    SDL_FPoint pos;
    Direction facing = DOWN;
    bool active = true;
};