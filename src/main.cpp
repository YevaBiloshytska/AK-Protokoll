#include "SimulationEngine.hpp"

#include <exception>
#include <iostream>

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    try
    {
        SimulationEngine simulation;
        simulation.run();
    }
    catch (const std::exception& exception)
    {
        std::cerr
            << "Fatal error: "
            << exception.what()
            << '\n';

        return 1;
    }

    return 0;
}