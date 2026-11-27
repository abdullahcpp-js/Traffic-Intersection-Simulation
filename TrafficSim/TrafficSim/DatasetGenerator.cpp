#include "DatasetGenerator.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

DatasetGenerator::DatasetGenerator()
{
    srand(static_cast<unsigned int>(time(0)));
}

int DatasetGenerator::randomNumber(int minimum, int maximum)
{
    return minimum + rand() % (maximum - minimum + 1);
}

Vehicle DatasetGenerator::generateVehicle(int vehicleID)
{
    Vehicle vehicle{};

    vehicle.vehicleId = vehicleID;

    vehicle.numberPlate = "VH" + to_string(vehicleID);

    while (vehicle.numberPlate.length() < 8)
    {
        vehicle.numberPlate.insert(2, "0");
    }

    vehicle.isEmergency = (randomNumber(1, 20) == 1);

    if (vehicle.isEmergency)
    {
        int type = randomNumber(1, 3);

        if (type == 1)
        {
            vehicle.vehicleType = "Ambulance";
        }
        else if (type == 2)
        {
            vehicle.vehicleType = "FireTruck";
        }
        else
        {
            vehicle.vehicleType = "PoliceVehicle";
        }

        vehicle.priority = 3;
    }
    else
    {
        int type = randomNumber(1, 4);

        if (type == 1)
        {
            vehicle.vehicleType = "Car";
        }
        else if (type == 2)
        {
            vehicle.vehicleType = "Bus";
        }
        else if (type == 3)
        {
            vehicle.vehicleType = "Truck";
        }
        else
        {
            vehicle.vehicleType = "Motorcycle";
        }

        vehicle.priority = 1;
    }

    vehicle.source = randomNumber(1, 4);

    do
    {
        vehicle.destination = randomNumber(1, 4);
    } while (vehicle.source == vehicle.destination);

    vehicle.arrivalTime = randomNumber(0, 99999) / 100.0;

    vehicle.waitingTime = 0.0;

    return vehicle;
}
