#include <SDL3_image/SDL_image.h>

struct AnimState {
    bool isAnimating;
    int row;
    int frame;
    int totalFrames;
    std::string filepath;
    float frameDuration = 0.1f;
    float timer = 0.0f;

    // function to step to next frame in animation
    // returns 1 if successfully stepped
    // return 0 if entitiy is not currently animated
    void step (float dt) {
        if (isAnimating) {
            timer += dt;
            while (timer >= frameDuration) {
                timer -= frameDuration;
                frame = (frame + 1);
                if (frame >= totalFrames) {
                    isAnimating = false;
                    frame = totalFrames - 1;
                }
            }
        }
    }
};
