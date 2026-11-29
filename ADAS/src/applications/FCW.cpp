
#include "applications/FCW.h"
#include "services/Logger.h"

namespace adas
{

    FCW::FCW(
        double warningThreshold,
        double criticalThreshold)
        : warningTTC(warningThreshold),
        criticalTTC(criticalThreshold)
    {
    }

    void FCW::initialize()
    {
        Logger::info("FCW application initialized");
    }

    std::string FCW::getName() const
    {
        return "Forward Collision Warning";
    }

    FCWOutput FCW::process(const RadarData& data) const
    {
        FCWOutput output;

        if (!data.targetDetected ||
            data.distanceMeters <= 0.0 ||
            data.closingSpeedMps < 0.0 ||
            data.timestampSeconds < 0.0)
        {
            output.level = WarningLevel::INVALID_DATA;
            return output;
        }

        if (data.closingSpeedMps == 0.0)
        {
            output.level = WarningLevel::NO_WARNING;
            return output;
        }

        const double ttc =
            data.distanceMeters / data.closingSpeedMps;

        output.timeToCollisionSeconds = ttc;

        if (ttc < criticalTTC)
        {
            output.level = WarningLevel::CRITICAL_WARNING;
        }
        else if (ttc < warningTTC)
        {
            output.level = WarningLevel::WARNING;
        }
        else
        {
            output.level = WarningLevel::NO_WARNING;
        }

        return output;
    }

    void FCW::execute(const RadarData& data)
    {
        lastOutput = process(data);

        switch (lastOutput.level)
        {
        case WarningLevel::NO_WARNING:
            Logger::info("FCW: No warning");
            break;

        case WarningLevel::WARNING:
            Logger::warning("FCW: Forward collision warning");
            break;

        case WarningLevel::CRITICAL_WARNING:
            Logger::error("FCW: Critical collision warning");
            break;

        case WarningLevel::INVALID_DATA:
            Logger::error("FCW: Invalid sensor data");
            break;
        }
    }

    FCWOutput FCW::getOutput() const
    {
        return lastOutput;
    }

}
