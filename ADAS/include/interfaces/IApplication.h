
#pragma once

#include <string>
#include "common/Types.h"

namespace adas
{

    class IApplication
    {
    public:

        virtual ~IApplication() = default;

        virtual void initialize() = 0;

        virtual void execute(const RadarData& data) = 0;

        virtual std::string getName() const = 0;
    };

}
