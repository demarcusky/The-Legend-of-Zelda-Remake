#pragma once

#include <string>
#include <dialogueManager.hpp>
#include "entity.hpp"
#include "map.hpp"

struct Player;
class Character : public Entity {
public:
    Character(Player &pl, std::string npcId, DialogueManager &d, SDL_FPoint p) : player(pl), id(npcId), dm(d), Entity(p) {}

    virtual void interact() = 0;
protected:
    Player &player;
    std::string id;
    DialogueManager &dm;
};