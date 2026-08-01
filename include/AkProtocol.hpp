#pragma once

#include "Types.hpp"

class AkProtocolEncoder
{
public:
    AkFrame encode(
        const SensorOutput& sensorOutput,
        std::uint8_t frameCounter
    ) const;

private:
    static std::uint8_t calculateChecksum(const AkFrame& frame);
};

class AkProtocolDecoder
{
public:
    EcuResult decode(const AkFrame& frame);

    EcuResult missingFrame();

private:
    bool hasPreviousCounter_{false};
    std::uint8_t previousCounter_{0};
    EcuResult lastValidResult_{};

    static std::uint8_t calculateChecksum(const AkFrame& frame);
};
