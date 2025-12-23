#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <nlohmann/json.hpp>
#include <iostream>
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
    TTF_Font *font;
    DialogueManager dialogueMgr;

    State state = TITLE;
    SDL_FPoint camera = {0, 0};

    SDL_Texture *title; // out of place?
    Map *currMap;

    // player is a global entity
    Player *player;

    // seperate key presses from frame rate
    bool isKeyPress(SDL_Scancode key) {
        const bool* keys = SDL_GetKeyboardState(NULL);
        bool pressed = keys[key] && !prevKeys[key]; 
        std::memcpy(prevKeys, keys, sizeof(prevKeys));
        return pressed;
    }

    void freeze();
    Entity *loadEntity(std::string id, std::string type, SDL_FPoint pos);
    void loadMap(std::string map);
    void render();
    void cleanUp();
private:
    bool prevKeys[SDL_SCANCODE_COUNT] = {0};

    void renderMap();
    void renderEntities();
    void renderPlayer();
    void renderDialogue();
};
