#ifndef EVENT_H
#define EVENT_H

#include "Vehicle.h"

enum class EventType{
	VEHICLE_ARRIVAL,
	SIGNAL_CHANGE
};

struct Event
{
	double eventTime = 0.0;
	
	Vehicle vehicle{};
	EventType type = EventType::VEHICLE_ARRIVAL;
	
	int interdectionID = -1;
	int laneID = -1;
};

#endif