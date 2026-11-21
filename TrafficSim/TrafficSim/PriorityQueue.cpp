
#include "PriorityQueue.h"
#include <iostream>

using namespace std;

PriorityQueue::Node::Node(const Vehicle& v, int p)
    : vehicle(v), priority(p), next(nullptr) {
}

PriorityQueue::PriorityQueue()
    : front(nullptr), rear(nullptr), size(0) {
}

void PriorityQueue::enqueue(const Vehicle& vehicle, int priority)
{
    Node* newNode = new Node(vehicle, priority);

    if (isEmpty())
    {
        front = newNode;
        rear = newNode;
    }
    else if (priority > front->priority)
    {
        newNode->next = front;
        front = newNode;
    }
    else
    {
        Node* current = front;

        while (current->next != nullptr &&
            current->next->priority >= priority)
        {
            current = current->next;
        }

        newNode->next = current->next;
        current->next = newNode;

        if (newNode->next == nullptr)
        {
            rear = newNode;
        }
    }

    size++;
}

bool PriorityQueue::dequeue(Vehicle& removedVehicle, int& removedPriority)
{
    if (isEmpty())
        return false;

    Node* temp = front;

    removedVehicle = temp->vehicle;
    removedPriority = temp->priority;

    front = front->next;

    if (front == nullptr)
        rear = nullptr;

    delete temp;
    size--;

    return true;
}

bool PriorityQueue::peek(Vehicle& frontVehicle, int& frontPriority) const
{
    if (isEmpty())
        return false;

    frontVehicle = front->vehicle;
    frontPriority = front->priority;

    return true;
}

bool PriorityQueue::isEmpty() const
{
    return front == nullptr;
}

int PriorityQueue::getSize() const
{
    return size;
}

void PriorityQueue::display() const
{
    if (isEmpty())
    {
        cout << "Priority Queue is empty.\n";
        return;
    }

    Node* current = front;

    cout << "\nVehicles in Priority Queue:\n";
    cout << "-----------------------------------\n";

    while (current != nullptr)
    {
        cout << "Vehicle ID: "
            << current->vehicle.vehicleId << endl;

        cout << "Number Plate: "
            << current->vehicle.numberPlate << endl;

        cout << "Vehicle Type: "
            << current->vehicle.vehicleType << endl;

        cout << "Emergency: "
            << (current->vehicle.isEmergency ? "Yes" : "No") << endl;

        cout << "Priority: "
            << current->priority << endl;

        cout << "-----------------------------------\n";

        current = current->next;
    }
}

void PriorityQueue::clear()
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

PriorityQueue::~PriorityQueue()
{
    clear();
}
