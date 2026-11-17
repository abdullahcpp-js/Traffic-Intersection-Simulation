
#ifndef EVENT_H
#define EVENT_H

#include "Vehicle.h"
#include "Common.h"

struct Event
{
    double eventTime = 0.0;

    Vehicle vehicle{};

    EventType type = EventType::VEHICLE_ARRIVAL;

    int intersectionID = -1;
    int laneID = -1;
};

#endif
