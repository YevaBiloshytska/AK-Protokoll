#include "TerminalInput.hpp"

#include <fcntl.h>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>

struct TerminalInput::TermiosStorage
{
    termios oldSettings{};
};

TerminalInput::TerminalInput()
    : storage_(new TermiosStorage)
{
    if (!isatty(STDIN_FILENO))
    {
        return;
    }

    if (tcgetattr(STDIN_FILENO, &storage_->oldSettings) != 0)
    {
        return;
    }

    termios raw = storage_->oldSettings;
    raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) != 0)
    {
        return;
    }

    oldFlags_ = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldFlags_ | O_NONBLOCK);
    active_ = true;
}

TerminalInput::~TerminalInput()
{
    if (active_)
    {
        tcsetattr(
            STDIN_FILENO,
            TCSANOW,
            &storage_->oldSettings
        );
        fcntl(STDIN_FILENO, F_SETFL, oldFlags_);
    }

    delete storage_;
}

bool TerminalInput::hasKey() const
{
    if (!active_)
    {
        return false;
    }

    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    timeval timeout{};
    return select(
        STDIN_FILENO + 1,
        &set,
        nullptr,
        nullptr,
        &timeout
    ) > 0;
}

char TerminalInput::readKey() const
{
    if (!active_)
    {
        return '\0';
    }

    char value = '\0';
    const ssize_t count = read(STDIN_FILENO, &value, 1);
    return count == 1 ? value : '\0';
}
