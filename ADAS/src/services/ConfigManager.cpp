
#include "services/ConfigManager.h"
#include "services/Logger.h"

#include <fstream>
#include <string>

namespace adas
{

    bool ConfigManager::load(const std::string& filename)
    {
        std::ifstream file(filename);

        if (!file.is_open())
        {
            Logger::error("Cannot open config: " + filename);
            return false;
        }

        std::string line;

        try
        {
            while (std::getline(file, line))
            {
                auto position = line.find(':');

                if (position == std::string::npos)
                    continue;

                std::string key = line.substr(0, position);
                std::string value = line.substr(position + 1);

                if (key.find("warning_ttc") != std::string::npos)
                    warningTTC = std::stod(value);

                if (key.find("critical_ttc") != std::string::npos)
                    criticalTTC = std::stod(value);
            }
        }
        catch (...)
        {
            Logger::error("Invalid configuration value");
            return false;
        }

        if (warningTTC <= 0.0 ||
            criticalTTC <= 0.0 ||
            criticalTTC >= warningTTC)
        {
            Logger::error("Invalid FCW TTC configuration");
            return false;
        }

        Logger::info("ADAS configuration loaded");

        return true;
    }

    double ConfigManager::getWarningTTC() const
    {
        return warningTTC;
    }

    double ConfigManager::getCriticalTTC() const
    {
        return criticalTTC;
    }

}
