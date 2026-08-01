#include "TerminalScreen.hpp"

#include <iostream>
#include <unistd.h>

TerminalScreen::TerminalScreen()
{
    if (!isatty(STDOUT_FILENO))
    {
        return;
    }

    active_ = true;

    std::cout
        << "\033[?1049h"  // Enter alternate screen buffer.
        << "\033[?25l"    // Hide cursor.
        << "\033[2J"      // Clear alternate screen.
        << "\033[H"       // Move cursor to top-left.
        << std::flush;
}

TerminalScreen::~TerminalScreen()
{
    if (!active_)
    {
        return;
    }

    std::cout
        << "\033[?25h"    // Show cursor.
        << "\033[?1049l"  // Restore original terminal screen.
        << std::flush;
}

void TerminalScreen::moveCursorHome() const
{
    if (active_)
    {
        std::cout << "\033[H";
    }
}