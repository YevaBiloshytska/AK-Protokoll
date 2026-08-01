#pragma once

#include "Types.hpp"

#include <cstddef>
#include <string>

class ConsoleUI
{
public:
    std::string buildScreen(
        const VehicleState& vehicle,
        const WheelRotationState& wheel,
        const SensorConditions& conditions,
        const SensorOutput& sensor,
        const AkFrame& frame,
        const EcuResult& ecu,
        bool paused,
        bool faultMenuOpen,
        double carPosition,
        double roadPosition,
        double wheelRotation,
        int terminalWidth,
        int terminalHeight
    ) const;

private:
    static const char* motionModeText(MotionMode mode);
    static const char* sensorStatusText(SensorStatus status);
    static const char* ecuStatusText(EcuStatus status);

    static char wheelSymbol(double wheelRotation);

    static std::string movingRoadLine(
        const std::string& pattern,
        std::size_t width,
        double position
    );

    static std::string indentation(int width);
};