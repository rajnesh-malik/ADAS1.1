
#pragma once

#include <vector>
#include "interfaces/ISensor.h"

namespace adas
{

    class RadarSimulator : public ISensor
    {
    private:
        std::vector<RadarData> scenarios;
        size_t currentIndex{ 0 };

    public:

        RadarSimulator();

        void initialize() override;

        RadarData readData() override;

        std::string getName() const override;

        bool isHealthy() const override;

    };

}
