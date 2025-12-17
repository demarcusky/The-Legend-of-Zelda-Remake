#pragma once

#include <SDL3/SDL_render.h>
#include <vector>
#include <unordered_map>
#include "entity/entity.hpp"

struct Map {
    SDL_Texture *tex;
    SDL_Texture *defaultTex;
    std::vector<std::vector<int>> tileMap;
    int width;
    int height;
    std::vector<Entity*> entities; // may not be needed anymore
    std::unordered_map<uint64_t, Entity*> entityGrid; // spatial grid lookup

    uint64_t packPos(int x, int y) {
        return (static_cast<uint64_t>(x) << 32) | (y & 0xFFFFFFFF);
    }

    void updateEntityPos(Entity* e, int oldX, int oldY, int newX, int newY) {
        uint64_t oldKey = packPos(oldX, oldY);
        entityGrid.erase(oldKey);

        uint64_t newKey = packPos(newX, newY);
        entityGrid[newKey] = e;
    }

    Entity *getEntityAt(SDL_FPoint pos) {
        uint64_t key = packPos(static_cast<int>(pos.x), static_cast<int>(pos.y));
        auto it = entityGrid.find(key);
        return it != entityGrid.end() ? it->second : nullptr;
    }

    void cleanUp() {
        SDL_DestroyTexture(tex);
        SDL_DestroyTexture(defaultTex);
        for (Entity* e : entities) {
            delete e; 
        }
    }
};