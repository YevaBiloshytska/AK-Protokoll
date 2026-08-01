#include "VehicleModel.hpp"

#include <algorithm>

namespace
{
double mpsToKmh(double value)
{
    return value * 3.6;
}
}

VehicleModel::VehicleModel(VehicleConfig config)
    : config_(config)
{
}

void VehicleModel::accelerate()
{
    state_.motionMode = MotionMode::Accelerating;
}

void VehicleModel::brake()
{
    state_.motionMode =
        state_.speedKmh > 0.0 ? MotionMode::Braking : MotionMode::Stopped;
}

void VehicleModel::cruise()
{
    state_.motionMode =
        state_.speedKmh > 0.0 ? MotionMode::Cruising : MotionMode::Stopped;
}

void VehicleModel::stop()
{
    state_.motionMode =
        state_.speedKmh > 0.0 ? MotionMode::Stopping : MotionMode::Stopped;
}

void VehicleModel::update(double deltaTimeSeconds)
{
    if (deltaTimeSeconds <= 0.0)
    {
        return;
    }

    switch (state_.motionMode)
    {
        case MotionMode::Accelerating:
            state_.accelerationMps2 = config_.accelerationMps2;
            break;
        case MotionMode::Braking:
            state_.accelerationMps2 = -config_.brakingMps2;
            break;
        case MotionMode::Stopping:
            state_.accelerationMps2 = -config_.stoppingMps2;
            break;
        case MotionMode::Cruising:
        case MotionMode::Stopped:
            state_.accelerationMps2 = 0.0;
            break;
    }

    state_.speedKmh +=
        mpsToKmh(state_.accelerationMps2 * deltaTimeSeconds);

    state_.speedKmh =
        std::clamp(state_.speedKmh, 0.0, config_.maximumSpeedKmh);

    if (state_.speedKmh <= 0.0)
    {
        state_.speedKmh = 0.0;
        state_.accelerationMps2 = 0.0;
        state_.motionMode = MotionMode::Stopped;
    }

    if (state_.speedKmh >= config_.maximumSpeedKmh &&
        state_.motionMode == MotionMode::Accelerating)
    {
        state_.accelerationMps2 = 0.0;
        state_.motionMode = MotionMode::Cruising;
    }
}

const VehicleState& VehicleModel::state() const
{
    return state_;
}
