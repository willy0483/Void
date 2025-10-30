#pragma once

#include "SDLState.h"

class Game
{
private:
    bool isRunning;

public:

    Game();

    void Run();
    bool Initialize(SDLState& state);
    void Cleanup(SDLState& state);

    bool GetIsRunning() const { return isRunning; }
};
