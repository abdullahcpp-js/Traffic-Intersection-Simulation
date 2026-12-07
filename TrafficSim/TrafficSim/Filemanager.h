#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include "Vehicle.h"

class FileManager
{
public:
    bool loadVehiclesfromfile(
        const std::string& filename,
        Vehicle*& vehicles,
        int& vehicleCount
    );

    bool saveVehiclesToFile(
        const std::string& filename,
        const Vehicle* vehicles,
        int vehicleCount
    );

    bool saveResultsToFile(
        const std::string& filename,
        double averageWaitingTime,
        double averageDelay,
        int totalVehicles,
        int maximumCongestion
    );
};

#endif
