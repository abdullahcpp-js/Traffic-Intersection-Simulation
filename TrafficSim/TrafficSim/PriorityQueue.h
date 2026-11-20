#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "Vehicle.h"

class PriorityQueue
{
private:

    struct Node
    {
        Vehicle vehicle;
        Node* next;

        Node(const Vehicle& v);
    };

    Node* front;
    Node* rear;
    int size;

public:

    PriorityQueue();

    void enqueue(const Vehicle& vehicle);

    bool dequeue(Vehicle& removedVehicle);

    bool peek(Vehicle& frontVehicle) const;

    bool isEmpty() const;

    int getSize() const;

    void display() const;

    void clear();

    ~PriorityQueue();

};

#endif