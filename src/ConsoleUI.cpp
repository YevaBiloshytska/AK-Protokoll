#include "ConsoleUI.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

const char* ConsoleUI::motionModeText(MotionMode mode)
{
    switch (mode)
    {
        case MotionMode::Accelerating:
            return "ACCELERATING";

        case MotionMode::Cruising:
            return "CRUISING";

        case MotionMode::Braking:
            return "BRAKING";

        case MotionMode::Stopping:
            return "STOPPING";

        case MotionMode::Stopped:
            return "STOPPED";
    }

    return "UNKNOWN";
}

const char* ConsoleUI::sensorStatusText(
    SensorStatus status
)
{
    switch (status)
    {
        case SensorStatus::Ok:
            return "OK";

        case SensorStatus::Undervoltage:
            return "UNDERVOLTAGE";

        case SensorStatus::Overtemperature:
            return "OVERTEMPERATURE";

        case SensorStatus::AirGapTooLarge:
            return "AIR GAP TOO LARGE";

        case SensorStatus::WireBroken:
            return "WIRE BROKEN";

        case SensorStatus::ShortCircuit:
            return "SHORT CIRCUIT";

        case SensorStatus::WeakSignal:
            return "WEAK SIGNAL";
    }

    return "UNKNOWN";
}

const char* ConsoleUI::ecuStatusText(EcuStatus status)
{
    switch (status)
    {
        case EcuStatus::Normal:
            return "NORMAL";

        case EcuStatus::NoMessage:
            return "NO MESSAGE";

        case EcuStatus::InvalidSync:
            return "INVALID SYNC";

        case EcuStatus::InvalidChecksum:
            return "INVALID CHECKSUM";

        case EcuStatus::CounterMismatch:
            return "COUNTER MISMATCH";

        case EcuStatus::SensorFault:
            return "SENSOR FAULT";
    }

    return "UNKNOWN";
}

char ConsoleUI::wheelSymbol(double wheelRotation)
{
    static constexpr char symbols[] = {
        '|',
        '/',
        '-',
        '\\'
    };

    int index =
        static_cast<int>(
            std::floor(wheelRotation)
        ) % 4;

    if (index < 0)
    {
        index += 4;
    }

    return symbols[index];
}

std::string ConsoleUI::movingRoadLine(
    const std::string& pattern,
    std::size_t width,
    double position
)
{
    if (pattern.empty())
    {
        return std::string(width, ' ');
    }

    std::string line;
    line.reserve(width);

    const std::size_t offset =
        static_cast<std::size_t>(
            position >= 0.0 ? position : 0.0
        ) % pattern.size();

    for (std::size_t index = 0;
         index < width;
         ++index)
    {
        line += pattern[
            (index + offset) % pattern.size()
        ];
    }

    return line;
}

std::string ConsoleUI::indentation(int width)
{
    if (width <= 0)
    {
        return "";
    }

    return std::string(
        static_cast<std::size_t>(width),
        ' '
    );
}

