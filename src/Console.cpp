#include "Console.h"
#include <cstdlib>
#include <iostream>

#ifndef _WIN32
#include <termios.h>
#include <unistd.h>

// Waits for one keypress on the terminal. Reads fd 0 directly instead of
// going through cin: after `cin >> x` a '\n' is often still buffered in cin,
// which would make a cin-based wait return immediately.
static void waitForKey()
{
    struct termios saved;
    bool isTerminal = tcgetattr(STDIN_FILENO, &saved) == 0;
    if (isTerminal) {
        struct termios raw = saved;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = 1;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }
    char c;
    ssize_t n = read(STDIN_FILENO, &c, 1);
    (void)n; // EOF (e.g. piped input) just means "continue"
    if (isTerminal) tcsetattr(STDIN_FILENO, TCSANOW, &saved);
}
#endif

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen()
{
#ifdef _WIN32
    system("pause");
#else
    std::cout << "Press any key to continue . . ." << std::flush;
    waitForKey();
    std::cout << std::endl;
#endif
}
