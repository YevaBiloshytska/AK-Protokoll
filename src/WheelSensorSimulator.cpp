#include "WheelSensorSimulator.hpp"

WheelSensorSimulator::WheelSensorSimulator(SensorConfig config)
    : config_(config)
{
}

SensorOutput WheelSensorSimulator::update(
    const WheelRotationState& rotation,
    const SensorConditions& conditions
) const
{
    SensorOutput output;
    output.measuredWheelRpm = rotation.wheelRpm;
    output.signalFrequencyHz =
        (rotation.wheelRpm / 60.0) *
        static_cast<double>(config_.magneticPolePairs);

    if (conditions.wireBroken)
    {
        output.signalPresent = false;
        output.signalValid = false;
        output.status = SensorStatus::WireBroken;
        output.measuredWheelRpm = 0.0;
        output.signalFrequencyHz = 0.0;
        return output;
    }

    if (conditions.shortCircuit)
    {
        output.signalPresent = false;
        output.signalValid = false;
        output.status = SensorStatus::ShortCircuit;
        output.measuredWheelRpm = 0.0;
        output.signalFrequencyHz = 0.0;
        return output;
    }

    if (conditions.supplyVoltage < config_.minimumSupplyVoltage)
    {
        output.signalValid = false;
        output.status = SensorStatus::Undervoltage;
        return output;
    }

    if (conditions.temperatureCelsius >
        config_.maximumTemperatureCelsius)
    {
        output.signalValid = false;
        output.status = SensorStatus::Overtemperature;
        return output;
    }

    if (conditions.airGapMm > config_.maximumAirGapMm)
    {
        output.signalValid = false;
        output.status = SensorStatus::AirGapTooLarge;
        return output;
    }

    if (conditions.weakMagneticSignal)
    {
        output.signalValid = false;
        output.status = SensorStatus::WeakSignal;
        return output;
    }

    output.signalPresent = true;
    output.signalValid = true;
    output.status = SensorStatus::Ok;
    return output;
}
