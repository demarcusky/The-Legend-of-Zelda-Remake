#include <game.h>

void Game::render() {
    //SDL_RenderTexture(renderer, texture);
    //SDL_RenderFillRect(renderer, rect);  
    SDL_RenderPresent(renderer);
    SDL_RenderClear(renderer);
}

/*SDL_Texture* Game::loadTexture(const char* filePath) {
    SDL_Texture* tex = NULL;
    tex = IMG_LoadTexture(renderer, filePath);

    if (tex == NULL) {
        std::cout << "asset could not load from file path: " << filePath << "Error: " << SDL_GetError();
    }
    return tex;
}

void Game::render(SDL_Texture* tex) {
    SDL_FRect src;
    src.x = 0;
    src.y = 0;
    src.w = 1024;
    src.h = 600;

    SDL_FRect dst;
    dst.x = 0;
    dst.y = 0;
    dst.w = 1024;
    dst.h = 600;

    SDL_RenderTexture(renderer, tex, &src, &dst);
}*/

void Game::cleanUp() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}
