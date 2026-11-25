#ifndef LANE_H
#define LANE_H

#include "LaneQueue.h"

class Lane
{
private:

    int sourceIntersection;
    int destinationIntersection;

    LaneQueue vehicleQueue;

public:

    Lane(int id, int source, int destination)
        : sourceIntersection(source),
        destinationIntersection(destination),
        vehicleQueue(id)
    {
    }

    int getLaneID() 
    {
        return vehicleQueue.getLaneID();
    }

    int getSourceIntersection() const
    {
        return sourceIntersection;
    }

    int getDestinationIntersection() const
    {
        return destinationIntersection;
    }

    LaneQueue& getVehicleQueue()
    {
        return vehicleQueue;
    }

    const LaneQueue& getVehicleQueue() const
    {
        return vehicleQueue;
    }
};

#endif