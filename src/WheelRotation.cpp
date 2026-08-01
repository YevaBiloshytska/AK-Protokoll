#include "WheelRotation.hpp"

#include <cmath>
#include <stdexcept>

WheelRotationModel::WheelRotationModel(WheelConfig config)
    : config_(config)
{
    if (config_.radiusM <= 0.0)
    {
        throw std::invalid_argument("Wheel radius must be positive.");
    }
}

WheelRotationState WheelRotationModel::calculate(
    double vehicleSpeedKmh
) const
{
    constexpr double pi = 3.14159265358979323846;

    const double speedMps = vehicleSpeedKmh / 3.6;
    const double circumferenceM = 2.0 * pi * config_.radiusM;
    const double rotationsPerSecond = speedMps / circumferenceM;

    WheelRotationState result;
    result.wheelRpm = rotationsPerSecond * 60.0;
    result.angularVelocityRadPerSec =
        rotationsPerSecond * 2.0 * pi;

    return result;
}

const WheelConfig& WheelRotationModel::config() const
{
    return config_;
}
