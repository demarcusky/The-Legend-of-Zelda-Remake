#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL_main.h>
#include <time.hpp>
#include "game.hpp"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    Game* game = new Game();
    *appstate = game;
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return SDL_APP_FAILURE;

    game->window = SDL_CreateWindow("The Legend of Zelda", MAX_WIDTH, MAX_HEIGHT, 0);
    game->renderer = SDL_CreateRenderer(game->window, NULL);

    game->title = IMG_LoadTexture(game->renderer, "../assets/title.png"); // temporary title screen

    game->player = new Player{};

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
    float dt = getDeltaTime();

    // Handle player actions
    const bool* keys = SDL_GetKeyboardState(NULL);
    if (keys[SDL_SCANCODE_LEFT]) {
        game->player->move(LEFT, dt, game->currMap);
    } else if (keys[SDL_SCANCODE_RIGHT]) {
        game->player->move(RIGHT, dt, game->currMap);
    }
    if (keys[SDL_SCANCODE_UP]) {
        game->player->move(UP, dt, game->currMap);
    } else if (keys[SDL_SCANCODE_DOWN]) {
        game->player->move(DOWN, dt, game->currMap);
    }

    // TODO: Sprint Button?

    if (keys[SDLK_E]) {
        game->player->interact(game->currMap);
    }

    // TODO: for all entities, update
    game->player->update(dt);
    game->camera.x = game->player->getX() - MAX_WIDTH / 2.0f;
    game->camera.y = game->player->getY() - MAX_HEIGHT / 2.0f;
    game->render();
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    auto* game = static_cast<Game*>(appstate);
    game->cleanUp();
    delete game;
}
