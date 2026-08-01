#pragma once

#include "Types.hpp"

struct VehicleConfig
{
    double accelerationMps2{2.0};
    double brakingMps2{3.0};
    double stoppingMps2{4.0};
    double maximumSpeedKmh{220.0};
};

class VehicleModel
{
public:
    explicit VehicleModel(VehicleConfig config = {});

    void accelerate();
    void brake();
    void cruise();
    void stop();
    void update(double deltaTimeSeconds);

    const VehicleState& state() const;

private:
    VehicleConfig config_;
    VehicleState state_;
};
