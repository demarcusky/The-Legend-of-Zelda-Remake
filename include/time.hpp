#pragma once

#include <cstdint>
#include <cmath>
#include <SDL3/SDL_timer.h>

inline float getDeltaTime() {
    static uint64_t lastTime = SDL_GetPerformanceCounter();
    uint64_t currentTime = SDL_GetPerformanceCounter();
    float dt = (currentTime - lastTime) / (float)SDL_GetPerformanceFrequency();
    lastTime = currentTime;
    return dt;  // Clamp if needed: return std::min(dt, 0.05f);
}
