#pragma once

#include "character.hpp"

class OldMan : public Character {
public:
    OldMan(Player &pl, std::string npcId, DialogueManager &d, SDL_Texture *t, SDL_FPoint p) : Character(pl, npcId, d, t, p) {
        anim = {false, 0, 0, 0, "../assets/characters/oldman.png"};
    }

    void update(float dt) override {
        // subtract player pos and character pos

        // get closest direction of player
        // if (isAggro) use();
        return;
    }

    void interact() override {
        switch (player.getDirection()) {
            case UP: facing = DOWN; anim.row = 0; break;
            case DOWN: facing = UP; anim.row = 3; break;
            case RIGHT: facing = LEFT; anim.row = 2; break;
            case LEFT: facing = RIGHT; anim.row = 1; break;
        }

        if (!dm.isActive()) {
            dm.setEvent(0, [this]() {
                player.getItem("sword");
            });
            dm.play(id);
        }
    }
};