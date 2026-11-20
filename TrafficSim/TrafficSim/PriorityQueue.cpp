#include "PriorityQueue.h"
#include <iostream>

using namespace std;

PriorityQueue::Node::Node(const Vehicle& v)
    : vehicle(v), next(nullptr){}

PriorityQueue::PriorityQueue()
    : front(nullptr), rear(nullptr), size(0){}

void PriorityQueue::enqueue(const Vehicle& vehicle)
{
    Node* newNode = new Node(vehicle);

    if (isEmpty())
    {
        front = newNode;
        rear = newNode;
    }
    else if (vehicle.priority > front->vehicle.priority)
    {
        newNode->next = front;
        front = newNode;
    }
    else
    {
        Node* current = front;

        while (current->next != nullptr &&
            current->next->vehicle.priority >= vehicle.priority)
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

bool PriorityQueue::dequeue(Vehicle& removedVehicle)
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

bool PriorityQueue::peek(Vehicle& frontVehicle) const
{
    if (isEmpty())
    {
        return false;
    }

    frontVehicle = front->vehicle;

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
            << current->vehicle.vehicleID << endl;

        cout << "Number Plate: "
            << current->vehicle.numberPlate << endl;

        cout << "Vehicle Type: "
            << current->vehicle.vehicleType << endl;

        cout << "Emergency: "
            << (current->vehicle.isEmergency ? "Yes" : "No") << endl;

        cout << "Priority: "
            << current->vehicle.priority << endl;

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
