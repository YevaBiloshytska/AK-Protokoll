#pragma once

#include <array>
#include <cstdint>
#include <string>

enum class MotionMode
{
    Accelerating,
    Cruising,
    Braking,
    Stopping,
    Stopped
};

struct VehicleState
{
    double speedKmh{0.0};
    double accelerationMps2{0.0};
    MotionMode motionMode{MotionMode::Stopped};
};

struct WheelConfig
{
    double radiusM{0.33};
};

struct WheelRotationState
{
    double wheelRpm{0.0};
    double angularVelocityRadPerSec{0.0};
};

struct SensorConditions
{
    double supplyVoltage{12.0};
    double temperatureCelsius{30.0};
    double airGapMm{1.0};

    bool wireBroken{false};
    bool shortCircuit{false};
    bool weakMagneticSignal{false};
};

enum class SensorStatus : std::uint8_t
{
    Ok = 0,
    Undervoltage = 1,
    Overtemperature = 2,
    AirGapTooLarge = 3,
    WireBroken = 4,
    ShortCircuit = 5,
    WeakSignal = 6
};

struct SensorOutput
{
    double measuredWheelRpm{0.0};
    double signalFrequencyHz{0.0};

    bool signalPresent{true};
    bool signalValid{true};
    SensorStatus status{SensorStatus::Ok};
};

struct AkFrame
{
    std::array<std::uint8_t, 8> bytes{};
};

struct TransmissionResult
{
    bool frameDelivered{false};
    AkFrame frame{};
};

enum class EcuStatus
{
    Normal,
    NoMessage,
    InvalidSync,
    InvalidChecksum,
    CounterMismatch,
    SensorFault
};

struct EcuResult
{
    double decodedWheelRpm{0.0};
    bool frameValid{false};
    bool hasValidMeasurement{false};
    bool frameReceived{false};
    bool sensorPresent{false};
    std::uint8_t frameCounter{0};
    SensorStatus sensorStatus{SensorStatus::Ok};
    EcuStatus ecuStatus{EcuStatus::NoMessage};
    std::string diagnostic{"No message received"};
};
