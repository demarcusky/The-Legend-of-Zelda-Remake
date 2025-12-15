#include <SDL3/SDL_rect.h>

enum Direction {UP, DOWN, LEFT, RIGHT};

class Player {
public:
    SDL_Texture *tex;

    int getPosX() {
        return pos.x;
    }

    int getPosY() {
        return pos.y;
    }

    void move(Direction dir) {
        switch (dir) {
            case UP:
                pos.y--;
                break;
            case DOWN:
                pos.y++;
                break;
            case LEFT:
                pos.x--;
                break;
            case RIGHT:
                pos.x++;
                break;
        }
    }

    // void attack();
private:
    SDL_FPoint pos = {4, 6};
    // inventory
    // hearts
    // magic
    // etc
};