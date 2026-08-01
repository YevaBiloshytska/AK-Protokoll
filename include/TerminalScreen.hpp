#pragma once

class TerminalScreen
{
public:
    TerminalScreen();
    ~TerminalScreen();

    TerminalScreen(const TerminalScreen&) = delete;
    TerminalScreen& operator=(const TerminalScreen&) = delete;

    void moveCursorHome() const;

private:
    bool active_{false};
};