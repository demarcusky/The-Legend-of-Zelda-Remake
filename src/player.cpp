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
    if (anim.isAnimating) {
        anim.timer += dt;
        while (anim.timer >= anim.frameDuration) {
            anim.timer -= anim.frameDuration;
            anim.frame = (anim.frame + 1) % anim.totalFrames;
            if (anim.frame == 0) {
                anim.isAnimating = false;
            }
        }
    }
}

void Player::startWalkAnim(Direction dir) {
    anim.isAnimating = true;

    float row = 0;
    switch (dir) {
        case UP:    row = 3; break;
        case DOWN:  row = 0; break;
        case LEFT:  row = 2; break;
        case RIGHT: row = 1; break;
    }
    anim.row = row;

    anim.frame = 0;
    anim.sheet = "PlayerWalk.png";
    anim.totalFrames = 2;
}