
#include <iostream>
#include <memory>
#include <string>

#include "sensors/RadarSimulator.h"
#include "applications/FCW.h"

#include "managers/SensorManager.h"
#include "managers/ApplicationManager.h"

#include "events/EventManager.h"
#include "scheduler/ExecutionScheduler.h"

#include "services/Logger.h"
#include "services/ConfigManager.h"

using namespace adas;

int main()
{
    Logger::info("================================");
    Logger::info("Starting ADAS Platform v1.1");
    Logger::info("================================");

    // 1. Configuration Manager
    ConfigManager config;

    if (!config.load("config/adas_config.json"))
    {
        Logger::error("ADAS startup failed");
        return 1;
    }

    // 2. Sensor Manager
    SensorManager sensorManager;

    auto radar =
        std::make_shared<RadarSimulator>();

    sensorManager.registerSensor(radar);

    sensorManager.initializeSensors();

    // 3. Application Manager
    ApplicationManager applicationManager;

    auto fcw = std::make_shared<FCW>(
        config.getWarningTTC(),
        config.getCriticalTTC()
    );

    applicationManager.registerApplication(fcw);

    applicationManager.initializeApplications();

    // 4. Event Manager
    EventManager eventManager;

    // Sensor event subscriber
    eventManager.subscribe(
        EventType::SENSOR_DATA_AVAILABLE,

        [&applicationManager](const Event& event)
        {
            Logger::info(
                "Sensor event received - Cycle: " +
                std::to_string(event.cycleNumber)
            );

            applicationManager.executeApplications(
                event.radarData
            );
        }
    );

    // Cycle started subscriber
    eventManager.subscribe(
        EventType::CYCLE_STARTED,

        [](const Event& event)
        {
            Logger::info(
                "Starting execution cycle: " +
                std::to_string(event.cycleNumber)
            );
        }
    );

    // Cycle completed subscriber
    eventManager.subscribe(
        EventType::CYCLE_COMPLETED,

        [](const Event& event)
        {
            Logger::info(
                "Completed execution cycle: " +
                std::to_string(event.cycleNumber)
            );
        }
    );

    // 5. Execution Scheduler
    ExecutionScheduler scheduler(
        sensorManager,
        eventManager
    );

    Logger::info("ADAS initialization successful");

    // 6. Execute five simulation cycles
    scheduler.run(5);

    Logger::info("ADAS Platform shutdown");

    return 0;
}
