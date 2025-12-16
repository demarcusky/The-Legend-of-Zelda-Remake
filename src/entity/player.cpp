#include "player.hpp"

void Player::move(Direction dir) {
        switch (dir) {
            case UP:
                pos.y--;
                break;
            case DOWN:
                pos.y++;
                break;
            case LEFT:
                pos.x--;
                break;
            case RIGHT:
                pos.x++;
                break;
        }
    }

// TO DO: check equipped weapon
void Player::use(Direction dir, Map *map) {
    float attackX = pos.x;
    float attackY = pos.y;

    switch (dir) {
        case UP:    attackY--; break;
        case DOWN:  attackY++; break;
        case LEFT:  attackX--; break;
        case RIGHT: attackX++; break;
    }

    Entity *entity = map->getEntityAt(SDL_FPoint{attackX, attackY});
    if (Character* character = dynamic_cast<Character*>(entity)) {
        character->damage(1);  // 1 for now but 2 for the magical sword
    }
}

// TO DO: Game Over
void Player::damage(float dmg) {
    health -= dmg;
}