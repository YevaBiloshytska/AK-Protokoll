#include "AkProtocol.hpp"
#include "TransmissionChannel.hpp"
#include "VehicleModel.hpp"
#include "WheelRotation.hpp"
#include "WheelSensorSimulator.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <string>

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

void testVehicleModel()
{
    VehicleModel vehicle;

    vehicle.accelerate();
    vehicle.update(1.0);

    assert(vehicle.state().speedKmh > 0.0);
    assert(
        vehicle.state().motionMode ==
        MotionMode::Accelerating
    );

    const double acceleratedSpeed =
        vehicle.state().speedKmh;

    vehicle.brake();
    vehicle.update(0.5);

    assert(
        vehicle.state().speedKmh <
        acceleratedSpeed
    );

    vehicle.stop();
    vehicle.update(10.0);

    assert(vehicle.state().speedKmh == 0.0);
    assert(
        vehicle.state().motionMode ==
        MotionMode::Stopped
    );
}

void testWheelRotation()
{
    WheelRotationModel wheel;

    const WheelRotationState stopped =
        wheel.calculate(0.0);

    assert(stopped.wheelRpm == 0.0);
    assert(stopped.angularVelocityRadPerSec == 0.0);

    const WheelRotationState moving =
        wheel.calculate(36.0);

    assert(moving.wheelRpm > 0.0);
    assert(moving.angularVelocityRadPerSec > 0.0);
}

void testNormalSensorOutput()
{
    WheelRotationModel wheel;
    WheelSensorSimulator sensor;

    const WheelRotationState rotation =
        wheel.calculate(50.0);

    const SensorConditions conditions;

    const SensorOutput output =
        sensor.update(rotation, conditions);

    assert(output.signalPresent);
    assert(output.signalValid);
    assert(output.status == SensorStatus::Ok);
    assert(output.measuredWheelRpm > 0.0);
    assert(output.signalFrequencyHz > 0.0);
}

void testNormalFrame()
{
    WheelRotationModel wheel;
    WheelSensorSimulator sensor;
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    const WheelRotationState rotation =
        wheel.calculate(50.0);

    const SensorConditions conditions;

    const SensorOutput output =
        sensor.update(rotation, conditions);

    const AkFrame frame =
        encoder.encode(output, 0);

    const EcuResult result =
        decoder.decode(frame);

    assert(result.frameReceived);
    assert(result.frameValid);
    assert(result.sensorPresent);
    assert(result.hasValidMeasurement);

    assert(result.sensorStatus == SensorStatus::Ok);
    assert(result.ecuStatus == EcuStatus::Normal);
    assert(result.frameCounter == 0);

    assert(
        approximatelyEqual(
            result.decodedWheelRpm,
            rotation.wheelRpm
        )
    );

    assert(result.diagnostic == "Normal operation");
}

void testWireBreak()
{
    WheelSensorSimulator sensor;
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    SensorConditions conditions;
    conditions.wireBroken = true;

    const SensorOutput output =
        sensor.update(
            WheelRotationState{100.0, 0.0},
            conditions
        );

    assert(!output.signalPresent);
    assert(!output.signalValid);
    assert(
        output.status ==
        SensorStatus::WireBroken
    );

    assert(output.measuredWheelRpm == 0.0);
    assert(output.signalFrequencyHz == 0.0);

    const AkFrame frame =
        encoder.encode(output, 0);

    const EcuResult result =
        decoder.decode(frame);

    assert(result.frameReceived);
    assert(result.frameValid);
    assert(!result.sensorPresent);
    assert(!result.hasValidMeasurement);

    assert(
        result.sensorStatus ==
        SensorStatus::WireBroken
    );

    assert(
        result.ecuStatus ==
        EcuStatus::SensorFault
    );

    assert(
        result.diagnostic ==
        "No sensor signal: possible wire break"
    );
}

