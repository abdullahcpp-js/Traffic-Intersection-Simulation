#ifndef LANEQUEUE_H
#define LANEQUEUE_H

#include "Vehicle.h"

struct Node
{
	Vehicle vehicle;
	Node* next;
	Node(Vehicle& v);
};

class LaneQueue
{
public:
	Node* front;
	Node* rear;
	int size;
	int laneID;
	LaneQueue(int id = 0);
	void enqueue(Vehicle& newVehicle);
	bool dequeue(Vehicle& removedVehicle);
	bool peek(Vehicle& frontVehicle) const;
	bool isEmpty() const;
	int getLaneID() const;
	int getSize() const;
	void clear();
	void display() const;
	~LaneQueue();
};

#endif