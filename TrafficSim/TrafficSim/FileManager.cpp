#include<iostream>
#include<fstream>
#include<sstream>
#include <filesystem>
#include<vector>
#include "Filemanager.h"
using namespace std;
bool FileManager::loadVehiclesfromfile(const string& filename, vector<Vehicle>& vehicles) {
	cout << "Current Working Directory: "
		<< filesystem::current_path() << endl;

	cout << "File Exists: "
		<< filesystem::exists(filename) << endl;
	
	
	ifstream file(filename);
	if (!file.is_open()) {
		cout << "Failed to open file: " << filename << endl;
		return false;
	}	
	string line;
	getline(file, line); 
	while (getline(file, line)) {
		istringstream ss(line);
		string feild;
		vector<string> data;
		while (getline(ss, feild, ',')) {
			data.push_back(feild);
		}
		if (data.size() < 8) {
			cout << "Invalid CSV row!" << endl;
			file.close();
			return false;
		}
		Vehicle v;

		v.vehicleId = stoi(data[0]);
		v.numberPlate = data[1];
		v.vehicleType = data[2];
		v.isEmergency = (data[3] == "1");
		v.source = stoi(data[4]);
		v.destination = stoi(data[5]);
		v.arrivalTime = stod(data[6]);
		v.waitingTime = stod(data[7]);

		vehicles.push_back(v);
	} 
	file.close();
	cout << "Vehicles loaded successfully from file: " << endl;
	cout << "Total vehicles loaded: " << vehicles.size() << endl;
}