std::string ConsoleUI::buildScreen(
    const VehicleState& vehicle,
    const WheelRotationState& wheel,
    const SensorConditions& conditions,
    const SensorOutput& sensor,
    const AkFrame& frame,
    const EcuResult& ecu,
    bool paused,
    bool faultMenuOpen,
    double carPosition,
    double roadPosition,
    double wheelRotation,
    int terminalWidth,
    int terminalHeight
) const
{
    std::ostringstream output;

   if (terminalWidth < 80 || terminalHeight < 30)
    {
        output
            << "Terminal window is too small.\n\n"
            << "Current size: "
            << terminalWidth
            << " columns x "
            << terminalHeight
            << " rows\n\n"
            << "Required size: at least 80 columns x 30 rows.\n"
            << "Please enlarge the VS Code terminal.\n"
            << "Press Q to quit.\n";

        return output.str();
    }

    const std::size_t roadWidth =
        static_cast<std::size_t>(
            std::min(terminalWidth - 1, 130)
        );

    constexpr int carWidth = 25;

    int maximumCarPosition =
        static_cast<int>(roadWidth) - carWidth;

    if (maximumCarPosition < 1)
    {
        maximumCarPosition = 1;
    }

    const int carOffset =
        static_cast<int>(carPosition) %
        (maximumCarPosition + 1);

    const std::string indent =
        indentation(carOffset);

    const char wheelCharacter =
        wheelSymbol(wheelRotation);

    output
        << "============================================================"
        << "============================================================\n"
        << "                    AK Protocol Wheel Sensor Simulator\n"
        << "============================================================"
        << "============================================================\n\n";

    output
        << movingRoadLine(
            "--------    ",
            roadWidth,
            roadPosition
        )
        << "\n\n";

    output
        << indent
        << "        _____\n";

    output
        << indent
        << " ___.-'/_||_|\\______\n";

    output
        << indent
        << "( _    _ _    _     )\n";

    output
        << indent
        << " `-("
        << wheelCharacter
        << ")-------("
        << wheelCharacter
        << ")-'==\n\n";

    output
        << movingRoadLine(
            "========    ",
            roadWidth,
            roadPosition
        )
        << "\n\n";

    output
        << std::fixed
        << std::setprecision(2);

    output
        << "Motion: "
        << std::setw(13)
        << std::left
        << motionModeText(vehicle.motionMode)
        << std::right
        << "  Speed: "
        << std::setw(2)
        << vehicle.speedKmh
        << " km/h"
        << "  Wheel RPM: "
        << std::setw(2)
        << wheel.wheelRpm
        << "  Acceleration: "
        << std::setw(2)
        << vehicle.accelerationMps2
        << " m/s^2\n";

    output
        << "Simulation: "
        << (paused ? "PAUSED" : "RUNNING")
        << "\n\n";

    output
        << "[A] Accelerate  "
        << "[B] Brake  "
        << "[S] Stop  "
        << "[C] Cruise  "
        << "[P] Pause  "
        << "[F] Faults  "
        << "[Q] Quit\n\n";

    output
        << "----------------------------- SENSOR "
        << "-------------------------------------------------------------\n";

    output
        << "Voltage: "
        << conditions.supplyVoltage
        << " V   Temperature: "
        << conditions.temperatureCelsius
        << " C   Air gap: "
        << conditions.airGapMm
        << " mm\n";

    output
        << "Frequency: "
        << sensor.signalFrequencyHz
        << " Hz   Present: "
        << (sensor.signalPresent ? "YES" : "NO")
        << "   Valid: "
        << (sensor.signalValid ? "YES" : "NO")
        << "   Status: "
        << sensorStatusText(sensor.status)
        << "\n\n";

    output
        << "------------------------ EDUCATIONAL FRAME "
        << "-------------------------------------------------------\n";

    output
        << "Counter: "
        << static_cast<unsigned int>(frame.bytes[1])
        << "   Checksum: 0x"
        << std::hex
        << std::uppercase
        << std::setw(2)
        << std::setfill('0')
        << static_cast<unsigned int>(frame.bytes[7])
        << std::dec
        << std::setfill(' ')
        << "\n";

    output << "Raw bytes: ";

    for (std::uint8_t byte : frame.bytes)
    {
        output
            << std::hex
            << std::uppercase
            << std::setw(2)
            << std::setfill('0')
            << static_cast<unsigned int>(byte)
            << ' ';
    }

    output
        << std::dec
        << std::setfill(' ')
        << "\n\n";

    output
        << "---------------------------- VIRTUAL ECU "
        << "---------------------------------------------------------\n";

    output
        << "Decoded RPM: "
        << ecu.decodedWheelRpm
        << "   Frame valid: "
        << (ecu.frameValid ? "YES" : "NO")
        << "   ECU status: "
        << ecuStatusText(ecu.ecuStatus)
        << "\n";

    output
        << "Diagnostic: "
        << ecu.diagnostic
        << "\n";

    if (faultMenuOpen)
    {
        output
            << "\n----------------------------- FAULT MENU "
            << "----------------------------------------------------------\n"
            << "[1] Wire break       "
            << "[2] Short circuit       "
            << "[3] Undervoltage\n"
            << "[4] Overtemperature  "
            << "[5] Large air gap       "
            << "[6] Weak signal\n"
            << "[7] Drop next frame  "
            << "[8] Corrupt next frame  "
            << "[0] Restore normal\n"
            << "[F] Close menu\n";
    }

    output
        << "\nNote: the frame format is educational, not official AK Protocol 4.0.\n";

    return output.str();
}