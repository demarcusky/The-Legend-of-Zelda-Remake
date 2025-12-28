#pragma once

#include <cmath>
#include <numbers>
#include "enemy.hpp"

class Lynel : public Enemy {
public:
    Lynel(Player &pl, SDL_FPoint p, Map *m) : Enemy(pl, p, m) {
        anim = {false, 0, 0, 0, "../assets/enemy/LynelWalk.png"};
        anim.width = 24;
        anim.height = 24;
    }

    // Lynel should be aggressive and aim to attack the player as much as possible
    void update(float dt) override {
        anim.step(dt);
        if (actionDelay > 0) {
            actionDelay -= dt;
            if (actionDelay > 0) return;
        }

        if (!move(dt)) {
            attack();
            actionDelay = 2.5f;
        }
    }

    bool move(float dt) override {
        float moveDist = 320 * dt;
        
        // calculate distance of player from enemy
        float dX = player.getX() - getX();
        float dY = player.getY() - getY();
        float dist = std::sqrt(dX * dX + dY * dY);

        Direction dir = DOWN;
        float angle = std::atan2(dY, dX) * (180/std::numbers::pi);
        if (angle >= -45.0f && angle < 45.0f) {
            dir = RIGHT;
        } else if (angle >= 45.0f && angle < 135.0f) {
            dir = DOWN;
        } else if (angle >= -135.0f && angle < -45.0f) {
            dir = UP;
        } else {
            dir = LEFT;
        }
        facing = dir;

        float stop = 80.0f; 
        if (dist > stop) {
            if (!anim.isAnimating) {
                startWalkAnim();
            }
            
            float directionX = dX / dist;
            float directionY = dY / dist;

            float newPosX = pos.x + directionX * moveDist;
            float newPosY = pos.y + directionY * moveDist;
            
            auto it = map->entityMap.find(map->generatePosKey(pos.x, pos.y));
            Entity *e = it->second;
            map->entityMap.erase(it);
            map->entityMap.insert({map->generatePosKey(newPosX, newPosY), e});

            pos.x = newPosX;
            pos.y = newPosY;

            return true;
        }
        return false;
    }

    void attack() override {
        startAttackAnim();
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

    void damage(float dmg) {

    }
private:
    float actionDelay = 0.0f;

    void startWalkAnim() {
        anim.isAnimating = true;
        switch (facing) {
            case UP:    anim.row = 3; break;
            case DOWN:  anim.row = 0; break;
            case LEFT:  anim.row = 2; break;
            case RIGHT: anim.row = 1; break;
        }
        anim.frame = 0;
        anim.totalFrames = 2;
        anim.filepath = "../assets/enemy/LynelWalk.png";
        anim.width = 24;
        anim.height = 24;
        anim.fTimes = {{0, 0.1f}, {1, 0.1f}};
    }

    void startAttackAnim() {
        anim.isAnimating = true;
        switch (facing) {
            case UP:    anim.row = 3; break;
            case DOWN:  anim.row = 0; break;
            case LEFT:  anim.row = 2; break;
            case RIGHT: anim.row = 1; break;
        }
        anim.frame = 0;
        anim.totalFrames = 2;
        anim.filepath = "../assets/enemy/LynelAttack.png";
        anim.width = 24;
        anim.height = 24;
        anim.fTimes = {{0, 0.1f}, {1, 0.5f}};
    }
};