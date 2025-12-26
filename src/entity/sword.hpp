#pragma once

#include <utils.hpp>
#include "entity.hpp"
#include "player.hpp"

class Sword : public Entity {
public:
    Sword(Player *pl, SDL_FPoint p);

    void update(float dt) override;

    void hit();
private:
    Player *player;
    Direction facing;
    
    float stabTimer = 50.0f;
    float lifetime = 0.4f;
    float timer = 0.0f;
};