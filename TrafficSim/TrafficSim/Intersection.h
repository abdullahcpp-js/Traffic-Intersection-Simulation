
#ifndef INTERSECTION_H
#define INTERSECTION_H

#include "LaneQueue.h"
#include "TrafficSignal.h"

class Intersection
{
private:
    int intersectionID;
    LaneQueue** lanes;
    TrafficSignal* signals;

    int laneCount;
    int capacity;

public:
    Intersection(int id, int maxLanes);

    int getID();

    void addLane(int laneID);

    LaneQueue* getLane(int laneID);

    TrafficSignal* getSignal(int laneID);

    int getTotalVehicles();

    void display();

    ~Intersection();
};

#endif
