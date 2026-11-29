
#pragma once

#include <string>
#include <cstdint>

namespace adas
{

    struct RadarData
    {
        double distanceMeters{ 0.0 };
        double closingSpeedMps{ 0.0 };
        double timestampSeconds{ 0.0 };

        bool targetDetected{ false };
    };

    enum class WarningLevel
    {
        NO_WARNING,
        WARNING,
        CRITICAL_WARNING,
        INVALID_DATA
    };

    struct FCWOutput
    {
        WarningLevel level{ WarningLevel::NO_WARNING };
        double timeToCollisionSeconds{ -1.0 };
    };

    struct SensorStatus
    {
        std::string sensorName;
        bool active{ false };
    };

}
