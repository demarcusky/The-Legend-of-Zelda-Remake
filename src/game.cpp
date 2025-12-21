#include "game.hpp"
#include "entity/oldman.hpp"

Entity *Game::loadEntity(int id, std::string type, SDL_FPoint pos) {
    if (type == "OldMan") {
        return new OldMan(id, IMG_LoadTexture(renderer, "../assets/characters/oldman.png"), pos);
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
        tileMap: j["tileMap"],
        width: j["width"],
        height: j["height"],
    };

    for (int y = 0; y < j["dataMap"].size(); ++y) {
        currMap->dataMap.emplace_back();
        for (int x = 0; x < j["dataMap"][y].size(); ++x) {
            uint8_t t = j["dataMap"][y][x];

            Tile tile;
            tile.solid     = t & 0x01;
            tile.water     = t & 0x02;
            tile.lava      = t & 0x04;
            tile.warp      = t & 0x08;
            tile.damage    = t & 0x10;
            tile.pushable  = t & 0x20;
            tile.bombable  = t & 0x40;
            tile.burnable  = t & 0x80;
    
            currMap->dataMap[y].push_back(tile);
        }
    }

    for (const auto& ent : j["entities"]) {
        std::string type = ent["type"];
        float x = ent["x"], y = ent["y"];
        int id = ent["id"];

        Entity *e = loadEntity(id, type, SDL_FPoint{x, y});
        currMap->entities.push_back(e);
        currMap->entityMap[currMap->generatePosKey(e->getX(), e->getY())] = e;
    }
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
                SDL_FRect srcrect = { 16, 0, 16, 16 };
                SDL_RenderTexture(renderer, currMap->tex, &srcrect, &dstrect);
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
        
        if (screenX + 64 > 0 && screenX < MAX_WIDTH && screenY + 64 > 0 && screenY < MAX_HEIGHT) {
            SDL_FRect dstrect = {screenX, screenY, 64, 64};
            SDL_FRect srcrect = {0, 0, 16, 16};  // Or animation frame
            
            SDL_RenderTexture(renderer, e->getTexture(), &srcrect, &dstrect);
        }
    }
}

void Game::renderPlayer() {
    float screenX = player->getX() - camera.x;
    float screenY = player->getY() - camera.y;

    SDL_FRect srcrect = {
        static_cast<float>(player->anim.frame) * 16,
        static_cast<float>(player->anim.row) * 16,
        16, 16
    };

    SDL_FRect dstrect = {
        screenX,
        screenY,
        64, 64
    };

    SDL_Texture *t = IMG_LoadTexture(renderer, (player->anim.filepath).c_str());
    SDL_RenderTexture(renderer, t, &srcrect, &dstrect);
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
