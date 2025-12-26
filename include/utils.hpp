#pragma once

#include <cstdint>
#include <cmath>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_rect.h>

inline float getDeltaTime() {
    static uint64_t lastTime = SDL_GetPerformanceCounter();
    uint64_t currentTime = SDL_GetPerformanceCounter();
    float dt = (currentTime - lastTime) / (float)SDL_GetPerformanceFrequency();
    lastTime = currentTime;
    return dt;
}

inline float lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline SDL_FPoint normalise(SDL_FPoint v) {
    float lenSq = v.x * v.x + v.y * v.y;
    if (lenSq == 0.0f) return SDL_FPoint{0.0f, 0.0f};

    float len = std::sqrt(lenSq);
    return SDL_FPoint{ v.x / len, v.y / len };
}