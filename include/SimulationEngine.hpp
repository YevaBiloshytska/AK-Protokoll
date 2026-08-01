#pragma once

#include "AkProtocol.hpp"
#include "ConsoleUI.hpp"
#include "TerminalInput.hpp"
#include "TerminalRenderer.hpp"
#include "TransmissionChannel.hpp"
#include "VehicleModel.hpp"
#include "WheelRotation.hpp"
#include "WheelSensorSimulator.hpp"

#include <cstdint>

class SimulationEngine
{
public:
    void run();

private:
    void handleKey(char key);
    void handleFaultKey(char key);

    void update(double deltaTimeSeconds);
    void updateAnimation(double deltaTimeSeconds);

    void produceFrame();
    void render();

    VehicleModel vehicle_;
    WheelRotationModel wheel_;
    WheelSensorSimulator sensor_;

    AkProtocolEncoder encoder_;
    AkProtocolDecoder decoder_;

    TransmissionChannel channel_;

    ConsoleUI ui_;
    TerminalRenderer renderer_;
    TerminalInput input_;

    SensorConditions sensorConditions_;
    TransmissionFaults transmissionFaults_;

    WheelRotationState wheelState_;
    SensorOutput sensorOutput_;
    AkFrame latestFrame_;
    EcuResult ecuResult_;

    bool running_{true};
    bool paused_{false};
    bool faultMenuOpen_{false};
    bool screenDirty_{true};

    std::uint8_t frameCounter_{0};

    double carPosition_{0.0};
    double roadPosition_{0.0};
    double wheelRotation_{0.0};

    double frameAccumulator_{0.0};
    double renderAccumulator_{0.0};

    static constexpr double frameIntervalSeconds_ = 0.05;
    static constexpr double renderIntervalSeconds_ = 0.10;

    static constexpr double carAnimationScale_ = 0.35;
    static constexpr double roadAnimationScale_ = 1.50;
    static constexpr double wheelAnimationScale_ = 0.20;
};