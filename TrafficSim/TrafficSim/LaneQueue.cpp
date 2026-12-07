#include "LaneQueue.h"
#include <iostream>

using namespace std;

Node::Node(Vehicle& v)
{
    vehicle = v;
    next = nullptr;
}

LaneQueue::LaneQueue(int id) :front(nullptr), rear(nullptr), size(0), laneID(id) {}

bool LaneQueue::isEmpty() const
{
    return front == nullptr;
}

void LaneQueue::enqueue(Vehicle& newVehicle)
{
    Node* newNode = new Node(newVehicle);

    if (isEmpty())
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }

    size++;
}

bool LaneQueue::dequeue(Vehicle& removedVehicle)
{
    if (isEmpty())
    {
        return false;
    }

    Node* temp = front;

    removedVehicle = temp->vehicle;

    front = front->next;

    if (front == nullptr)
    {
        rear = nullptr;
    }

    delete temp;

    size--;

    return true;
}

bool LaneQueue::peek(Vehicle& frontVehicle) const
{
    if (isEmpty())
    {
        return false;
    }

    frontVehicle = front->vehicle;

    return true;
}



int LaneQueue::getSize() const
{
    return size;
}

int LaneQueue::getLaneID() const
{
    return laneID;
}

void LaneQueue::display() const
{
    if (isEmpty())
    {
        cout << "Lane " << laneID << " is empty.\n";
        return;
    }

    Node* current = front;

    cout << "\nVehicles in Lane " << laneID << ":\n";

    cout << "------------------------------------------\n";

    while (current != nullptr)
    {
        cout << "Vehicle ID: "
            << current->vehicle.vehicleId << endl;

        cout << "Number Plate: "
            << current->vehicle.numberPlate << endl;

        cout << "Vehicle Type: "
            << current->vehicle.vehicleType << endl;

        cout << "Emergency: "
            << (current->vehicle.isEmergency ? "Yes" : "No")
            << endl;

        cout << "------------------------------------------\n";

        current = current->next;
    }
}

void LaneQueue::clear()
{
    while (front != nullptr)
    {
        Node* temp = front;

        front = front->next;

        delete temp;
    }

    rear = nullptr;
    size = 0;
}

LaneQueue::~LaneQueue()
{
    clear();
}

