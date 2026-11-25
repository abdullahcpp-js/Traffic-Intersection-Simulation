#ifndef DATASETGENERATOR_H
#define DATASETGENERATOR_H

#include "Vehicle.h"

class DatasetGenerator
{
private:

    int randomNumber(int minimum, int maximum);

public:

    DatasetGenerator();

    Vehicle generateVehicle(int vehicleID);
};

#endif