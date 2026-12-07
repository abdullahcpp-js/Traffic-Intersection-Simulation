
#include "NetworkModule.h"
#include <iostream>

using namespace std;

NetworkModule::NetworkModule(int maxNodes, int hashSize)
    : roadNetwork(maxNodes), vehicleTable(hashSize)
{
    maxIntersections = maxNodes;
    intersectionCount = 0;

    intersections = new Intersection * [maxIntersections];

    for (int i = 0; i < maxIntersections; i++)
    {
        intersections[i] = nullptr;
    }
}

int NetworkModule::findIntersection(int intersectionID)
{
    for (int i = 0; i < intersectionCount; i++)
    {
        if (intersections[i]->getID() == intersectionID)
            return i;
    }

    return -1;
}

void NetworkModule::addLane(int intersectionID, int laneID)
{
    int index = findIntersection(intersectionID);

    if (index == -1)
    {
        cout << "Intersection not found.\n";
        return;
    }

    intersections[index]->addLane(laneID);
}

void NetworkModule::addIntersection(int intersectionID, int maxLanes)
{
    if (intersectionCount >= maxIntersections)
    {
        cout << "Network is full.\n";
        return;
    }
    if (findIntersection(intersectionID) != -1)
    {
        cout << "Intersection already exists.\n";
        return;
    }

    for (int i = 0; i < intersectionCount; i++)
    {
        // Duplicate IDs are checked by the Graph.
    }

    intersections[intersectionCount] =
        new Intersection(intersectionID, maxLanes);

    roadNetwork.addIntersection(intersectionID);

    intersectionCount++;

    cout << "Intersection " << intersectionID
        << " added successfully.\n";
}

void NetworkModule::addRoad(int source, int destination, double distance)
{
    roadNetwork.addRoad(source, destination, distance);
}


bool NetworkModule::addVehicleToLane(int intersectionID, int laneID,
    const Vehicle& vehicle)
{
    int index = findIntersection(intersectionID);

    if (index == -1)
        return false;

    LaneQueue* lane = intersections[index]->getLane(laneID);

    if (lane == nullptr)
        return false;

    Vehicle copy = vehicle;
    lane->enqueue(copy);
    return true;
    for (int i = 0; i < intersectionCount; i++)
    {
        LaneQueue* lane = intersections[i]->getLane(laneID);

        if (lane != nullptr)
        {
            Vehicle copy = vehicle;
            lane->enqueue(copy);

            return true;
        }
    }

    cout << "Lane not found.\n";
    return false;
}

void NetworkModule::registerVehicle(const Vehicle& vehicle)
{
    vehicleTable.insert(vehicle);
}

bool NetworkModule::searchVehicle(const string& plate,
    Vehicle& foundVehicle)
{
    return vehicleTable.search(plate, foundVehicle);
}

bool NetworkModule::checkRoute(int source, int destination)
{
    return roadNetwork.findRoute(source, destination);
}

void NetworkModule::displayNetwork()
{
    cout << "\n========== COMPLETE ROAD NETWORK ==========\n";

    roadNetwork.displayGraph();

    for (int i = 0; i < intersectionCount; i++)
    {
        intersections[i]->display();
    }
}

void NetworkModule::displayVehicleTable()
{
    vehicleTable.display();
}
void NetworkModule::clearVehicles()
{
    vehicleTable.clear();
}

NetworkModule::~NetworkModule()
{
    for (int i = 0; i < intersectionCount; i++)
    {
        delete intersections[i];
    }

    delete[] intersections;
}
