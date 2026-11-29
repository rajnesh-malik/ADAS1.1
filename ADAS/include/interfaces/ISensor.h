
#pragma once

#include <string>
#include "common/Types.h"

namespace adas
{

    class ISensor
    {
    public:

        virtual ~ISensor() = default;

        virtual void initialize() = 0;

        virtual RadarData readData() = 0;

        virtual std::string getName() const = 0;

        virtual bool isHealthy() const = 0;
    };

}