void testShortCircuit()
{
    WheelSensorSimulator sensor;
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    SensorConditions conditions;
    conditions.shortCircuit = true;

    const SensorOutput output =
        sensor.update(
            WheelRotationState{100.0, 0.0},
            conditions
        );

    assert(!output.signalPresent);
    assert(!output.signalValid);
    assert(
        output.status ==
        SensorStatus::ShortCircuit
    );

    const AkFrame frame =
        encoder.encode(output, 0);

    const EcuResult result =
        decoder.decode(frame);

    assert(result.frameReceived);
    assert(result.frameValid);
    assert(!result.sensorPresent);
    assert(!result.hasValidMeasurement);

    assert(
        result.sensorStatus ==
        SensorStatus::ShortCircuit
    );

    assert(
        result.ecuStatus ==
        EcuStatus::SensorFault
    );

    assert(
        result.diagnostic ==
        "Sensor circuit short detected"
    );
}

void testUndervoltage()
{
    WheelSensorSimulator sensor;
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    SensorConditions conditions;
    conditions.supplyVoltage = 6.0;

    const SensorOutput output =
        sensor.update(
            WheelRotationState{100.0, 0.0},
            conditions
        );

    assert(output.signalPresent);
    assert(!output.signalValid);
    assert(
        output.status ==
        SensorStatus::Undervoltage
    );

    const AkFrame frame =
        encoder.encode(output, 0);

    const EcuResult result =
        decoder.decode(frame);

    assert(result.frameReceived);
    assert(result.frameValid);
    assert(result.sensorPresent);
    assert(!result.hasValidMeasurement);

    assert(
        result.sensorStatus ==
        SensorStatus::Undervoltage
    );

    assert(
        result.ecuStatus ==
        EcuStatus::SensorFault
    );

    assert(
        result.diagnostic ==
        "Sensor supply voltage is below operating range"
    );
}

void testOvertemperature()
{
    WheelSensorSimulator sensor;
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    SensorConditions conditions;
    conditions.temperatureCelsius = 130.0;

    const SensorOutput output =
        sensor.update(
            WheelRotationState{100.0, 0.0},
            conditions
        );

    assert(output.signalPresent);
    assert(!output.signalValid);

    assert(
        output.status ==
        SensorStatus::Overtemperature
    );

    const AkFrame frame =
        encoder.encode(output, 0);

    const EcuResult result =
        decoder.decode(frame);

    assert(result.frameReceived);
    assert(result.frameValid);
    assert(result.sensorPresent);
    assert(!result.hasValidMeasurement);

    assert(
        result.sensorStatus ==
        SensorStatus::Overtemperature
    );

    assert(
        result.ecuStatus ==
        EcuStatus::SensorFault
    );

    assert(
        result.diagnostic ==
        "Sensor temperature exceeds allowed limit"
    );
}

void testLargeAirGap()
{
    WheelSensorSimulator sensor;
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    SensorConditions conditions;
    conditions.airGapMm = 4.0;

    const SensorOutput output =
        sensor.update(
            WheelRotationState{100.0, 0.0},
            conditions
        );

    assert(output.signalPresent);
    assert(!output.signalValid);

    assert(
        output.status ==
        SensorStatus::AirGapTooLarge
    );

    const AkFrame frame =
        encoder.encode(output, 0);

    const EcuResult result =
        decoder.decode(frame);

    assert(result.frameReceived);
    assert(result.frameValid);
    assert(result.sensorPresent);
    assert(!result.hasValidMeasurement);

    assert(
        result.sensorStatus ==
        SensorStatus::AirGapTooLarge
    );

    assert(
        result.ecuStatus ==
        EcuStatus::SensorFault
    );

    assert(
        result.diagnostic ==
        "Air gap is too large for reliable measurement"
    );
}

