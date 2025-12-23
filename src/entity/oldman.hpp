#pragma once

#include "character.hpp"

class OldMan : public Character {
public:
    OldMan(Player &pl, std::string npcId, DialogueManager &d, SDL_Texture *t, SDL_FPoint p) : Character(pl, npcId, d, t, p, 3) {}

    void update(float dt) override {
        // subtract player pos and character pos

        // get closest direction of player
        // if (isAggro) use();
        return;
    }

    // old man does not move
    void move(Direction dir) override {}

    void interact() override {
        if (!dm.isActive()) {
            dm.setEvent(0, [this]() {
                player.getItem("sword");
            });
            dm.play(id);
        }
    }

    void attack(Direction dir, Map *map) override {
        // fire ball attack here
        return;
    }

    // if hit then attack player
    // old man cannot be killed
    void damage(float dmg) override {
        isAggro = true;
    }
private:
    bool isAggro = false;
};