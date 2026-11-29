
#pragma once

#include <functional>
#include <unordered_map>
#include <vector>

#include "events/Event.h"

namespace adas
{

    class EventManager
    {
    public:

        using EventCallback =
            std::function<void(const Event&)>;

        void subscribe(
            EventType type,
            EventCallback callback
        );

        void publish(const Event& event);

    private:

        std::unordered_map<
            EventType,
            std::vector<EventCallback>
        > subscribers;

    };

}
