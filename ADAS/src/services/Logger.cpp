
#include "services/Logger.h"

#include <iostream>
#include <chrono>
#include <iomanip>
#include <ctime>

namespace adas
{

    static void logMessage(
        const std::string& level,
        const std::string& message)
    {
        const auto now = std::chrono::system_clock::now();

        const std::time_t time =
            std::chrono::system_clock::to_time_t(now);

        std::tm localTime{};

        localtime_s(&localTime, &time);

        std::cout
            << "[" << std::put_time(&localTime, "%H:%M:%S") << "] "
            << "[" << level << "] "
            << message << std::endl;
    }

    void Logger::info(const std::string& message)
    {
        logMessage("INFO", message);
    }

    void Logger::warning(const std::string& message)
    {
        logMessage("WARNING", message);
    }

    void Logger::error(const std::string& message)
    {
        logMessage("ERROR", message);
    }

}
