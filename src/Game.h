#pragma once

class Game
{

private:
    bool IsRunning;

    bool Init();

    void processInputs();
    void update();
    void Draw();

public:
    Game();
    ~Game();

    void Run();
};