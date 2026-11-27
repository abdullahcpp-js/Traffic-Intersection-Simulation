#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <vector>
#include <stdexcept>

#include "Filemanager.h"

using namespace std;
bool FileManager::loadVehiclesfromfile(
    const string& filename,
    vector<Vehicle>& vehicles)
{
    cout << "Current Working Directory: "
        << filesystem::current_path() << endl;

    cout << "File Exists: "
        << filesystem::exists(filename) << endl;

    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "Failed to open file: "
            << filename << endl;

        return false;
    }

    string line;
    getline(file, line);

    int validRecords = 0;
    int invalidRecords = 0;
    int rowNumber = 1;

    while (getline(file, line))
    {
        rowNumber++;

        istringstream ss(line);
        string field;
        vector<string> data;

        while (getline(ss, field, ','))
        {
            data.push_back(field);
        }
        if (data.size() != 8)
        {
            cout << "Invalid row " << rowNumber
                << ": Incorrect number of columns!"
                << endl;

            invalidRecords++;
            continue;
        }

        if (data[3] != "0" && data[3] != "1")
        {
            cout << "Invalid row " << rowNumber
                << ": Emergency status must be 0 or 1!"
                << endl;

            invalidRecords++;
            continue;
        }

        try
        {
            Vehicle v{};

            v.vehicleId = stoi(data[0]);
            v.numberPlate = data[1];
            v.vehicleType = data[2];

            v.isEmergency = (data[3] == "1");
            v.priority = v.isEmergency ? 3 : 1;

            v.source = stoi(data[4]);
            v.destination = stoi(data[5]);

            v.arrivalTime = stod(data[6]);
            v.waitingTime = stod(data[7]);

            vehicles.push_back(v);

            validRecords++;
        }
        catch (const exception& e)
        {
            cout << "Invalid row " << rowNumber
                << ": Incorrect numeric value!"
                << endl;

            invalidRecords++;
            continue;
        }
    }

    file.close();

    cout << "\n========== CSV VALIDATION SUMMARY =========="
        << endl;

    cout << "Valid Records: "
        << validRecords << endl;

    cout << "Invalid Records: "
        << invalidRecords << endl;

    cout << "Total Vehicles Loaded: "
        << vehicles.size() << endl;

    return true;
}

bool FileManager::saveVehiclesToFile(
    const string& filename,
    const vector<Vehicle>& vehicles)
{
    ofstream file(filename);

    if (!file.is_open())
    {
        cout << "Failed to create file: "
            << filename << endl;

        return false;
    }
    file << "vehicleId,"
        << "numberPlate,"
        << "vehicleType,"
        << "isEmergency,"
        << "source,"
        << "destination,"
        << "arrivalTime,"
        << "waitingTime"
        << "\n";

    for (const Vehicle& v : vehicles)
    {
        file << v.vehicleId << ","
            << v.numberPlate << ","
            << v.vehicleType << ","
            << (v.isEmergency ? 1 : 0) << ","
            << v.source << ","
            << v.destination << ","
            << v.arrivalTime << ","
            << v.waitingTime
            << "\n";
    }

    file.close();

    cout << "\nVehicle data successfully saved to: "
        << filename << endl;

    cout << "Total Vehicles Saved: "
        << vehicles.size() << endl;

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
        cout << "Failed to create results file: "
            << filename << endl;

        return false;
    }

    file << "Total Vehicles,"
        << "Average Waiting Time,"
        << "Average Delay,"
        << "Maximum Congestion"
        << "\n";
    file << totalVehicles << ","
        << averageWaitingTime << ","
        << averageDelay << ","
        << maximumCongestion
        << "\n";

    file.close();

    cout << "\nSimulation results successfully saved to: "
        << filename << endl;

    return true;
}