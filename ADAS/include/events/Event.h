
#pragma once

#include <string>
#include <cstddef>

#include "common/Types.h"

namespace adas
{

    enum class EventType
    {
        CYCLE_STARTED,
        SENSOR_DATA_AVAILABLE,
        CYCLE_COMPLETED,
        SENSOR_ERROR,
        APPLICATION_WARNING
    };

    struct Event
    {
        EventType type;

        RadarData radarData{};

        std::string message;

        std::size_t cycleNumber{ 0 };
    };

}
