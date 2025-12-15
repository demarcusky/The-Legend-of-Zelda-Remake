#define SDL_MAIN_USE_CALLBACKS 1

#include <game.h>
#include <SDL3/SDL_main.h>

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    Game* game = new Game();
    *appstate = game;
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return SDL_APP_FAILURE;

    game->window = SDL_CreateWindow("The Legend of Zelda", 1024, 600, SDL_WINDOW_ALWAYS_ON_TOP | SDL_WINDOW_RESIZABLE);
    game->renderer = SDL_CreateRenderer(game->window, NULL);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    auto* game = static_cast<Game*>(appstate);

    switch(event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    auto* game = static_cast<Game*>(appstate);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    auto* game = static_cast<Game*>(appstate);
    game->cleanUp();
    delete game;
}
