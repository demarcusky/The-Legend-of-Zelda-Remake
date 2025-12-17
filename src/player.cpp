#include "player.hpp"

void Player::move(Direction dir, float dt) {
    float moveDist = 5 * dt;
    switch (dir) {
        case UP:
            facing = UP;
            pos.y -= moveDist;
            break;
        case DOWN:
            facing = DOWN;
            pos.y += moveDist; break;
        case LEFT:
            facing = LEFT;
            pos.x -= moveDist; break;
        case RIGHT:
            facing = RIGHT;
            pos.x += moveDist; break;
    }
}

// TO DO: check equipped weapon
void Player::use(Map *map) {
    float attackX = pos.x;
    float attackY = pos.y;

    switch (facing) {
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