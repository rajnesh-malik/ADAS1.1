
#include <cassert>
#include <iostream>

#include "events/EventManager.h"

using namespace adas;

int main()
{
    EventManager manager;

    int receivedEvents = 0;

    RadarData receivedRadarData{};

    // Register subscriber
    manager.subscribe(
        EventType::SENSOR_DATA_AVAILABLE,

        [&](const Event& event)
        {
            receivedEvents++;

            receivedRadarData = event.radarData;
        }
    );

    // Publish first event
    Event event1{
        EventType::SENSOR_DATA_AVAILABLE,
        {20.0, 8.0, 1.0, true},
        "Radar measurement",
        1
    };

    manager.publish(event1);

    assert(receivedEvents == 1);

    assert(receivedRadarData.distanceMeters == 20.0);

    assert(receivedRadarData.closingSpeedMps == 8.0);

    // Publish second event
    Event event2{
        EventType::SENSOR_DATA_AVAILABLE,
        {10.0, 5.0, 2.0, true},
        "Radar measurement",
        2
    };

    manager.publish(event2);

    assert(receivedEvents == 2);

    assert(receivedRadarData.distanceMeters == 10.0);

    // Publish unrelated event
    Event event3{
        EventType::CYCLE_COMPLETED,
        {},
        "Cycle completed",
        2
    };

    manager.publish(event3);

    // Sensor subscriber should not receive it
    assert(receivedEvents == 2);

    std::cout << "All Event Manager tests passed!\n";

    return 0;
}
