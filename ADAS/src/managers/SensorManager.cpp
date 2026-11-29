
#include "managers/SensorManager.h"
#include "services/Logger.h"

namespace adas
{

    void SensorManager::registerSensor(
        std::shared_ptr<ISensor> sensor)
    {
        if (!sensor)
        {
            Logger::error("Cannot register null sensor");
            return;
        }

        sensors.push_back(sensor);

        Logger::info(
            "Registered sensor: " + sensor->getName()
        );
    }

    void SensorManager::initializeSensors()
    {
        for (auto& sensor : sensors)
        {
            sensor->initialize();

            Logger::info(
                "Initialized sensor: " + sensor->getName()
            );
        }
    }

    std::vector<RadarData> SensorManager::acquireData()
    {
        std::vector<RadarData> measurements;

        for (auto& sensor : sensors)
        {
            if (sensor->isHealthy())
            {
                measurements.push_back(sensor->readData());
            }
            else
            {
                Logger::error(
                    "Sensor unhealthy: " + sensor->getName()
                );
            }
        }

        return measurements;
    }

}
