#include "player.hpp"

#include <iostream>

void Player::move(Direction dir, float dt, Map *map) {
    float moveDist = 300 * dt;

    facing = dir;
    // start animation if not already walking
    if (!anim.isAnimating) {
        startWalkAnim();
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
        if (t.solid || t.bombable || t.burnable || t.water || t.lava) return;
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

// Handles attacking with a sword
void Player::attack(Map *map) {
    if (std::find(inventory.begin(), inventory.end(), "sword") == inventory.end()) return;
    startUseItemAnim();

    float attackX = getX();
    float attackY = getY();
    switch (facing) {
        case UP:    attackY -= 48.0f; break;
        case DOWN:  attackY += 48.0f; break;
        case LEFT:  attackX -= 44.0f;  break;
        case RIGHT: attackX += 44.0f;  break;
    }
    map->attacks.push_back(new Sword(this, SDL_FPoint{attackX / 64.0f, attackY / 64.0f}));
}

// TO DO: check equipped tool
void Player::use(Map *map) {
    // TODO: handle attack and stuff
}

// TO DO: Game Over
void Player::damage(float dmg) {
    health -= dmg;
}

void Player::update(float dt) {
    if (!anim.isAnimating) {
        specialAnimPlaying = false;
        anim = {false, 0, 0, 0, "../assets/characters/player/Walk.png", 16, 16};
        switch (facing) {
            case UP:    anim.row = 3; break;
            case DOWN:  anim.row = 0; break;
            case LEFT:  anim.row = 2; break;
            case RIGHT: anim.row = 1; break;
        }
    }
    anim.step(dt);
}

void Player::getItem(std::string item) {
    startGetItemAnim();
    if (item == "sword") {
        inventory.push_back("sword");
    }
}

void Player::startWalkAnim() {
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
    anim.width = 16;
    anim.height = 16;
    anim.fTimes = {{0, 0.1f}, {1, 0.1f}};
}

void Player::startGetItemAnim() {
    specialAnimPlaying = true;
    anim.isAnimating = true;
    // change row and frame depending on item found
    anim.row = 0;
    anim.frame = 0;
    anim.totalFrames = 1;
    anim.filepath = "../assets/characters/player/ItemGet.png";
    anim.width = 16;
    anim.height = 32;
    anim.fTimes = {{0, 1.0f}};
}

void Player::startUseItemAnim() {
    specialAnimPlaying = true;
    anim.isAnimating = true;
    switch (facing) {
        case UP:    anim.row = 3; break;
        case DOWN:  anim.row = 0; break;
        case LEFT:  anim.row = 2; break;
        case RIGHT: anim.row = 1; break;
    }
    anim.frame = 0;
    anim.totalFrames = 2;
    anim.filepath = "../assets/characters/player/ItemUse.png";
    anim.width = 16;
    anim.height = 16;
    anim.fTimes = {{0, 0.1f}, {1, 0.5f}};
}