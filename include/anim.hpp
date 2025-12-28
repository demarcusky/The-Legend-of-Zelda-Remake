#pragma once

#include <SDL3_image/SDL_image.h>
#include <unordered_map>
#include <string>

struct AnimState {
    bool isAnimating;

    int row;
    int frame;
    int totalFrames;
    std::string filepath;
    float width;
    float height;
    
    std::unordered_map<int, float> fTimes;
    float timer = 0.0f;

    // Step to next frame in animation
    void step (float dt) {
        if (isAnimating) {
            timer += dt;
            while (timer >= fTimes[frame]) {
                timer -= fTimes[frame];
                frame = (frame + 1);
                if (frame >= totalFrames) {
                    isAnimating = false;
                    frame = 0;
                }
            }
        }
    }
};
