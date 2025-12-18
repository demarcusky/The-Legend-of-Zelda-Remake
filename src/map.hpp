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
    std::vector<Entity*> entities;

    void cleanUp() {
        SDL_DestroyTexture(tex);
        SDL_DestroyTexture(defaultTex);
        for (Entity* e : entities) {
            delete e; 
        }
    }
};