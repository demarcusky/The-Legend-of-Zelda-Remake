#pragma once

#include "entity.hpp"
#include "map.hpp"

class Enemy : public Entity {
public:
    virtual void attack(Direction dir, Map *map) = 0;

    // handle taking damage
    virtual void damage(float dmg) = 0;
private:
    float health;
};