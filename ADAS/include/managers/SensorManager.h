
#pragma once

#include <memory>
#include <vector>

#include "interfaces/ISensor.h"

namespace adas
{

    class SensorManager
    {
    private:

        std::vector<std::shared_ptr<ISensor>> sensors;

    public:

        void registerSensor(
            std::shared_ptr<ISensor> sensor
        );

        void initializeSensors();

        std::vector<RadarData> acquireData();

    };

}
