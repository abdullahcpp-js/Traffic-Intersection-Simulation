#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include<string>
#include<vector>
#include"Vehicle.h"
class FileManager {
public:
	bool loadVehiclesfromfile(const std::string& filename, std::vector<Vehicle>& vehicles);
};
#endif // !FILEMANAGER_H
