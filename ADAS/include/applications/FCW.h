
#pragma once

#include "interfaces/IApplication.h"

namespace adas
{

    class FCW : public IApplication
    {
    private:

        double warningTTC;
        double criticalTTC;

        FCWOutput lastOutput;

    public:

        explicit FCW(
            double warningThreshold = 3.0,
            double criticalThreshold = 1.5
        );

        void initialize() override;

        void execute(const RadarData& data) override;

        std::string getName() const override;

        FCWOutput process(const RadarData& data) const;

        FCWOutput getOutput() const;

    };

}
