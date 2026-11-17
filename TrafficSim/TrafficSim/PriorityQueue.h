
#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "Vehicle.h"

struct PriorityNode
{
    Vehicle vehicle;
    int priority;
    PriorityNode* next;

    PriorityNode(Vehicle& v, int p);
};

class PriorityQueue
{
private:
    PriorityNode* front;
    PriorityNode* rear;

    int size;

public:
    PriorityQueue();

    void enqueue(Vehicle& vehicle, int priority);

    bool dequeue(Vehicle& removedVehicle, int& removedPriority);

    bool peek(Vehicle& frontVehicle, int& frontPriority);

    bool isEmpty();

    int getSize();

    void display();

    void clear();

    ~PriorityQueue();
};

#endif
