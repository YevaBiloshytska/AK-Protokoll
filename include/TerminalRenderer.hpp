#pragma once

#include <string>

class TerminalRenderer
{
public:
    TerminalRenderer();
    ~TerminalRenderer();

    TerminalRenderer(const TerminalRenderer&) = delete;
    TerminalRenderer& operator=(const TerminalRenderer&) = delete;

    void draw(const std::string& screen) const;

    int width() const;
    int height() const;

private:
    bool active_{false};
};