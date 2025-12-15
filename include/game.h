#pragma once

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <nlohmann/json.hpp>
#include <fstream>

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
    SDL_FPoint camera = {0, 0};

    SDL_Texture *title;

    void loadMap(std::string map);
    void render();
    void cleanUp();
    Map *currMap;
    void renderMap();
};
