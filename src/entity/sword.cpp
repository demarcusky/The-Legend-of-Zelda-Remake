#include "sword.hpp"

Sword::Sword(Player *pl, SDL_FPoint p) : Entity(p), player(pl) {
    anim.isAnimating = true;
    switch (player->getDirection()) {
        case UP:    anim.row = 3; facing = UP;      break;
        case DOWN:  anim.row = 0; facing = DOWN;    break;
        case LEFT:  anim.row = 2; facing = LEFT;    break;
        case RIGHT: anim.row = 1; facing = RIGHT;   break;
    }
    anim.frame = 0;
    anim.totalFrames = 1;
    anim.filepath = "../assets/items/sword.png";
    anim.width = 16;
    anim.height = 16;
    anim.fTimes = {{0, 0.1f}};
}

Sword::Sword(Enemy *e, SDL_FPoint p) : Entity(p), enemy(e) {
    anim.isAnimating = true;
    switch (e->getDirection()) {
        case UP:    anim.row = 3; facing = UP;      break;
        case DOWN:  anim.row = 0; facing = DOWN;    break;
        case LEFT:  anim.row = 2; facing = LEFT;    break;
        case RIGHT: anim.row = 1; facing = RIGHT;   break;
    }
    anim.frame = 0;
    anim.totalFrames = 1;
    anim.filepath = "../assets/items/sword.png";
    anim.width = 16;
    anim.height = 16;
    anim.fTimes = {{0, 0.1f}};
}

void Sword::update(float dt) {
    if (stabTimer > 0.0f) {
        stabTimer -= 0.1f;
        return;
    }

    timer += dt;
    float progress = timer / lifetime;
    
    SDL_FPoint target = {0, 0};
    if (player != nullptr && enemy == nullptr) {
        target = SDL_FPoint{player->getX(), player->getY()};
    } else if (player == nullptr && enemy != nullptr) {
        target = SDL_FPoint{enemy->getX(), enemy->getY()};
    }

    switch (facing) {
        case UP:    target.y -= 8.0f; break;
        case DOWN:  target.y += 8.0f; break;
        case LEFT:  target.x -= 8.0f; break;
        case RIGHT: target.x += 8.0f; break;
    }
    pos.x = std::lerp(getX(), target.x, progress);
    pos.y = std::lerp(getY(), target.y, progress);

    if (progress >= 0.1f) {
        active = false;
    }
}

void Sword::hit() {
    // find entities by probing around the sword
    // apply entity->damage();
}