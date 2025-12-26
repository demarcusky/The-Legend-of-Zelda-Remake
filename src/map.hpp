#pragma once

#include <SDL3/SDL_render.h>
#include <vector>
#include <unordered_map>
#include <cmath>
#include <utils.hpp>
#include "entity/entity.hpp"

// Use bitfield for memory efficiency
struct Tile {
    uint8_t solid       : 1;  // blocks movement
    uint8_t water       : 1;  // Slows player, arm swim
    uint8_t lava        : 1;  // Damage over time
    uint8_t warp        : 1;  // Ladder/Staircase/warp
    uint8_t damage      : 1;  // Spikes, traps
    uint8_t pushable    : 1;  // Movable block
    uint8_t bombable    : 1;  // Secret passage
    uint8_t burnable    : 1;  // Bush/tree (candle)
};

struct Map {
    SDL_Texture *tex;
    std::vector<std::vector<int>> tileMap;
    std::vector<std::vector<Tile>> dataMap;
    int width;
    int height;
    std::vector<Entity*> entities;
    std::vector<Entity *> attacks{};
    std::unordered_map<uint64_t, Entity *> entityMap;

    uint64_t generatePosKey(float x, float y) {
        uint64_t tx = (uint64_t)roundf(x / 64);
        uint64_t ty = (uint64_t)roundf(y / 64);
        return (tx << 32) | ty;
    }

    Entity *getEntityAt(SDL_FPoint pos) {
        auto it = entityMap.find(generatePosKey(pos.x, pos.y));
        return it != entityMap.end() ? it->second : nullptr;
    }

    Tile getTileData(SDL_FPoint pos) {
        int tx = round(pos.x / 64);
        int ty = round(pos.y / 64);
        return dataMap[ty][tx];
    }

    void refreshAttacks() {
        for (auto it = attacks.begin(); it != attacks.end(); ) {
            if (!(*it)->isActive()) {
                delete *it;
                it = attacks.erase(it);
            } else {
                ++it;
            }
        }
    }

    void cleanUp() {
        SDL_DestroyTexture(tex);
        for (Entity* e : entities) {
            delete e; 
        }
        for (Entity* a : attacks) {
            delete a; 
        }
    }
};