void testWeakSignal()
{
    WheelSensorSimulator sensor;
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    SensorConditions conditions;
    conditions.weakMagneticSignal = true;

    const SensorOutput output =
        sensor.update(
            WheelRotationState{100.0, 0.0},
            conditions
        );

    assert(output.signalPresent);
    assert(!output.signalValid);

    assert(
        output.status ==
        SensorStatus::WeakSignal
    );

    const AkFrame frame =
        encoder.encode(output, 0);

    const EcuResult result =
        decoder.decode(frame);

    assert(result.frameReceived);
    assert(result.frameValid);
    assert(result.sensorPresent);
    assert(!result.hasValidMeasurement);

    assert(
        result.sensorStatus ==
        SensorStatus::WeakSignal
    );

    assert(
        result.ecuStatus ==
        EcuStatus::SensorFault
    );

    assert(
        result.diagnostic ==
        "Magnetic signal is too weak"
    );
}

void testMissingFrame()
{
    AkProtocolDecoder decoder;

    const EcuResult result =
        decoder.missingFrame();

    assert(!result.frameReceived);
    assert(!result.frameValid);

    assert(
        result.ecuStatus ==
        EcuStatus::NoMessage
    );

    assert(
        result.diagnostic ==
        "Expected frame was not received; "
        "last valid RPM retained"
    );
}

void testCorruptedFrame()
{
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    SensorOutput output;
    output.signalPresent = true;
    output.signalValid = true;
    output.status = SensorStatus::Ok;
    output.measuredWheelRpm = 100.0;

    AkFrame frame =
        encoder.encode(output, 0);

    frame.bytes[3] ^= 0x01U;

    const EcuResult result =
        decoder.decode(frame);

    assert(result.frameReceived);
    assert(!result.frameValid);

    assert(
        result.ecuStatus ==
        EcuStatus::InvalidChecksum
    );

    assert(
        result.diagnostic ==
        "Checksum mismatch"
    );
}

void testTransmissionDrop()
{
    TransmissionChannel channel;
    TransmissionFaults faults;

    AkFrame frame;
    frame.bytes[0] = 0xA5U;

    faults.dropNextFrame = true;

    const TransmissionResult result =
        channel.transmit(frame, faults);

    assert(!result.frameDelivered);
    assert(!faults.dropNextFrame);
}

void testTransmissionCorruption()
{
    TransmissionChannel channel;
    TransmissionFaults faults;

    AkFrame frame;
    frame.bytes[3] = 0x20U;

    faults.corruptNextFrame = true;

    const TransmissionResult result =
        channel.transmit(frame, faults);

    assert(result.frameDelivered);
    assert(!faults.corruptNextFrame);

    assert(
        result.frame.bytes[3] ==
        static_cast<std::uint8_t>(0x20U ^ 0x01U)
    );
}

void testCounterMismatch()
{
    AkProtocolEncoder encoder;
    AkProtocolDecoder decoder;

    SensorOutput output;
    output.signalPresent = true;
    output.signalValid = true;
    output.status = SensorStatus::Ok;
    output.measuredWheelRpm = 100.0;

    const AkFrame firstFrame =
        encoder.encode(output, 10);

    const EcuResult firstResult =
        decoder.decode(firstFrame);

    assert(firstResult.frameValid);

    const AkFrame skippedFrame =
        encoder.encode(output, 12);

    const EcuResult secondResult =
        decoder.decode(skippedFrame);

    assert(secondResult.frameReceived);
    assert(!secondResult.frameValid);

    assert(
        secondResult.ecuStatus ==
        EcuStatus::CounterMismatch
    );

    assert(
        secondResult.diagnostic ==
        "Frame counter mismatch"
    );
}
}

int main()
{
    testVehicleModel();
    testWheelRotation();

    testNormalSensorOutput();
    testNormalFrame();

    testWireBreak();
    testShortCircuit();
    testUndervoltage();
    testOvertemperature();
    testLargeAirGap();
    testWeakSignal();

    testMissingFrame();
    testCorruptedFrame();

    testTransmissionDrop();
    testTransmissionCorruption();

    testCounterMismatch();

    std::cout << "All tests passed.\n";
    return 0;
}