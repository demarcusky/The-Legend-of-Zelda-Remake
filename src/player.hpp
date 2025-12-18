#pragma once

#include <SDL3/SDL_rect.h>
#include <string>
#include <cmath>
#include <time.hpp>
#include "entity/character.hpp"
#include "entity/entity.hpp"
#include "map.hpp"

struct Player {
public:
    void move(Direction dir, float dt);

    void use(Map *map);

    void damage(float dmg);

    float getX() { return pos.x; }
    float getY() { return pos.y; }
    Direction getDirection() { return facing; }
    void setTexture(SDL_Texture* t) { tex = t; }
    SDL_Texture *getTexture() { return tex; }
private:
    SDL_FPoint pos = {4 * 64,6 * 64};
    SDL_Texture* tex;
    Direction facing = DOWN;

    float health = 3.0f;
    std::vector<std::string> inventory = {};
    std::string heldTool = "";
    float magic = 0.0f;
    int money = 0;
};