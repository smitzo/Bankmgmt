#pragma once
#include <iostream>
#include <cstdlib>
#include <chrono>
#include <thread>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
inline int _getch()
{
    termios old_state{};
    const bool terminal = isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &old_state) == 0;
    if (terminal) {
        termios state = old_state;
        state.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &state);
    }
    int ch = std::cin.get();
    if (terminal) tcsetattr(STDIN_FILENO, TCSANOW, &old_state);
    return ch == '\n' ? '\r' : ch;
}
inline void _putch(int ch) { std::cout.put(static_cast<char>(ch)); }
inline void Sleep(unsigned milliseconds)
{
    if (!std::getenv("BANKMGMT_NO_DELAY"))
        std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
#endif
inline void clear_screen()
{
#ifdef _WIN32
    std::system("cls");
#else
    if (isatty(STDOUT_FILENO)) std::cout << "\033[2J\033[H";
#endif
}
