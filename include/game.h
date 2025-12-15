#pragma once

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <player.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 704

enum State { PLAY, PAUSE, TITLE };

struct Map {
    SDL_Texture *tex;
    std::vector<std::vector<int>> tileMap;
    int width;
    int height;
};

struct Game {
    SDL_Window* window;
    SDL_Renderer* renderer;

    State state = TITLE;

    SDL_FPoint camera = {4, 6};

    SDL_Texture *title;

    Map *currMap;
    void renderMap();
    void loadMap(std::string map);

    Player player;
    void renderPlayer();

    void render();
    void cleanUp();
};
