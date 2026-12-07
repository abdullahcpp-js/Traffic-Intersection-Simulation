
#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
using namespace std;

struct Vehicle
{
    int vehicleId = 0;
    string numberPlate = "";
    string vehicleType = "";

    bool isEmergency = false;
    int priority = 1;

    int source = 0;
    int destination = 0;

    double arrivalTime = 0.0;
    double waitingTime = 0.0;
};

#endif
