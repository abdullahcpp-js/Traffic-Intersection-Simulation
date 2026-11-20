#ifndef VEHICLE_H
#define VEHICLE_H

#include<string>
using namespace std;

class Vehicle
{
public:
	int vehicleId;
	int priority;
	string numberPlate;
	string vehicleType;
	bool isEmergency;
	int source;
	int destination;
	double arrivalTime;
	double waitingTime;
};

#endif 