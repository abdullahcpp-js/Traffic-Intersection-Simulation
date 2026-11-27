#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <string>
#include <vector>
#include "Vehicle.h"

class FileManager
{
public:
    bool loadVehiclesfromfile(
        const std::string& filename,
        std::vector<Vehicle>& vehicles
    );
    bool saveVehiclesToFile(
        const std::string& filename,
        const std::vector<Vehicle>& vehicles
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