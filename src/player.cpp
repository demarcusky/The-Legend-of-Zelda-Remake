#include "player.hpp"

#include <iostream>

void Player::move(Direction dir, float dt, Map *map) {
    float moveDist = 300 * dt;

    facing = dir;
    // start animation if not already walking
    if (!anim.isAnimating) {
        startWalkAnim(dir);
    }
    
    SDL_FPoint newPos = { getX(), getY() };
    float probe = 42.0f / 2;
    SDL_FPoint probeOffset = {0, 0};
    switch (dir) {
        case UP:    newPos.y -= moveDist; probeOffset.y = -probe; break;
        case DOWN:  newPos.y += moveDist; probeOffset.y = probe; break;
        case LEFT:  newPos.x -= moveDist; probeOffset.x = -probe; break;
        case RIGHT: newPos.x += moveDist; probeOffset.x = probe; break;
    }
    
    SDL_FPoint corners[4] = {
        {pos.x + probeOffset.x - probe/2, pos.y + probeOffset.y - probe/2},
        {pos.x + probeOffset.x + probe/2, pos.y + probeOffset.y - probe/2},
        {pos.x + probeOffset.x - probe/2, pos.y + probeOffset.y + probe/2},
        {pos.x + probeOffset.x + probe/2, pos.y + probeOffset.y + probe/2}
    };
    
    for (auto& corner : corners) {
        if (map->getEntityAt(corner) != nullptr) return;
        Tile t = map->getTileData(corner);
        if (t.solid || t.bombable || t.burnable) return;
    }

    pos = newPos;
}

Entity *Player::interact(Map *map) {
    float probe = 42.0f / 2;
    SDL_FPoint probeOffset = {0, 0};
    switch (facing) {
        case UP:    probeOffset.y = -probe; break;
        case DOWN:  probeOffset.y = probe; break;
        case LEFT:  probeOffset.x = -probe; break;
        case RIGHT: probeOffset.x = probe; break;
    }
    
    SDL_FPoint corners[4] = {
        {pos.x + probeOffset.x - probe/2, pos.y + probeOffset.y - probe/2},
        {pos.x + probeOffset.x + probe/2, pos.y + probeOffset.y - probe/2},
        {pos.x + probeOffset.x - probe/2, pos.y + probeOffset.y + probe/2},
        {pos.x + probeOffset.x + probe/2, pos.y + probeOffset.y + probe/2}
    };
    
    Entity *e = nullptr;
    for (auto& corner : corners) {
        if ((e = map->getEntityAt(corner)) != nullptr) break;
    }
    return e;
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

void Player::getItem(std::string item) {
    if (item == "sword") {
        startGetItemAnim();
        inventory.push_back("sword");
    }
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
    anim.filepath = "../assets/characters/player/Walk.png";
}

void Player::startGetItemAnim() {
    anim.isAnimating = true;
    anim.row = 0;
    anim.frame = 0;
    anim.totalFrames = 1;
    anim.filepath = "../assets/characters/player/ItemGet.png";
}