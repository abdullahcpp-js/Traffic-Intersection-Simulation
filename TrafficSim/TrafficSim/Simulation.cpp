#include"Simulation.h"
#include<iostream>
#include<iomanip>
using namespace std;

Simulation::Simulation():
	eventQueue(10), currentTime(0.0), processedArrivalEvents(0){}
bool Simulation::initialize(const string& filename)
 {
	cout << "\n============Initialize Simulation===========\n";
	vehicles.clear();
	eventQueue.clear();
	currentTime = 0.0;
	processedArrivalEvents = 0;

	bool loaded = fileManager.loadVehiclesfromfile(filename, vehicles);
	if (!loaded) {
		cout << "Simulation initialization failed. Exiting program.\n";
		return false;
	}
	scheduleArrivalEvents();
	cout << "\nTotal Arrival Events Scheduled: " << eventQueue.getSize() << endl;
	cout << "Simulation initialized successfully.\n";
	return true;
}
void Simulation::scheduleArrivalEvents() {
	for (const Vehicle& vehicle : vehicles) {
		Event newEvent{};
		newEvent.eventTime = vehicle.arrivalTime;
		newEvent.vehicle = vehicle;
		newEvent.type = EventType::VEHICLE_ARRIVAL;
		newEvent.intersectionID = vehicle.source;
		newEvent.laneID = -1;
		eventQueue.insert(newEvent);
	}

}
void Simulation::processArrivalEvent(const Event& event) {
	cout << "\n--------------------------------\n";
	cout << "Vehicle Arrival Event:\n";
	cout << "Simulation Time:x" << currentTime << "seconds\n";
	cout << "Vehicle ID: " << event.vehicle.vehicleId << endl;
	cout << "Number Plate: " << event.vehicle.numberPlate << endl;
	cout << "Vehicle Type: " << event.vehicle.vehicleType << endl;
	cout << "Emergency: " << (event.vehicle.isEmergency ? "Yes" : "No") << endl;
	cout << "Source Intersection: " << event.vehicle.source << endl;
	cout << "Destination Intersection: " << event.vehicle.destination << endl;
	cout << "Arrival Time: " << event.eventTime << " seconds\n";
	cout << "---------------------------\n";
	processedArrivalEvents++;

}
void Simulation::run() {
	cout << "\n===========Starting Simulation=======\n";
	Event currentEvent{};
	while (eventQueue.extractMin(currentEvent))
	{
		currentTime = currentEvent.eventTime;
		if (currentEvent.type == EventType::VEHICLE_ARRIVAL)
		{
			processArrivalEvent(currentEvent);
		}
	}
	cout << "\n==================Simulation Completed=================\n";
	displaySummary();

}
void Simulation::displaySummary()const {
	cout << "\n==========Simulation Summary===========\n";
	cout << fixed << setprecision(2);
	cout << "Total Vehicles Loaded: " << vehicles.size() << endl;
	cout << "Arrival Events Processed: " << processedArrivalEvents << endl;
	cout << "Final Simulation Time: " << currentTime << " seconds\n";
	cout << "Remaining Events: " << eventQueue.getSize() << endl;
	cout << "================================\n";
}