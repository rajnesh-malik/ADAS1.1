
#pragma once

#include <string>

namespace adas
{

    class ConfigManager
    {
    private:

        double warningTTC{ 3.0 };
        double criticalTTC{ 1.5 };

    public:

        bool load(const std::string& filename);

        double getWarningTTC() const;

        double getCriticalTTC() const;

    };

}
