#pragma once

#include <string>
#include <dialogueManager.hpp>
#include "entity.hpp"
#include "map.hpp"

enum Direction {UP, DOWN, LEFT, RIGHT};

class Player;
class Character : public Entity {
public:
    Character(Player &pl, std::string npcId, DialogueManager &d, SDL_Texture* t, SDL_FPoint p, float h) : player(pl), id(npcId), dm(d), Entity(t, p), health(h) {}

    virtual void move(Direction dir) = 0;

    virtual void interact() = 0;

    virtual void attack(Direction dir, Map *map) = 0;

    // handle taking damage
    virtual void damage(float dmg) = 0;

    Direction getDirection() { return facing; }
protected:
    Player &player;
    std::string id;
    DialogueManager &dm;
    
    float health;
    Direction facing = DOWN;
};