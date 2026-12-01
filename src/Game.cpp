#include "Game.h"
#include <iostream>

bool Game::Init()
{
    return true;
}

void Game::processInputs() 
{
    std::cout << "Process Inputs\n";
}

void Game::update()
{
    std::cout << "Update\n";
}

void Game::Draw() 
{
    std::cout << "Draw\n";
}

Game::Game()
     :IsRunning(true)
{}

Game::~Game() 
{}

void Game::Run() 
{
    if (!Init())
    {
        IsRunning = false;
    }

    while (IsRunning)
    {

        processInputs();
        update();
        Draw();
    }
    std::cout << "Bye Bye\n";
}
