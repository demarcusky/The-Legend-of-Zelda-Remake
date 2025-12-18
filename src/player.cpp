#include "player.hpp"

void Player::move(Direction dir, float dt) {
    float moveDist = 300 * dt;
    switch (dir) {
        case UP:
            facing = UP;
            pos.y -= moveDist;
            break;
        case DOWN:
            facing = DOWN;
            pos.y += moveDist;
            break;
        case LEFT:
            facing = LEFT;
            pos.x -= moveDist;
            break;
        case RIGHT:
            facing = RIGHT;
            pos.x += moveDist;
            break;
    }
}

// TO DO: check equipped weapon
void Player::use(Map *map) {
    // TODO: handle attack and stuff
}

// TO DO: Game Over
void Player::damage(float dmg) {
    health -= dmg;
}