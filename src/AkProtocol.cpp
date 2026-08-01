#include "AkProtocol.hpp"

#include <algorithm>
#include <cmath>

namespace
{
constexpr std::uint8_t syncByte = 0xA5;
constexpr double rpmScale = 10.0;

std::uint16_t encodeRpm(double rpm)
{
    const double scaled = std::round(rpm * rpmScale);
    const double clamped = std::clamp(scaled, 0.0, 65535.0);
    return static_cast<std::uint16_t>(clamped);
}
}

std::uint8_t AkProtocolEncoder::calculateChecksum(
    const AkFrame& frame
)
{
    std::uint8_t checksum = 0;

    for (std::size_t index = 0;
         index + 1 < frame.bytes.size();
         ++index)
    {
        checksum ^= frame.bytes[index];
    }

    return checksum;
}

AkFrame AkProtocolEncoder::encode(
    const SensorOutput& sensorOutput,
    std::uint8_t frameCounter
) const
{
    AkFrame frame;

    const std::uint16_t rpmValue =
        encodeRpm(sensorOutput.measuredWheelRpm);

    frame.bytes[0] = syncByte;
    frame.bytes[1] = frameCounter;
    frame.bytes[2] =
        static_cast<std::uint8_t>((rpmValue >> 8U) & 0xFFU);
    frame.bytes[3] =
        static_cast<std::uint8_t>(rpmValue & 0xFFU);
    frame.bytes[4] =
        static_cast<std::uint8_t>(sensorOutput.status);

    std::uint8_t flags = 0;
    if (sensorOutput.signalPresent)
    {
        flags |= 0x01U;
    }
    if (sensorOutput.signalValid)
    {
        flags |= 0x02U;
    }

    frame.bytes[5] = flags;
    frame.bytes[6] = 0;
    frame.bytes[7] = calculateChecksum(frame);

    return frame;
}

std::uint8_t AkProtocolDecoder::calculateChecksum(
    const AkFrame& frame
)
{
    std::uint8_t checksum = 0;

    for (std::size_t index = 0;
         index + 1 < frame.bytes.size();
         ++index)
    {
        checksum ^= frame.bytes[index];
    }

    return checksum;
}

EcuResult AkProtocolDecoder::decode(const AkFrame& frame)
{
    EcuResult result;
    result.frameCounter = frame.bytes[1];

    if (frame.bytes[0] != syncByte)
    {
        result.ecuStatus = EcuStatus::InvalidSync;
        result.diagnostic = "Invalid sync byte";
        return result;
    }

    if (calculateChecksum(frame) != frame.bytes[7])
    {
        result.ecuStatus = EcuStatus::InvalidChecksum;
        result.diagnostic = "Checksum mismatch";
        return result;
    }

    if (hasPreviousCounter_)
    {
        const std::uint8_t expected =
            static_cast<std::uint8_t>(previousCounter_ + 1U);

        if (frame.bytes[1] != expected)
        {
            result.ecuStatus = EcuStatus::CounterMismatch;
            result.diagnostic = "Frame counter mismatch";
            previousCounter_ = frame.bytes[1];
            return result;
        }
    }

    previousCounter_ = frame.bytes[1];
    hasPreviousCounter_ = true;

    const std::uint16_t rawRpm =
        static_cast<std::uint16_t>(
            (static_cast<std::uint16_t>(frame.bytes[2]) << 8U) |
            frame.bytes[3]
        );

    result.decodedWheelRpm =
        static_cast<double>(rawRpm) / rpmScale;
    result.sensorStatus =
        static_cast<SensorStatus>(frame.bytes[4]);
    result.frameValid = true;
    result.hasValidMeasurement =
        (frame.bytes[5] & 0x02U) != 0U;

    if (result.sensorStatus != SensorStatus::Ok ||
        !result.hasValidMeasurement)
    {
        result.ecuStatus = EcuStatus::SensorFault;
        result.diagnostic = "Sensor reports invalid measurement";
    }
    else
    {
        result.ecuStatus = EcuStatus::Normal;
        result.diagnostic = "Normal operation";
        lastValidResult_ = result;
    }

    return result;
}

EcuResult AkProtocolDecoder::missingFrame()
{
    EcuResult result = lastValidResult_;
    result.frameValid = false;
    result.ecuStatus = EcuStatus::NoMessage;
    result.diagnostic = "Frame was not delivered";
    return result;
}
