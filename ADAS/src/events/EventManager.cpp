
#include "events/EventManager.h"
#include "services/Logger.h"

namespace adas
{

    void EventManager::subscribe(
        EventType type,
        EventCallback callback)
    {
        if (!callback)
        {
            Logger::error("Cannot register empty event callback");
            return;
        }

        subscribers[type].push_back(callback);

        Logger::info("Event subscriber registered");
    }

    void EventManager::publish(const Event& event)
    {
        auto it = subscribers.find(event.type);

        if (it == subscribers.end())
            return;

        // Copy callbacks before dispatch.
        // This avoids iterator invalidation if a callback
        // registers another subscriber.
        auto callbacks = it->second;

        for (const auto& callback : callbacks)
        {
            if (callback)
            {
                callback(event);
            }
        }
    }

}
