#define SDL_MAIN_USE_CALLBACKS 1

#include <game.h>
#include <SDL3/SDL_main.h>

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    Game* game = new Game();
    *appstate = game;
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return SDL_APP_FAILURE;

    game->window = SDL_CreateWindow("The Legend of Zelda", MAX_WIDTH, MAX_HEIGHT, 0);
    game->renderer = SDL_CreateRenderer(game->window, NULL);

    game->title = IMG_LoadTexture(game->renderer, "../assets/title.png"); // temporary title screen

    SDL_Surface* s = IMG_Load("../assets/hero/hero.png");
    game->player.tex = SDL_CreateTextureFromSurface(game->renderer, s);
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
                case SDLK_W:
                    game->player.move(UP); // gotta change it to button hold instead of press
                    break;
                case SDLK_A:
                    game->player.move(LEFT);
                    break;
                case SDLK_S:
                    game->player.move(DOWN);
                    break;
                case SDLK_D:
                    game->player.move(RIGHT);
                    break;
            }
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    auto* game = static_cast<Game*>(appstate);
    game->render();
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    auto* game = static_cast<Game*>(appstate);
    game->cleanUp();
    delete game;
}
