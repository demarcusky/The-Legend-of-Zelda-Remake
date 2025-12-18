#include "game.hpp"
#include "entity/oldman.hpp"

Entity *Game::loadEntity(std::string name, SDL_FPoint pos) {
    if (name == "OldMan") {
        return new OldMan(IMG_LoadTexture(renderer, "../assets/characters/oldman.png"), pos);
    }
    return nullptr;
    // TODO: ADD MORE
}

void Game::loadMap(std::string map) {
    // Clear current map before loading new one
    if (currMap) {
        currMap->cleanUp();
        delete currMap;
        currMap = nullptr;
    }

    SDL_Texture *tex = IMG_LoadTexture(renderer, ("../assets/maps/" + map + ".png").c_str());
    if (tex == NULL) {
        std::cout << "game could not load " << map << ". Error: " << SDL_GetError();
    }
    SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST); 

    std::ifstream f(("../assets/maps/" + map + ".json").c_str());
    auto j = nlohmann::json::parse(f);
    f.close();

    currMap = new Map{
        tex: tex,
        defaultTex: IMG_LoadTexture(renderer, ("../assets/maps/" + map + "default.png").c_str()),
        tileMap: j["tileMap"],
        width: j["width"],
        height: j["height"],
    };

    for (const auto& ent : j["entities"]) {
        std::string name = ent["name"];
        float x = ent["x"], y = ent["y"];

        currMap->entities.push_back(loadEntity(name, SDL_FPoint{x, y}));
    }

    SDL_SetTextureScaleMode(currMap->defaultTex, SDL_SCALEMODE_NEAREST);
}

void Game::renderMap() {
    const float viewportLeft = camera.x;
    const float viewportRight = camera.x + MAX_WIDTH;
    const float viewportTop = camera.y;
    const float viewportBottom = camera.y + MAX_HEIGHT;

    int startX = static_cast<int>(std::floor(viewportLeft / 64.0f)) - 1;
    int startY = static_cast<int>(std::floor(viewportTop / 64.0f)) - 1;
    int endX = static_cast<int>(std::ceil(viewportRight / 64.0f)) + 1;
    int endY = static_cast<int>(std::ceil(viewportBottom / 64.0f)) + 1;

    for (int y = startY; y < endY; ++y) {
        for (int x = startX; x < endX; ++x) {
            float tilePosX = x * 64.0f - camera.x;
            float tilePosY = y * 64.0f - camera.y;
            
            SDL_FRect dstrect = {
                tilePosX,
                tilePosY,
                64, 64
            };

            if (x < 0 || y < 0 || x >= currMap->width || y >= currMap->height) {
                SDL_RenderTexture(renderer, currMap->defaultTex, NULL, &dstrect);
                continue;
            }
            
            SDL_FRect srcrect = {
                (static_cast<float>(currMap->tileMap[y][x]) * 16),
                0,
                16, 16
            };

            SDL_RenderTexture(renderer, currMap->tex, &srcrect, &dstrect);
        }
    }
}

void Game::renderEntities() {
    for (auto* e : currMap->entities) {
        if (!e->isActive()) continue;
        
        float screenX = e->getX() - camera.x;
        float screenY = e->getY() - camera.y;
        
        if (screenX + 64 > 0 && screenX < MAX_WIDTH &&
            screenY + 64 > 0 && screenY < MAX_HEIGHT) {
            
            SDL_FRect dstrect = {screenX, screenY, 64, 64};
            SDL_FRect srcrect = {0, 0, 16, 16};  // Or animation frame
            
            SDL_RenderTexture(renderer, e->getTexture(), &srcrect, &dstrect);
        }
    }
}

void Game::renderPlayer() {
    float screenX = player->getX() - camera.x;
    float screenY = player->getY() - camera.y;

    // implement animation based on action
    float frameX = 0;
    float frameY = 0;
    switch (player->getDirection()) {
        case UP:
            frameY = 3*16;
            break;
        case DOWN:
            frameY = 0;
            break;  
        case LEFT:
            frameY = 2*16;
            break;
        case RIGHT:
            frameY = 1*16;
            break;
    }

    SDL_FRect srcrect = {
        frameX,
        frameY,
        16, 16
    };
    SDL_FRect dstrect = {
        screenX,
        screenY,
        64, 64
    };

    SDL_RenderTexture(renderer, player->getTexture(), &srcrect, &dstrect);
}

void Game::render() {
    SDL_RenderClear(renderer);
    switch (state) {
        case TITLE:
            SDL_RenderTexture(renderer, title, NULL, NULL);
            break;
        case PLAY:
            renderMap();
            renderEntities();
            renderPlayer();
            break;
    }
    SDL_RenderPresent(renderer);
}

void Game::cleanUp() {
    SDL_DestroyTexture(title);
    delete currMap;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}
