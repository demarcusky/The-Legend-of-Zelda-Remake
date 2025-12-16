#pragma once

#include "entity.hpp"
#include "map.hpp"

enum Direction {UP, DOWN, LEFT, RIGHT};

class Character : public Entity {
public:
    float actionDelay = 0.0f;

    Character(SDL_Texture* t, SDL_FPoint p, float h) : Entity(t, p), health(h) {}

    // move around map
    // other characters move around randomly
    virtual void move(Direction dir) = 0;

    // use currently held item
    // for other characters, this means attack
    virtual void use(Direction dir, Map *map) = 0;

    // handle taking damage
    virtual void damage(float dmg) = 0;
protected:
    float health;
};