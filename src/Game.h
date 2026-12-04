#pragma once
#include "Console.h"

class Game
{

private:
    bool IsRunning;

    std::unique_ptr<Console> m_pConsole;

    bool Init();

    void processInputs();
    void update();
    void Draw();

public:
    Game();
    ~Game();

    void Run();
};