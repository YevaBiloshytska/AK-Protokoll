#include "TerminalRenderer.hpp"

#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>

TerminalRenderer::TerminalRenderer()
{
    if (!isatty(STDOUT_FILENO))
    {
        return;
    }

    active_ = true;

    std::cout
        << "\033[?1049h"  // Open alternate screen buffer.
        << "\033[?25l"    // Hide cursor.
        << "\033[2J"      // Clear screen once.
        << "\033[H"       // Move cursor to top-left.
        << std::flush;
}

TerminalRenderer::~TerminalRenderer()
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

void TerminalRenderer::draw(
    const std::string& screen
) const
{
    if (!active_)
    {
        return;
    }

    std::cout
        << "\033[H"   // Move to top-left.
        << "\033[J"   // Erase the complete previous frame.
        << screen
        << std::flush;
}

int TerminalRenderer::width() const
{
    winsize terminalSize{};

    if (
        ioctl(
            STDOUT_FILENO,
            TIOCGWINSZ,
            &terminalSize
        ) == 0 &&
        terminalSize.ws_col > 0
    )
    {
        return static_cast<int>(terminalSize.ws_col);
    }

    return 120;
}

int TerminalRenderer::height() const
{
    winsize terminalSize{};

    if (
        ioctl(
            STDOUT_FILENO,
            TIOCGWINSZ,
            &terminalSize
        ) == 0 &&
        terminalSize.ws_row > 0
    )
    {
        return static_cast<int>(terminalSize.ws_row);
    }

    return 40;
}