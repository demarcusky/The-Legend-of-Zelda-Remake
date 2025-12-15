#pragma once

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>

enum State { PLAY, PAUSE, TITLE };

struct Game {
    SDL_Window* window;
    SDL_Renderer* renderer;

    State state = PLAY;

    void render();
    void cleanUp();
};
