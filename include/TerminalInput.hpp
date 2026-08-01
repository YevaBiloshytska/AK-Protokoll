#pragma once

class TerminalInput
{
public:
    TerminalInput();
    ~TerminalInput();

    TerminalInput(const TerminalInput&) = delete;
    TerminalInput& operator=(const TerminalInput&) = delete;

    bool hasKey() const;
    char readKey() const;

private:
    bool active_{false};
    int oldFlags_{0};

    struct TermiosStorage;
    TermiosStorage* storage_{nullptr};
};
