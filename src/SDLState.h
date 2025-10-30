#pragma once

#include <sdl3/sdl.h>

struct SDLState
{
    SDL_Window* window;
    SDL_Renderer* renderer;

    int width;
    int height;

    int logW;
    int logH;

    const bool* keys;

    SDLState()
        : window{ nullptr }
        , renderer{ nullptr }
        , width{ 1600 }
        , height{ 900 }
        , logW{ 640 }
        , logH{ 320 }
        , keys{ SDL_GetKeyboardState(nullptr) }
    {

    }
};
