#include "FileManager.h"
#include <iostream>
#include <fstream>
#include <cstdlib>

using namespace std;

bool FileManager::loadVehiclesfromfile(
    const string& filename,
    Vehicle*& vehicles,
    int& vehicleCount)
{
    vehicles = nullptr;
    vehicleCount = 0;

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Unable to open file: " << filename << endl;
        return false;
    }

    int capacity = 0;
    string line;

    getline(file, line);

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        string fields[8];
        int fieldCount = 0;
        size_t start = 0;
        bool validRow = true;

        for (int i = 0; i < 7; i++)
        {
            size_t comma = line.find(',', start);

            if (comma == string::npos)
            {
                validRow = false;
                break;
            }

            fields[i] = line.substr(start, comma - start);
            start = comma + 1;
            fieldCount++;
        }

        if (validRow && fieldCount == 7)
        {
            if (line.find(',', start) != string::npos)
                validRow = false;
            else
                fields[7] = line.substr(start);
        }

        if (!validRow)
        {
            cout << "Skipping an invalid CSV row.\n";
            continue;
        }

        if (fields[3] != "0" && fields[3] != "1")
        {
            cout << "Skipping row: emergency value must be 0 or 1.\n";
            continue;
        }

        Vehicle vehicle{};

        vehicle.vehicleId = atoi(fields[0].c_str());
        vehicle.numberPlate = fields[1];
        vehicle.vehicleType = fields[2];
        vehicle.isEmergency = (fields[3] == "1");
        vehicle.priority = vehicle.isEmergency ? 3 : 1;
        vehicle.source = atoi(fields[4].c_str());
        vehicle.destination = atoi(fields[5].c_str());
        vehicle.arrivalTime = atof(fields[6].c_str());
        vehicle.waitingTime = atof(fields[7].c_str());

        if (vehicle.vehicleId <= 0 ||
            vehicle.numberPlate.empty() ||
            vehicle.source <= 0 ||
            vehicle.destination <= 0 ||
            vehicle.source == vehicle.destination ||
            vehicle.arrivalTime < 0)
        {
            cout << "Skipping row: invalid vehicle data.\n";
            continue;
        }

        if (vehicleCount == capacity)
        {
            int newCapacity = (capacity == 0) ? 10 : capacity * 2;
            Vehicle* newVehicles = new Vehicle[newCapacity];

            for (int i = 0; i < vehicleCount; i++)
                newVehicles[i] = vehicles[i];

            delete[] vehicles;
            vehicles = newVehicles;
            capacity = newCapacity;
        }

        vehicles[vehicleCount] = vehicle;
        vehicleCount++;
    }

    file.close();

    cout << "\nCSV loading completed.\n";
    cout << "Valid vehicles loaded: " << vehicleCount << endl;

    return vehicleCount > 0;
}

bool FileManager::saveVehiclesToFile(
    const string& filename,
    const Vehicle* vehicles,
    int vehicleCount)
{
    ofstream file(filename);

    if (!file.is_open())
    {
        cout << "Unable to create file: " << filename << endl;
        return false;
    }

    file << "vehicleId,numberPlate,vehicleType,isEmergency,source,destination,arrivalTime,waitingTime\n";

    for (int i = 0; i < vehicleCount; i++)
    {
        file << vehicles[i].vehicleId << ","
            << vehicles[i].numberPlate << ","
            << vehicles[i].vehicleType << ","
            << (vehicles[i].isEmergency ? 1 : 0) << ","
            << vehicles[i].source << ","
            << vehicles[i].destination << ","
            << vehicles[i].arrivalTime << ","
            << vehicles[i].waitingTime << "\n";
    }

    file.close();

    cout << vehicleCount << " vehicle records saved to "
        << filename << endl;

    return true;
}

bool FileManager::saveResultsToFile(
    const string& filename,
    double averageWaitingTime,
    double averageDelay,
    int totalVehicles,
    int maximumCongestion)
{
    ofstream file(filename);

    if (!file.is_open())
    {
        cout << "Unable to create results file: " << filename << endl;
        return false;
    }

    file << "Total Vehicles,Average Waiting Time,Average Delay,Maximum Congestion\n";
    file << totalVehicles << ","
        << averageWaitingTime << ","
        << averageDelay << ","
        << maximumCongestion << "\n";

    file.close();

    cout << "Results saved to " << filename << endl;
    return true;
}
