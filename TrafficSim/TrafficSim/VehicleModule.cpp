#include "VehicleModule.h"
#include <iostream>

using namespace std;


VehicleModule::LaneNode::LaneNode(
    int laneID,
    int sourceIntersection,
    int destinationIntersection)
{
    lane = new Lane(
        laneID,
        sourceIntersection,
        destinationIntersection
    );

    next = nullptr;
}

VehicleModule::LaneNode::~LaneNode()
{
    delete lane;
}

VehicleModule::VehicleModule()
    : lanes(nullptr),
    laneCount(0),
    emergencyQueue(),
    eventQueue(),
    datasetGenerator()
{
}
VehicleModule::~VehicleModule()
{
    LaneNode* current = lanes;

    while (current != nullptr)
    {
        LaneNode* temp = current;

        current = current->next;

        delete temp;
    }

    lanes = nullptr;
    laneCount = 0;
}

VehicleModule::LaneNode*
VehicleModule::findLaneNode(int laneID) const
{
    LaneNode* current = lanes;

    while (current != nullptr)
    {
        if (current->lane->getLaneID() == laneID)
        {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

bool VehicleModule::addLane(
    int laneID,
    int sourceIntersection,
    int destinationIntersection)
{
    if (findLaneNode(laneID) != nullptr)
    {
        return false;
    }


    if (getLaneByRoute(
        sourceIntersection,
        destinationIntersection) != nullptr)
    {
        return false;
    }

    LaneNode* newNode = new LaneNode(
        laneID,
        sourceIntersection,
        destinationIntersection
    );


    if (lanes == nullptr)
    {
        lanes = newNode;
    }
    else
    {
        LaneNode* current = lanes;


        while (current->next != nullptr)
        {
            current = current->next;
        }

        current->next = newNode;
    }

    laneCount++;

    return true;
}


LaneQueue* VehicleModule::getLaneQueue(int laneID)
{
    LaneNode* node = findLaneNode(laneID);

    if (node == nullptr)
    {
        return nullptr;
    }

    return &node->lane->getVehicleQueue();
}

const LaneQueue* VehicleModule::getLaneQueue(int laneID) const
{
    LaneNode* node = findLaneNode(laneID);

    if (node == nullptr)
    {
        return nullptr;
    }

    return &node->lane->getVehicleQueue();
}

Lane* VehicleModule::getLaneByRoute(
    int sourceIntersection,
    int destinationIntersection) const
{
    LaneNode* current = lanes;

    while (current != nullptr)
    {
        if (
            current->lane->getSourceIntersection() == sourceIntersection &&
            current->lane->getDestinationIntersection() == destinationIntersection
            )
        {
            return current->lane;
        }

        current = current->next;
    }

    return nullptr;
}


bool VehicleModule::enqueueVehicle(
    const Vehicle& vehicle,
    int laneID)
{

    LaneNode* laneNode = findLaneNode(laneID);

    if (laneNode == nullptr)
    {
        return false;
    }


    if (
        laneNode->lane->getSourceIntersection() != vehicle.source ||
        laneNode->lane->getDestinationIntersection() != vehicle.destination
        )
    {
        return false;
    }
    if (vehicle.isEmergency)
    {
        // Emergency vehicles are kept only in the priority queue.
        emergencyQueue.enqueue(vehicle, vehicle.priority);
    }
    else
    {
        // Normal vehicles are kept in their lane's FIFO queue.
        Vehicle vehicleCopy = vehicle;
        laneNode->lane->getVehicleQueue().enqueue(vehicleCopy);
    }

    return true;
}

bool VehicleModule::dequeueEmergencyVehicle(
    Vehicle& removedVehicle)
{
    int removedPriority = 0;

    if (!emergencyQueue.dequeue(
        removedVehicle,
        removedPriority))
    {
        return false;
    }

    removedVehicle.priority = removedPriority;

    return true;
}

bool VehicleModule::peekEmergencyVehicle(
    Vehicle& frontVehicle) const
{
    int frontPriority = 0;

    if (!emergencyQueue.peek(
        frontVehicle,
        frontPriority))
    {
        return false;
    }

    frontVehicle.priority = frontPriority;

    return true;
}

bool VehicleModule::insertEvent(const Event& event)
{
    eventQueue.insert(event);
    return true;
}

bool VehicleModule::extractNextEvent(Event& removedEvent)
{
    return eventQueue.extractMin(removedEvent);
}

bool VehicleModule::peekNextEvent(Event& earliestEvent) const
{
    return eventQueue.peek(earliestEvent);
}

Vehicle VehicleModule::generateVehicle(int vehicleID)
{
    return datasetGenerator.generateVehicle(vehicleID);
}

int VehicleModule::getLaneCount() const
{
    return laneCount;
}

int VehicleModule::getEmergencyVehicleCount() const
{
    return emergencyQueue.getSize();
}

int VehicleModule::getEventCount() const
{
    return eventQueue.getSize();
}

bool VehicleModule::hasEmergencyVehicles() const
{
    return !emergencyQueue.isEmpty();
}

bool VehicleModule::hasEvents() const
{
    return !eventQueue.isEmpty();
}

void VehicleModule::displayLane(int laneID) const
{
    LaneNode* node = findLaneNode(laneID);

    if (node == nullptr)
    {
        cout << "Lane " << laneID << " was not found.\n";
        return;
    }

    node->lane->getVehicleQueue().display();
}

void VehicleModule::displayEmergencyQueue() const
{
    emergencyQueue.display();
}

void VehicleModule::displayEvents() const
{
    eventQueue.display();
}

void VehicleModule::clearEvents()
{
    eventQueue.clear();
}

void VehicleModule::clearEmergencyQueue()
{
    emergencyQueue.clear();
}

void VehicleModule::clearLanes()
{
    while (lanes != nullptr)
    {
        LaneNode* temp = lanes;
        lanes = lanes->next;
        delete temp;
    }

    laneCount = 0;
}