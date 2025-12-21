#pragma once

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include "map.hpp"
#include "player.hpp"
#include "entity/entity.hpp"

#define MAX_WIDTH 1024
#define MAX_HEIGHT 704

enum State { PLAY, PAUSE, TITLE, DEATH };

struct Game {
public:
    SDL_Window* window;
    SDL_Renderer* renderer;

    State state = TITLE;
    SDL_FPoint camera = {0, 0};

    SDL_Texture *title; // out of place?
    Map *currMap;

    // player is a global entity
    Player *player;

    Entity *loadEntity(int id, std::string name, SDL_FPoint pos);
    void loadMap(std::string map);
    void render();

    void cleanUp();
private:
    void renderMap();
    void renderEntities();
    void renderPlayer();
};
