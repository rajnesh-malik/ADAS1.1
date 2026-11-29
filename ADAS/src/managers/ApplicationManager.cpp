
#include "managers/ApplicationManager.h"
#include "services/Logger.h"

namespace adas
{

    void ApplicationManager::registerApplication(
        std::shared_ptr<IApplication> application)
    {
        if (!application)
        {
            Logger::error("Cannot register null application");
            return;
        }

        applications.push_back(application);

        Logger::info(
            "Registered application: " + application->getName()
        );
    }

    void ApplicationManager::initializeApplications()
    {
        for (auto& application : applications)
        {
            application->initialize();
        }
    }

    void ApplicationManager::executeApplications(
        const RadarData& data)
    {
        for (auto& application : applications)
        {
            application->execute(data);
        }
    }

}
