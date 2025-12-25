#pragma once

#include <string>
#include <dialogueManager.hpp>
#include "entity.hpp"
#include "map.hpp"

class Player;
class Character : public Entity {
public:
    Character(Player &pl, std::string npcId, DialogueManager &d, SDL_Texture* t, SDL_FPoint p) : player(pl), id(npcId), dm(d), Entity(t, p) {}

    virtual void interact() = 0;

    Direction getDirection() { return facing; }
protected:
    Player &player;
    std::string id;
    DialogueManager &dm;
    Direction facing = DOWN;
};