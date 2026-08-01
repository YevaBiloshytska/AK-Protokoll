#pragma once

#include "Types.hpp"

struct SensorConfig
{
    unsigned int magneticPolePairs{48};

    double minimumSupplyVoltage{8.0};
    double maximumTemperatureCelsius{129.0};
    double maximumAirGapMm{2.5};
};

class WheelSensorSimulator
{
public:
    explicit WheelSensorSimulator(SensorConfig config = {});

    SensorOutput update(
        const WheelRotationState& rotation,
        const SensorConditions& conditions
    ) const;

private:
    SensorConfig config_;
};
