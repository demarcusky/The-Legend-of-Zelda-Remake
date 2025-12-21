#pragma once

#include "entity.hpp"
#include "map.hpp"

enum Direction {UP, DOWN, LEFT, RIGHT};

class Character : public Entity {
public:
    Character(int npcId, SDL_Texture* t, SDL_FPoint p, float h) : id(npcId), Entity(t, p), health(h) {}

    virtual void move(Direction dir) = 0;

    virtual void interact() = 0;

    // use currently held item
    // for other characters, this means attack
    virtual void use(Direction dir, Map *map) = 0;

    // handle taking damage
    virtual void damage(float dmg) = 0;

    Direction getDirection() { return facing; }
protected:
    float health;
    int id;
    Direction facing = DOWN;
};