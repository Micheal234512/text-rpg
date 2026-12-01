#include "Logger.h"
#include <chrono>
#include  <ctime>
#include "utilities/Colors.h"
#include <iostream>
#include <windows.h>

std::string Logger::CurrentDate()
{
    std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

    std::string output { 30, '\0' };
    std::strftime(&output[0], output.size(), "%Y-%m-%d %H:%M:%S", std::localtime(&now));

    return output;
}

void Logger::Log(const std::string_view message)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    setConsoleTextAttribute(hConsole, GREEN);
    std::cout << "LOG; " << CurrentDate() << " - " << message << std::endl;
    setConsoleTextAttribute(hConsole, WHITE);
}

void Logger::Error(const std::string_view message, std::source_location location)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    setConsoleTextAttribute(hConsole, RED);
    std::cout << "ERROR; " << CurrentDate() << " - " << message << "FILE: " << location.file_name() << " FUNCTION: " << location.function_name() << "LINE: " << location.line() << std::endl;
    setConsoleTextAttribute(hConsole, WHITE);
}