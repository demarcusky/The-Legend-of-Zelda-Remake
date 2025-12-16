#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL_main.h>
#include "game.hpp"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    Game* game = new Game();
    *appstate = game;
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return SDL_APP_FAILURE;

    game->window = SDL_CreateWindow("The Legend of Zelda", MAX_WIDTH, MAX_HEIGHT, 0);
    game->renderer = SDL_CreateRenderer(game->window, NULL);

    game->title = IMG_LoadTexture(game->renderer, "../assets/title.png"); // temporary title screen

    SDL_Surface* s = IMG_Load("../assets/characters/player.png");
    game->player = new Player(SDL_CreateTextureFromSurface(game->renderer, s));
    SDL_DestroySurface(s);

    SDL_SetRenderLogicalPresentation(game->renderer, MAX_WIDTH, MAX_HEIGHT, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    auto* game = static_cast<Game*>(appstate);

    switch(event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_KEY_DOWN:
            switch (event->key.key) {
                case SDLK_RETURN:
                    if (game->state == TITLE) {
                        game->state = PLAY;
                        game->loadMap("LakesideCave");
                    }
                    break;
            }
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    auto* game = static_cast<Game*>(appstate);

    const bool* keys = SDL_GetKeyboardState(NULL);

    if (game->player->actionDelay > 0) {
        game->player->actionDelay -= 1.0f / 60.0f;  // ~16ms per frame
    }

    // Player movement with delay
    if (game->player->actionDelay <= 0) {
        if (keys[SDL_SCANCODE_W]) {
            game->player->move(UP);
            game->player->actionDelay = ACTION_DELAY;
        }
        else if (keys[SDL_SCANCODE_S]) {
            game->player->move(DOWN);
            game->player->actionDelay = ACTION_DELAY;
        }
        else if (keys[SDL_SCANCODE_A]) {
            game->player->move(LEFT);
            game->player->actionDelay = ACTION_DELAY;
        }
        else if (keys[SDL_SCANCODE_D]) {
            game->player->move(RIGHT);
            game->player->actionDelay = ACTION_DELAY;
        }
    }

    game->camera.x = game->player->getX() * 64.0f - MAX_WIDTH / 2.0f;
    game->camera.y = game->player->getY() * 64.0f - MAX_HEIGHT / 2.0f;
    game->render();
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    auto* game = static_cast<Game*>(appstate);
    game->cleanUp();
    delete game;
}
