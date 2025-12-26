#pragma once

#include <SDL3/SDL_rect.h>
#include <string>
#include <cmath>
#include <utils.hpp>
#include <anim.hpp>
#include "entity/character.hpp"
#include "entity/entity.hpp"
#include "entity/sword.hpp"
#include "map.hpp"

struct Player {
public:
    AnimState anim{false, 0, 0, 0, "../assets/characters/player/Walk.png"};
    bool specialAnimPlaying = false;

    void move(Direction dir, float dt, Map *map);
    Entity *interact(Map *map);
    void attack(Map *map);
    void use(Map *map);
    void damage(float dmg);
    void update(float dt);

    void getItem(std::string item);

    float getX() { return pos.x; }
    float getY() { return pos.y; }
    Direction getDirection() { return facing; }
private:
    SDL_FPoint pos = {4 * 64, 6 * 64};
    Direction facing = DOWN;

    float max_health = 3.0f;
    float health = 3.0f;
    std::vector<std::string> inventory = {};
    std::string heldTool = "";
    float magic = 0.0f;
    int money = 0;

    void startWalkAnim(Direction dir);
    void startGetItemAnim();
    void startUseItemAnim();
};