#include "SimulationEngine.hpp"

#include <chrono>
#include <cctype>
#include <thread>

void SimulationEngine::run()
{
    using Clock = std::chrono::steady_clock;

    auto previousTime = Clock::now();

    wheelState_ =
        wheel_.calculate(vehicle_.state().speedKmh);

    sensorOutput_ =
        sensor_.update(
            wheelState_,
            sensorConditions_
        );

    latestFrame_ =
        encoder_.encode(
            sensorOutput_,
            frameCounter_
        );

    ecuResult_ =
        decoder_.decode(latestFrame_);

    render();
    screenDirty_ = false;

    while (running_)
    {
        const auto currentTime = Clock::now();

        const std::chrono::duration<double> elapsed =
            currentTime - previousTime;

        previousTime = currentTime;

        while (input_.hasKey())
        {
            handleKey(input_.readKey());
        }

        if (!paused_)
        {
            update(elapsed.count());
        }

        renderAccumulator_ += elapsed.count();

        if (
            renderAccumulator_ >= renderIntervalSeconds_ &&
            (!paused_ || screenDirty_)
        )
        {
            renderAccumulator_ = 0.0;

            render();
            screenDirty_ = false;
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(5)
        );
    }
}

void SimulationEngine::handleKey(char key)
{
    key = static_cast<char>(
        std::tolower(
            static_cast<unsigned char>(key)
        )
    );

    if (faultMenuOpen_)
    {
        handleFaultKey(key);
        screenDirty_ = true;
        return;
    }

    switch (key)
    {
        case 'a':
            vehicle_.accelerate();
            break;

        case 'b':
            vehicle_.brake();
            break;

        case 's':
            vehicle_.stop();
            break;

        case 'c':
            vehicle_.cruise();
            break;

        case 'p':
            paused_ = !paused_;
            break;

        case 'f':
            faultMenuOpen_ = true;
            break;

        case 'q':
            running_ = false;
            break;

        default:
            return;
    }

    screenDirty_ = true;
}

void SimulationEngine::handleFaultKey(char key)
{
    switch (key)
    {
        case '1':
            sensorConditions_.wireBroken =
                !sensorConditions_.wireBroken;
            break;

        case '2':
            sensorConditions_.shortCircuit =
                !sensorConditions_.shortCircuit;
            break;

        case '3':
            sensorConditions_.supplyVoltage =
                sensorConditions_.supplyVoltage < 8.0
                    ? 12.0
                    : 6.0;
            break;

        case '4':
            sensorConditions_.temperatureCelsius =
                sensorConditions_.temperatureCelsius > 120.0
                    ? 30.0
                    : 130.0;
            break;

        case '5':
            sensorConditions_.airGapMm =
                sensorConditions_.airGapMm > 2.5
                    ? 1.0
                    : 4.0;
            break;

        case '6':
            sensorConditions_.weakMagneticSignal =
                !sensorConditions_.weakMagneticSignal;
            break;

        case '7':
            transmissionFaults_.dropNextFrame = true;
            break;

        case '8':
            transmissionFaults_.corruptNextFrame = true;
            break;

        case '0':
            sensorConditions_ = SensorConditions{};
            transmissionFaults_ = TransmissionFaults{};
            break;

        case 'f':
            faultMenuOpen_ = false;
            break;

        case 'q':
            running_ = false;
            break;

        default:
            break;
    }
}

void SimulationEngine::update(double deltaTimeSeconds)
{
    vehicle_.update(deltaTimeSeconds);

    wheelState_ =
        wheel_.calculate(vehicle_.state().speedKmh);

    sensorOutput_ =
        sensor_.update(
            wheelState_,
            sensorConditions_
        );

    updateAnimation(deltaTimeSeconds);

    frameAccumulator_ += deltaTimeSeconds;

    while (frameAccumulator_ >= frameIntervalSeconds_)
    {
        frameAccumulator_ -= frameIntervalSeconds_;
        produceFrame();
    }
}

void SimulationEngine::updateAnimation(
    double deltaTimeSeconds
)
{
    const double speedMps =
        vehicle_.state().speedKmh / 3.6;

    if (speedMps <= 0.0)
    {
        return;
    }

    carPosition_ +=
        speedMps *
        deltaTimeSeconds *
        carAnimationScale_;

    roadPosition_ +=
        speedMps *
        deltaTimeSeconds *
        roadAnimationScale_;

    wheelRotation_ +=
        wheelState_.wheelRpm *
        deltaTimeSeconds *
        wheelAnimationScale_;

    constexpr double maximumAnimationValue = 100000.0;

    if (carPosition_ >= maximumAnimationValue)
    {
        carPosition_ = 0.0;
    }

    if (roadPosition_ >= maximumAnimationValue)
    {
        roadPosition_ = 0.0;
    }

    if (wheelRotation_ >= maximumAnimationValue)
    {
        wheelRotation_ = 0.0;
    }
}

void SimulationEngine::produceFrame()
{
    latestFrame_ =
        encoder_.encode(
            sensorOutput_,
            frameCounter_
        );

    ++frameCounter_;

    TransmissionResult transmission =
        channel_.transmit(
            latestFrame_,
            transmissionFaults_
        );

    if (!transmission.frameDelivered)
    {
        ecuResult_ = decoder_.missingFrame();
        return;
    }

    ecuResult_ =
        decoder_.decode(transmission.frame);
}

void SimulationEngine::render()
{
    const std::string screen =
        ui_.buildScreen(
            vehicle_.state(),
            wheelState_,
            sensorConditions_,
            sensorOutput_,
            latestFrame_,
            ecuResult_,
            paused_,
            faultMenuOpen_,
            carPosition_,
            roadPosition_,
            wheelRotation_,
            renderer_.width(),
            renderer_.height()
        );

    renderer_.draw(screen);
}