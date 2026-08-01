#pragma once

#include "Types.hpp"

class WheelRotationModel
{
public:
    explicit WheelRotationModel(WheelConfig config = {});

    WheelRotationState calculate(double vehicleSpeedKmh) const;
    const WheelConfig& config() const;

private:
    WheelConfig config_;
};
