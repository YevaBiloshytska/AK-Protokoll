#include "AkProtocol.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace
{
constexpr std::uint8_t syncByte = 0xA5U;
constexpr double rpmScale = 10.0;

constexpr std::uint8_t sensorPresentFlag = 0x01U;
constexpr std::uint8_t measurementValidFlag = 0x02U;

std::uint16_t encodeRpm(double rpm)
{
    const double scaled =
        std::round(rpm * rpmScale);

    const double clamped =
        std::clamp(scaled, 0.0, 65535.0);

    return static_cast<std::uint16_t>(clamped);
}

std::uint8_t calculateXorChecksum(
    const AkFrame& frame
)
{
    std::uint8_t checksum = 0U;

    for (
        std::size_t index = 0U;
        index + 1U < frame.bytes.size();
        ++index
    )
    {
        checksum ^= frame.bytes[index];
    }

    return checksum;
}
}

std::uint8_t AkProtocolEncoder::calculateChecksum(
    const AkFrame& frame
)
{
    return calculateXorChecksum(frame);
}

AkFrame AkProtocolEncoder::encode(
    const SensorOutput& sensorOutput,
    std::uint8_t frameCounter
) const
{
    AkFrame frame{};

    const std::uint16_t rpmValue =
        encodeRpm(sensorOutput.measuredWheelRpm);

    frame.bytes[0] = syncByte;
    frame.bytes[1] = frameCounter;

    frame.bytes[2] =
        static_cast<std::uint8_t>(
            (rpmValue >> 8U) & 0xFFU
        );

    frame.bytes[3] =
        static_cast<std::uint8_t>(
            rpmValue & 0xFFU
        );

    frame.bytes[4] =
        static_cast<std::uint8_t>(
            sensorOutput.status
        );

    std::uint8_t flags = 0U;

    if (sensorOutput.signalPresent)
    {
        flags |= sensorPresentFlag;
    }

    if (sensorOutput.signalValid)
    {
        flags |= measurementValidFlag;
    }

    frame.bytes[5] = flags;

    // Reserved for future use.
    frame.bytes[6] = 0U;

    frame.bytes[7] =
        calculateChecksum(frame);

    return frame;
}

std::uint8_t AkProtocolDecoder::calculateChecksum(
    const AkFrame& frame
)
{
    return calculateXorChecksum(frame);
}

EcuResult AkProtocolDecoder::decode(
    const AkFrame& frame
)
{
    EcuResult result{};

    // decode() is called only when a frame was delivered.
    result.frameReceived = true;
    result.frameCounter = frame.bytes[1];

    if (frame.bytes[0] != syncByte)
    {
        result.ecuStatus =
            EcuStatus::InvalidSync;

        result.diagnostic =
            "Invalid sync byte";

        return result;
    }

    if (
        calculateChecksum(frame) !=
        frame.bytes[7]
    )
    {
        result.ecuStatus =
            EcuStatus::InvalidChecksum;

        result.diagnostic =
            "Checksum mismatch";

        return result;
    }

    if (hasPreviousCounter_)
    {
        const std::uint8_t expectedCounter =
            static_cast<std::uint8_t>(
                previousCounter_ + 1U
            );

        if (frame.bytes[1] != expectedCounter)
        {
            result.ecuStatus =
                EcuStatus::CounterMismatch;

            result.diagnostic =
                "Frame counter mismatch";

            // Resynchronize with the received counter,
            // so the following frame can be accepted.
            previousCounter_ = frame.bytes[1];

            return result;
        }
    }

    previousCounter_ = frame.bytes[1];
    hasPreviousCounter_ = true;

    const std::uint16_t rawRpm =
        static_cast<std::uint16_t>(
            (
                static_cast<std::uint16_t>(
                    frame.bytes[2]
                ) << 8U
            ) |
            static_cast<std::uint16_t>(
                frame.bytes[3]
            )
        );

    result.decodedWheelRpm =
        static_cast<double>(rawRpm) /
        rpmScale;

    result.sensorStatus =
        static_cast<SensorStatus>(
            frame.bytes[4]
        );

    result.sensorPresent =
        (
            frame.bytes[5] &
            sensorPresentFlag
        ) != 0U;

    result.hasValidMeasurement =
        (
            frame.bytes[5] &
            measurementValidFlag
        ) != 0U;

    // The frame itself is technically correct:
    // sync, checksum and counter have passed.
    result.frameValid = true;

    switch (result.sensorStatus)
    {
        case SensorStatus::Ok:
            if (!result.sensorPresent)
            {
                result.ecuStatus =
                    EcuStatus::SensorFault;

                result.diagnostic =
                    "Sensor signal is not present";
            }
            else if (!result.hasValidMeasurement)
            {
                result.ecuStatus =
                    EcuStatus::SensorFault;

                result.diagnostic =
                    "Sensor measurement is marked as invalid";
            }
            else
            {
                result.ecuStatus =
                    EcuStatus::Normal;

                result.diagnostic =
                    "Normal operation";

                lastValidResult_ = result;
            }
            break;

        case SensorStatus::WireBroken:
            result.ecuStatus =
                EcuStatus::SensorFault;

            result.diagnostic =
                "No sensor signal: possible wire break";
            break;

        case SensorStatus::ShortCircuit:
            result.ecuStatus =
                EcuStatus::SensorFault;

            result.diagnostic =
                "Sensor circuit short detected";
            break;

        case SensorStatus::Undervoltage:
            result.ecuStatus =
                EcuStatus::SensorFault;

            result.diagnostic =
                "Sensor supply voltage is below operating range";
            break;

        case SensorStatus::Overtemperature:
            result.ecuStatus =
                EcuStatus::SensorFault;

            result.diagnostic =
                "Sensor temperature exceeds allowed limit";
            break;

        case SensorStatus::AirGapTooLarge:
            result.ecuStatus =
                EcuStatus::SensorFault;

            result.diagnostic =
                "Air gap is too large for reliable measurement";
            break;

        case SensorStatus::WeakSignal:
            result.ecuStatus =
                EcuStatus::SensorFault;

            result.diagnostic =
                "Magnetic signal is too weak";
            break;

        default:
            result.ecuStatus =
                EcuStatus::SensorFault;

            result.diagnostic =
                "Unknown sensor status code";
            break;
    }

    return result;
}

EcuResult AkProtocolDecoder::missingFrame()
{
    EcuResult result = lastValidResult_;

    result.frameReceived = false;
    result.frameValid = false;
    result.ecuStatus = EcuStatus::NoMessage;

    result.diagnostic =
        "Expected frame was not received; "
        "last valid RPM retained";

    return result;
}