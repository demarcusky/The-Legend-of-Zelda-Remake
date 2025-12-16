#include "character.hpp"

class OldMan : public Character {
public:
    OldMan(SDL_Texture *t, SDL_FPoint p) : Character(t, p, 3) {}

    void move(Direction dir) override {}

    void use(Direction dir, Map *map) override;

    void damage(float dmg) override {}

    void interact();
private:
};