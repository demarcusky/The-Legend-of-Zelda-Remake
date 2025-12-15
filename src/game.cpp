#include <game.h>

void Game::loadMap(std::string map) {
    SDL_Texture *tex = IMG_LoadTexture(renderer, ("../assets/maps/" + map + ".png").c_str());
    if (tex == NULL) {
        std::cout << "game could not load " << map << ". Error: " << SDL_GetError();
    }
    SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST); 

    std::ifstream f(("../assets/maps/" + map + ".json").c_str());
    auto j = nlohmann::json::parse(f);
    std::vector<std::vector<int>> tileMap = j.get<std::vector<std::vector<int>>>();
    f.close();

    currMap = new Map{tex, tileMap};
}

void Game::renderMap() {
    const float viewportLeft = camera.x;
    const float viewportRight = camera.x + MAX_WIDTH;
    const float viewportTop = camera.y;
    const float viewportBottom = camera.y + MAX_HEIGHT;

    int startX = std::max(0, static_cast<int>(std::floor(viewportLeft / 64.0f)) - 1);
    int startY = std::max(0, static_cast<int>(std::floor(viewportTop / 64.0f)) - 1);
    int endX = std::min(static_cast<int>(currMap->tileMap[0].size()), static_cast<int>(std::ceil(viewportRight / 64.0f)) + 1);
    int endY = std::min(static_cast<int>(currMap->tileMap.size()), static_cast<int>(std::ceil(viewportBottom / 64.0f)) + 1);

    for (int y = startY; y < endY; ++y) {
        for (int x = startX; x < endX; ++x) {
            SDL_FRect srcrect = {
                (static_cast<float>(currMap->tileMap[y][x]) * 16),
                0,
                16, 16
            };
            SDL_FRect dstrect = {
                static_cast<float>((x * 64)),
                static_cast<float>((y * 64)),
                64, 64
            };

            float tilePosX = x * 64.0f - camera.x;
            float tilePosY = y * 64.0f - camera.y;
            if (tilePosX + 64 > 0 && tilePosY + 64 > 0 && tilePosX < MAX_WIDTH && tilePosY < MAX_HEIGHT) {
                SDL_RenderTexture(renderer, currMap->tex, &srcrect, &dstrect);
            }
        }
    }
}

void Game::renderPlayer() {
    float screenX = player.getPosX() - camera.x;
    float screenY = player.getPosY() - camera.y;
    
    if (screenX + 64 < 0 || screenY + 64 < 0 || screenX > 1024 || screenY > 626) return;
    
    // implement animation based on key press
    SDL_FRect srcrect = {
        0,
        0,
        16, 16
    };
    SDL_FRect dstrect = {
        static_cast<float>(player.getPosX() * 64),
        static_cast<float>(player.getPosY() * 64),
        64, 64
    };
    
    SDL_RenderTexture(renderer, player.tex, &srcrect, &dstrect);
}

void Game::render() {
    SDL_RenderClear(renderer);
    switch (state) {
        case TITLE:
            SDL_RenderTexture(renderer, title, NULL, NULL);
            break;
        case PLAY:
            renderMap();
            renderPlayer();
            break;
    }
    SDL_RenderPresent(renderer);
}

void Game::cleanUp() {
    SDL_DestroyTexture(title);
    SDL_DestroyTexture(currMap->tex);
    SDL_DestroyTexture(player.tex);
    delete currMap;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}
