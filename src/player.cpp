#include "player.hpp"

void Player::move(Direction dir, float dt) {
    float moveDist = 300 * dt;
    switch (dir) {
        case UP:    pos.y -= moveDist; break;
        case DOWN:  pos.y += moveDist; break;
        case LEFT:  pos.x -= moveDist; break;
        case RIGHT: pos.x += moveDist; break;
    }

    facing = dir;
    // start animation if not already walking
    if (!anim.isAnimating) {
        startWalkAnim(dir);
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

void Player::update(float dt) {
    anim.step(dt);
}

void Player::startWalkAnim(Direction dir) {
    anim.isAnimating = true;

    switch (facing) {
        case UP:    anim.row = 3; break;
        case DOWN:  anim.row = 0; break;
        case LEFT:  anim.row = 2; break;
        case RIGHT: anim.row = 1; break;
    }
    anim.frame = 0;
    anim.totalFrames = 2;
    anim.filepath = "../assets/characters/player/PlayerWalk.png";
}