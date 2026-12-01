#pragma once

#include <string>
#include <source_location>

class Logger
{
private:
    static std::string CurrentDate();

public:
    Logger() {};
    ~Logger() = default;

    static void Log(const std::string_view message);
    static void Error(const std::string_view message, std::source_location location = std::source_location::current());

};