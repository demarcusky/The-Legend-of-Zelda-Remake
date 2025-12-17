#include "character.hpp"

class OldMan : public Character {
public:
    OldMan(SDL_Texture *t, SDL_FPoint p) : Character(t, p, 3) {}

    void update() override {
        // subtract player pos and character pos

        // get closest direction of player
        // if (isAggro) use();
    }

    // old man does not move
    void move(Direction dir) override {}

    void use(Direction dir, Map *map) override;

    // if hit then attack player
    // old man cannot be killed
    void damage(float dmg) override {
        isAggro = true;
    }

    void interact();
private:
    bool isAggro = false;
};