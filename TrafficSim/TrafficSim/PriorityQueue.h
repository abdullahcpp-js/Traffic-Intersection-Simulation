
#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "Vehicle.h"

class PriorityQueue
{
private:
    struct Node
    {
        Vehicle vehicle;
        int priority;
        Node* next;

        Node(const Vehicle& v, int p);
    };

    Node* front;
    Node* rear;
    int size;

public:
    PriorityQueue();

    void enqueue(const Vehicle& vehicle, int priority);

    bool dequeue(Vehicle& removedVehicle, int& removedPriority);

    bool peek(Vehicle& frontVehicle, int& frontPriority) const;

    bool isEmpty() const;

    int getSize() const;

    void display() const;

    void clear();

    ~PriorityQueue();
};

#endif
