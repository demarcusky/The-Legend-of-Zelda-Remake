#pragma once

#include <utils.hpp>
#include <cmath>
#include "entity.hpp"
#include "player.hpp"
#include "enemy.hpp"

class Sword : public Entity {
public:
    Sword(Player *pl, SDL_FPoint p);
    Sword(Enemy *e, SDL_FPoint p);

    void update(float dt) override;

    void hit();
private:
    Player *player = nullptr;
    Enemy *enemy = nullptr;
    Direction facing;
    
    float stabTimer = 50.0f;
    float lifetime = 0.4f;
    float timer = 0.0f;
};