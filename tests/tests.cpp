#include "AkProtocol.hpp"
#include "TransmissionChannel.hpp"
#include "VehicleModel.hpp"
#include "WheelRotation.hpp"
#include "WheelSensorSimulator.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

namespace
{
bool approximatelyEqual(
    double left,
    double right,
    double tolerance = 0.1
)
{
    return std::fabs(left - right) <= tolerance;
}
}

int main()
{
    {
        VehicleModel vehicle;
        vehicle.accelerate();
        vehicle.update(1.0);
        assert(vehicle.state().speedKmh > 0.0);

        const double acceleratedSpeed = vehicle.state().speedKmh;
        vehicle.brake();
        vehicle.update(0.5);
        assert(vehicle.state().speedKmh < acceleratedSpeed);

        vehicle.stop();
        vehicle.update(10.0);
        assert(vehicle.state().speedKmh == 0.0);
    }

    {
        WheelRotationModel wheel;
        assert(wheel.calculate(0.0).wheelRpm == 0.0);
        assert(wheel.calculate(36.0).wheelRpm > 0.0);
    }

    {
        WheelRotationModel wheel;
        WheelSensorSimulator sensor;
        const auto rotation = wheel.calculate(50.0);

        SensorConditions normal;
        const auto output = sensor.update(rotation, normal);
        assert(output.signalValid);

        AkProtocolEncoder encoder;
        AkProtocolDecoder decoder;
        const AkFrame frame = encoder.encode(output, 0);
        const EcuResult result = decoder.decode(frame);

        assert(result.frameValid);
        assert(approximatelyEqual(
            result.decodedWheelRpm,
            rotation.wheelRpm
        ));
    }

    {
        WheelSensorSimulator sensor;
        SensorConditions conditions;
        conditions.wireBroken = true;

        const auto output =
            sensor.update(WheelRotationState{100.0, 0.0}, conditions);

        assert(!output.signalPresent);
        assert(!output.signalValid);
    }

    {
        AkProtocolEncoder encoder;
        AkProtocolDecoder decoder;
        SensorOutput output;
        output.measuredWheelRpm = 100.0;

        AkFrame frame = encoder.encode(output, 0);
        frame.bytes[3] ^= 0x01U;

        const EcuResult result = decoder.decode(frame);
        assert(!result.frameValid);
        assert(result.ecuStatus == EcuStatus::InvalidChecksum);
    }

    std::cout << "All tests passed.\n";
    return 0;
}
