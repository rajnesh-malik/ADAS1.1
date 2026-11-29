
#pragma once

#include <memory>
#include <vector>

#include "interfaces/IApplication.h"

namespace adas
{

    class ApplicationManager
    {
    private:

        std::vector<std::shared_ptr<IApplication>> applications;

    public:

        void registerApplication(
            std::shared_ptr<IApplication> application
        );

        void initializeApplications();

        void executeApplications(const RadarData& data);

    };

}
