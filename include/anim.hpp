#include <SDL3_image/SDL_image.h>

struct AnimState {
    bool isAnimating;
    int row;
    int frame;
    int totalFrames;
    std::string sheet;
    float frameDuration = 0.1f;
    float timer = 0.0f;
};