#pragma once

#include <SDL3/SDL_rect.h>
#include <string>
#include "character.hpp"
#include "entity.hpp"
#include "map.hpp"

class Player : public Character {
public:
    Player(SDL_Texture *t) : Character(t, SDL_FPoint{4,6}, 3) {}
    ~Player() noexcept = default;

    void move(Direction dir) override;

    void use(Direction dir, Map *map) override;

    void damage(float dmg) override;
private:
    std::vector<std::string> inventory;
    std::string heldTool;
    float magic;
    int money;
};