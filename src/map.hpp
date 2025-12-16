#pragma once

#include <SDL3/SDL_render.h>
#include <vector>
#include "entity/entity.hpp"

struct Map {
    SDL_Texture *tex;
    SDL_Texture *defaultTex;
    std::vector<std::vector<int>> tileMap;
    int width;
    int height;
    std::vector<Entity*> entities;

    Entity *getEntityAt(SDL_FPoint pos) {
        for (Entity *entity : entities) {
            if (entity->getX() == pos.x && entity->getY() == pos.y) {
                return entity;
            }
        }
        return nullptr;
    }

    void cleanUp() {
        SDL_DestroyTexture(tex);
        SDL_DestroyTexture(defaultTex);
    }
};