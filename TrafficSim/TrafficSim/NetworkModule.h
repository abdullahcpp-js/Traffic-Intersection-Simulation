
#ifndef NETWORKMODULE_H
#define NETWORKMODULE_H

#include "Graph.h"
#include "Intersection.h"
#include "HashTable.h"
#include "Vehicle.h"

class NetworkModule
{
private:
    Graph roadNetwork;
    HashTable vehicleTable;

    Intersection** intersections;

    int intersectionCount;
    int maxIntersections;

    int findIntersection(int intersectionID);

public:
    NetworkModule(int maxNodes, int hashSize);

    void addIntersection(int intersectionID, int maxLanes);

    void addRoad(int source, int destination, double distance);

    void addLane(int intersectionID, int laneID);

    bool addVehicleToLane(int intersectionID, int laneID,
        const Vehicle& vehicle);

    void registerVehicle(const Vehicle& vehicle);

    bool searchVehicle(const string& plate, Vehicle& foundVehicle);

    bool checkRoute(int source, int destination);

    void displayNetwork();

    void displayVehicleTable();
    void clearVehicles();
    ~NetworkModule();
};

#endif
