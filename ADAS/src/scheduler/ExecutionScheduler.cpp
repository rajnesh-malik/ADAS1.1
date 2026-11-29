
#include "scheduler/ExecutionScheduler.h"
#include "services/Logger.h"

#include <thread>

namespace adas
{

    ExecutionScheduler::ExecutionScheduler(
        SensorManager& sensor,
        EventManager& events)
        : sensorManager(sensor),
        eventManager(events)
    {
    }

    void ExecutionScheduler::executeCycle(
        std::size_t cycleNumber)
    {
        Event startEvent{
            EventType::CYCLE_STARTED,
            {},
            "ADAS cycle started",
            cycleNumber
        };

        eventManager.publish(startEvent);

        // Acquire measurements
        auto measurements = sensorManager.acquireData();

        // Publish each sensor measurement
        for (const auto& data : measurements)
        {
            Event sensorEvent{
                EventType::SENSOR_DATA_AVAILABLE,
                data,
                "Radar measurement received",
                cycleNumber
            };

            eventManager.publish(sensorEvent);
        }

        Event completedEvent{
            EventType::CYCLE_COMPLETED,
            {},
            "ADAS cycle completed",
            cycleNumber
        };

        eventManager.publish(completedEvent);
    }

    void ExecutionScheduler::run(
        std::size_t numberOfCycles)
    {
        Logger::info("Execution Scheduler started");

        for (std::size_t cycle = 1;
            cycle <= numberOfCycles;
            ++cycle)
        {
            executeCycle(cycle);
        }

        Logger::info("Execution Scheduler stopped");
    }

    void ExecutionScheduler::runPeriodic(
        std::size_t numberOfCycles,
        std::chrono::milliseconds period)
    {
        if (period.count() <= 0)
        {
            Logger::error("Invalid scheduler period");
            return;
        }

        Logger::info("Periodic scheduler started");

        auto nextDeadline =
            std::chrono::steady_clock::now();

        for (std::size_t cycle = 1;
            cycle <= numberOfCycles;
            ++cycle)
        {
            nextDeadline += period;

            executeCycle(cycle);

            const auto now =
                std::chrono::steady_clock::now();

            if (now > nextDeadline)
            {
                Logger::warning(
                    "Scheduler cycle deadline exceeded"
                );
            }

            std::this_thread::sleep_until(nextDeadline);
        }

        Logger::info("Periodic scheduler stopped");
    }

}
