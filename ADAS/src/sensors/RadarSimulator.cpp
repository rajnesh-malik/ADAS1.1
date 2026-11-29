
#include "sensors/RadarSimulator.h"

namespace adas
{

    RadarSimulator::RadarSimulator()
    {
        // Simulated radar measurements
        scenarios = {
            {60.0, 5.0, 1.0, true},
            {20.0, 8.0, 2.0, true},
            {10.0, 10.0, 3.0, true},
            {50.0, 0.0, 4.0, true},
            {25.0, 12.0, 5.0, true}
        };
    }

    void RadarSimulator::initialize()
    {
        currentIndex = 0;
    }

    RadarData RadarSimulator::readData()
    {
        if (scenarios.empty())
            return {};

        if (currentIndex >= scenarios.size())
            currentIndex = 0;

        return scenarios[currentIndex++];
    }

    std::string RadarSimulator::getName() const
    {
        return "RadarSimulator";
    }

    bool RadarSimulator::isHealthy() const
    {
        return !scenarios.empty();
    }

}
