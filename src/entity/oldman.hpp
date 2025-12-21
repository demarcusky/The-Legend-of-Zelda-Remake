#include "character.hpp"

class OldMan : public Character {
public:
    OldMan(int npcId, SDL_Texture *t, SDL_FPoint p) : Character(npcId, t, p, 3) {}

    void update(float dt) override;

    // old man does not move
    void move(Direction dir) override {}

    void interact() override;

    void use(Direction dir, Map *map) override;

    // if hit then attack player
    // old man cannot be killed
    void damage(float dmg) override {
        isAggro = true;
    }
private:
    bool isAggro = false;
};