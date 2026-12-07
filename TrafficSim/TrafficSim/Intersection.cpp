
#include "Intersection.h"
#include <iostream>

using namespace std;

Intersection::Intersection(int id, int maxLanes)
{
    intersectionID = id;

    capacity = maxLanes;
    laneCount = 0;

    lanes = new LaneQueue * [capacity];
    signals = new TrafficSignal[capacity];

    for (int i = 0; i < capacity; i++)
    {
        lanes[i] = nullptr;
    }
}
int Intersection::getID()
{
    return intersectionID;
}
void Intersection::addLane(int laneID)
{
    if (laneCount >= capacity)
    {
        cout << "Intersection is full. Cannot add more lanes.\n";
        return;
    }

    lanes[laneCount] = new LaneQueue(laneID);

    laneCount++;
}

LaneQueue* Intersection::getLane(int laneID)
{
    for (int i = 0; i < laneCount; i++)
    {
        if (lanes[i]->getLaneID() == laneID)
        {
            return lanes[i];
        }
    }

    return nullptr;
}

TrafficSignal* Intersection::getSignal(int laneID)
{
    for (int i = 0; i < laneCount; i++)
    {
        if (lanes[i]->getLaneID() == laneID)
        {
            return &signals[i];
        }
    }

    return nullptr;
}

int Intersection::getTotalVehicles()
{
    int total = 0;

    for (int i = 0; i < laneCount; i++)
    {
        total += lanes[i]->getSize();
    }

    return total;
}

void Intersection::display()
{
    cout << "\n========== INTERSECTION ==========\n";

    cout << "Intersection ID: " << intersectionID << endl;
    cout << "Number of Lanes: " << laneCount << endl;
    cout << "Total Vehicles: " << getTotalVehicles() << endl;

    for (int i = 0; i < laneCount; i++)
    {
        cout << "\nLane " << lanes[i]->getLaneID() << endl;

        lanes[i]->display();

        cout << "\nTraffic Signal:\n";
        signals[i].display();
    }
}

Intersection::~Intersection()
{
    for (int i = 0; i < laneCount; i++)
    {
        delete lanes[i];
    }

    delete[] lanes;
    delete[] signals;
}
