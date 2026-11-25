
#ifndef VEHICLEMODULE_H
#define VEHICLEMODULE_H

#include "Lane.h"
#include "PriorityQueue.h"
#include "MinHeap.h"
#include "DatasetGenerator.h"

class VehicleModule
{
private:


    struct LaneNode
    {
        Lane* lane;
        LaneNode* next;

        LaneNode(int laneID, int sourceIntersection,
            int destinationIntersection);

        ~LaneNode();
    };

    LaneNode* lanes;
    int laneCount;

    PriorityQueue emergencyQueue;
    MinHeap eventQueue;
    DatasetGenerator datasetGenerator;

    LaneNode* findLaneNode(int laneID) const;

public:

    VehicleModule();

    ~VehicleModule();

    VehicleModule(const VehicleModule&) = delete;
    VehicleModule& operator=(const VehicleModule&) = delete;

    bool addLane(int laneID, int sourceIntersection,
        int destinationIntersection);

    LaneQueue* getLaneQueue(int laneID);

    const LaneQueue* getLaneQueue(int laneID) const;

    Lane* getLaneByRoute(int sourceIntersection,
        int destinationIntersection) const;
    bool enqueueVehicle(const Vehicle& vehicle, int laneID);
    bool dequeueEmergencyVehicle(Vehicle& removedVehicle);

    bool peekEmergencyVehicle(Vehicle& frontVehicle) const;
};

#endif
