#include "Console.h"
#include "Logger.h"
#include <vector>

bool Console::SetTextColor(int size, int x, int y, HANDLE handle, WORD color)
{
    COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
    
    std::vector<WORD> write(size, color);

    DWORD written = 0;
    LPDWORD lpNumWritten = &written;

    if (!WriteConsoleOutputAttribute(handle, &write[0], size, pos, lpNumWritten))
    {
        TRPG_ERROR("Unable to change text color!");
        return false;
    }


    return true;
}

Console::Console()
    : m_pScreen{nullptr}
{
    // Initialize the screen buffer
    m_pScreen = std::make_unique<wchar_t[]>(BUFFER_SIZE);

    // Get a handle to the console window
    m_hConsoleWindow = GetConsoleWindow();

    if (!GetWindowRect(m_hConsoleWindow, &m_ConsoleWindowRect))
        throw("failed to get Console Window Rect when creating the Console object!");

    // Get the font size
    CONSOLE_FONT_INFO font_info;
    if (!GetCurrentConsoleFont(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &font_info))
        throw("failed to get Console Font when creating the Console object!");

    COORD font_size = GetConsoleFontSize(GetStdHandle(STD_OUTPUT_HANDLE), font_info.nFont);

    // Crate the screen buffer
    int actual_screen_x = SCREEN_WIDTH * font_size.X;
    int actual_screen_y = SCREEN_HEIGHT * font_size.Y;

    int pos_x= GetSystemMetrics(SM_CXSCREEN) / 2 - actual_screen_x / 2;
    int pos_y = GetSystemMetrics(SM_CYSCREEN) / 2 - actual_screen_y / 2;

    // Set the console window size and position
    if (!MoveWindow(m_hConsoleWindow, pos_x, pos_y, actual_screen_x, actual_screen_y, TRUE))
        throw("failed to set Console Window Size when creating the Console object!");

    // Create a console screen buffer
    m_hConsole = CreateConsoleScreenBuffer(
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        CONSOLE_TEXTMODE_BUFFER,
        NULL
    );

    if (!m_hConsole)
        throw("failed to create Console Screen Buffer!");

    // Clear the screen buffer (only after m_hConsole exists)
    ClearBuffer();
    
    // Set the buffer to be active!
    if (!SetConsoleActiveScreenBuffer(m_hConsole))
        throw("failed to set Console Active Screen Buffer!");

    // Hide the console cursor
    if (!ShowConsoleCursor(false))
        throw("failed to hide the console cursor!");

}   
Console::~Console()
{
}

void Console::ClearBuffer()
{
    // set all the values of the buffer to an empty space
    for(int i=0; i < BUFFER_SIZE; i++)
    {
        m_pScreen[i] = L' ';
    }

    // Reset all the buffer colors to white (once, after the loop)
    SetTextColor(BUFFER_SIZE, 0, 0, m_hConsole, WHITE);
}
void Console::write(int x, int y, const std::wstring &text, WORD color)
{
    SetTextColor(text.size(), x, y, m_hConsole, color);
    int pos = y * SCREEN_WIDTH + x;
    swprintf(&m_pScreen[pos], BUFFER_SIZE - pos, L"%ls", text.c_str());
    
}

void Console::Draw() {
    // Handle all console drawing
    WriteConsoleOutputCharacterW(m_hConsole, m_pScreen.get(), BUFFER_SIZE, {0, 0}, &m_ByteWritten);
}

bool Console::ShowConsoleCursor(bool show)
{
    CONSOLE_CURSOR_INFO cursorinfo;
    if (!GetConsoleCursorInfo(m_hConsole, &cursorinfo))
    {
        TRPG_ERROR("Failed to get the cursor info!");
        return false;
    }
    cursorinfo.bVisible = show;

    return SetConsoleCursorInfo(m_hConsole, &cursorinfo);
}