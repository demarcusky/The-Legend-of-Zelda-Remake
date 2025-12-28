#pragma once

#include "entity.hpp"
#include "map.hpp"
#include "player.hpp"

struct Player;
class Enemy : public Entity {
public:
    Enemy(Player &pl, SDL_FPoint p, Map *m) : player(pl), Entity(p), map(m) {}

    virtual bool move(float dt) = 0;

    virtual void attack() = 0;

    // handle taking damage
    virtual void damage(float dmg) = 0;
protected:
    Player &player;
    Map *map;
    float health;
};