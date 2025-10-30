#include "Game.h"

#include <SDL3_image/SDL_image.h>

Game::Game()
    : isRunning{ true }
{

}

void Game::Run()
{
    SDLState state;

    if(!Initialize(state))
    {
        isRunning = false;
        Cleanup(state);
        SDL_Quit();
        return;
    }

    SDL_Texture *idleTex = IMG_LoadTexture(state.renderer, "../assets/idle.png");
    SDL_SetTextureScaleMode(idleTex, SDL_SCALEMODE_NEAREST);


    // remove later
    float playerX = 0.0f;
    const float floor = state.logH;


    while(GetIsRunning())
    {
        SDL_Event event{ 0 };
        while(SDL_PollEvent(&event))
        {
            switch (event.type) 
            {
                case SDL_EVENT_QUIT:
                    {
                        isRunning = false;
                        break;
                    }
                case SDL_EVENT_WINDOW_RESIZED:
                    {
                        state.width = event.window.data1;
                        state.height = event.window.data2;
                        break;
                    }
            }
        }

        // Perform drawing commands
        SDL_SetRenderDrawColor(state.renderer, 20, 10, 30, 255);
        SDL_RenderClear(state.renderer);

        const float spirteSize = 32.0f;
        SDL_FRect src{
            .x = 0,
            .y = 0,
            .w = spirteSize,
            .h = spirteSize,
        };

        SDL_FRect dst{
            .x = playerX,
            .y = floor - spirteSize,
            .w = spirteSize,
            .h = spirteSize,            
        };

        SDL_RenderTexture(state.renderer, idleTex, &src, &dst);

        // Swap buffers and present
        SDL_RenderPresent(state.renderer); 
    }
    
    if(idleTex)
    {
        SDL_DestroyTexture(idleTex);
    }

    Cleanup(state);
    SDL_Quit();
}


bool Game::Initialize(SDLState& state)
{
    bool initSuccess = true;

    // Initialize SDL3
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error initializing SDL3", nullptr);
        initSuccess = false;
    }

    // Create window
    state.window = SDL_CreateWindow("Void", state.width, state.height, SDL_WINDOW_RESIZABLE);
    if(!state.window)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error creating window", nullptr);
        initSuccess = false;
    }

    // Create renderer
    state.renderer = SDL_CreateRenderer(state.window, nullptr);
    if(!state.renderer)
    {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Error creating renderer", state.window);
        initSuccess = false;
    }

    // Config presentation
    SDL_SetRenderLogicalPresentation(state.renderer, state.logW, state.logH, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return initSuccess;
}

void Game::Cleanup(SDLState& state)
{
    if(state.renderer)
    {
        SDL_DestroyRenderer(state.renderer);
    }

    if(state.window)
    {
        SDL_DestroyWindow(state.window);
    }
}
