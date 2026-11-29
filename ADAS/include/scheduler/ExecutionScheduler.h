
#pragma once

#include <cstddef>
#include <chrono>

#include "managers/SensorManager.h"
#include "events/EventManager.h"

namespace adas
{

    class ExecutionScheduler
    {
    private:

        SensorManager& sensorManager;

        EventManager& eventManager;

        void executeCycle(std::size_t cycleNumber);

    public:

        ExecutionScheduler(
            SensorManager& sensorManager,
            EventManager& eventManager
        );

        // Run a fixed number of simulation cycles
        void run(std::size_t numberOfCycles);

        // Run cycles at a requested period
        void runPeriodic(
            std::size_t numberOfCycles,
            std::chrono::milliseconds period
        );

    };

}
