#pragma once

#include "entity.hpp"
#include "map.hpp"

enum Direction {UP, DOWN, LEFT, RIGHT};

class Character : public Entity {
public:
    Character(SDL_Texture* t, SDL_FPoint p, float h) : Entity(t, p), health(h) {}

    // move around map
    // enemies follow the player and periodically attack
    virtual void update() = 0;

    virtual void move(Direction dir) = 0;

    // use currently held item
    // for other characters, this means attack
    virtual void use(Direction dir, Map *map) = 0;

    // handle taking damage
    virtual void damage(float dmg) = 0;
protected:
    float health;
};