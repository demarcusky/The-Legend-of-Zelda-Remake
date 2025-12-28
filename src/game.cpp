#include "game.hpp"

Entity *Game::loadEntity(std::string id, std::string type, SDL_FPoint pos) {
    if (type == "OldMan") {
        return new OldMan(*player, id, dialogueMgr, pos);
    } else if (type == "Lynel") {
        return new Lynel(*player, pos, currMap);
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
        std::string id = ent["id"];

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

void Game::renderAttacks() {
    for (auto a: currMap->attacks) {
        if (!a->isActive()) continue;

        float screenX = a->getX() - camera.x;
        float screenY = a->getY() - camera.y;
        
        if (screenX + 64 > 0 && screenX < MAX_WIDTH && screenY + 64 > 0 && screenY < MAX_HEIGHT) {
            SDL_FRect dstrect = {screenX, screenY, 64, 64};
            SDL_FRect srcrect = {
                static_cast<float>(a->anim.frame) * 16,
                static_cast<float>(a->anim.row) * 16,
                16, 16
            };

            SDL_Texture *t = IMG_LoadTexture(renderer, (a->anim.filepath).c_str());
            SDL_RenderTexture(renderer, t, &srcrect, &dstrect);
            SDL_DestroyTexture(t);
        }
    }
    currMap->refreshAttacks();
}

void Game::renderEntities() {
    for (auto* e : currMap->entities) {
        if (!e->isActive()) continue;
        
        float screenX = e->getX() - camera.x;
        float screenY = e->getY() - camera.y;
        
        if (screenX + 64 > 0 && screenX < MAX_WIDTH && screenY + 64 > 0 && screenY < MAX_HEIGHT) {
            SDL_FRect dstrect = {screenX, screenY, e->anim.width * 4, e->anim.height * 4};
            SDL_FRect srcrect = {
                static_cast<float>(e->anim.frame) * e->anim.width,
                static_cast<float>(e->anim.row) * e->anim.height,
                e->anim.width,
                e->anim.height
            };

            SDL_Texture *t = IMG_LoadTexture(renderer, (e->anim.filepath).c_str());
            SDL_RenderTexture(renderer, t, &srcrect, &dstrect);
            SDL_DestroyTexture(t);
        }
    }
}

void Game::renderPlayer() {
    float screenX = player->getX() - camera.x;
    float screenY = player->getY() - camera.y;

    SDL_FRect srcrect = {
        static_cast<float>(player->anim.frame) * player->anim.width,
        static_cast<float>(player->anim.row) * player->anim.height,
        player->anim.width, player->anim.height
    };

    SDL_FRect dstrect;
    if (player->anim.height == 16) {
        dstrect.x = screenX;
        dstrect.y = screenY;
        dstrect.w = player->anim.width  * 4;
        dstrect.h = player->anim.height * 4;
    } else if (player->anim.height == 32) {
        dstrect.x = screenX;
        dstrect.y = screenY - 64;
        dstrect.w = player->anim.width  * 4;
        dstrect.h = player->anim.height * 4;
    }

    SDL_Texture *t = IMG_LoadTexture(renderer, (player->anim.filepath).c_str());
    SDL_RenderTexture(renderer, t, &srcrect, &dstrect);
    SDL_DestroyTexture(t);
}

void Game::renderDialogue() {
    std::string line = dialogueMgr.getLine();

    SDL_Surface* text = TTF_RenderText_Blended(font, line.c_str(), 0, {255, 255, 255, 255});
    if (!text) return;

    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, text);
    SDL_DestroySurface(text);
    if (!tex) return;
    
    SDL_FRect textRect;
    SDL_GetTextureSize(tex, &textRect.w, &textRect.h);

    SDL_FRect textbox = { 
        32,
        MAX_HEIGHT - 100,
        MAX_WIDTH - 64,
        64
    };

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
    SDL_RenderFillRect(renderer, &textbox);

    SDL_FRect renderRect = {
        textbox.x + (textbox.w - textRect.w) / 2,
        textbox.y + (textbox.h - textRect.h) / 2,
        textRect.w,
        textRect.h
    };

    SDL_RenderTexture(renderer, tex, NULL, &renderRect);
    SDL_DestroyTexture(tex);
}

void Game::render() {
    SDL_RenderClear(renderer);
    switch (state) {
        case TITLE:
            SDL_RenderTexture(renderer, title, NULL, NULL);
            break;
        case PLAY:
            renderMap();
            renderAttacks();
            renderEntities();
            renderPlayer();
            if (dialogueMgr.isActive()) { renderDialogue(); }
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
