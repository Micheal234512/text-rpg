#include "Game.h"
#include <iostream>
#include "Logger.h"

bool Game::Init()
{
    try
    {
        m_pConsole = std::make_unique<Console>();
    }
    catch (const std::exception& e)
    {
        std::string error = e.what();
        TRPG_ERROR(error);
        return false;
    }

    return true;
}    

void Game::processInputs() 
{
}

void Game::update()
{
}

void Game::Draw() 
{
    m_pConsole->write(10, 10, L"Hello World!", WHITE);
    m_pConsole->Draw();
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
