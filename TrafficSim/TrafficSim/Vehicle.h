
#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
using namespace std;

struct Vehicle
{
    int vehicleId;
    string numberPlate;
    string vehicleType;

    bool isEmergency;
    int priority;

    int source;
    int destination;

    double arrivalTime;
    double waitingTime;
};

#endif
