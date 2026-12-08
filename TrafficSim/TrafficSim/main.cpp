#include <iostream>
#include <string>

#include "Common.h"
#include "Vehicle.h"
#include "Event.h"
#include "FileManager.h"
#include "DatasetGenerator.h"
#include "VehicleModule.h"
#include "NetworkModule.h"
#include "Simulation.h"

using namespace std;

const string DATASET_FILE = "dataset/vehicle.csv";

int getLaneIDForRoute(int source, int destination)
{
    int laneID = 0;

    for (int from = 1; from <= 4; from++)
    {
        for (int to = 1; to <= 4; to++)
        {
            if (from == to)
                continue;

            laneID++;

            if (from == source && to == destination)
                return laneID;
        }
    }

    return -1;
}

void setupVehicleLanes(VehicleModule& vehicleModule)
{
    int laneID = 0;

    for (int source = 1; source <= 4; source++)
    {
        for (int destination = 1; destination <= 4; destination++)
        {
            if (source == destination)
                continue;

            laneID++;
            vehicleModule.addLane(laneID, source, destination);
        }
    }
}

void setupNetwork(NetworkModule& network)
{
    for (int i = 1; i <= 4; i++)
        network.addIntersection(i, 3);

    int laneID = 0;

    for (int source = 1; source <= 4; source++)
    {
        for (int destination = 1; destination <= 4; destination++)
        {
            if (source == destination)
                continue;

            laneID++;

            double distance = 1.0 + (source > destination
                ? source - destination
                : destination - source);

            network.addRoad(source, destination, distance);
            network.addLane(source, laneID);
        }
    }
}

bool readInteger(const string& message, int& value)
{
    cout << message;

    if (!(cin >> value))
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number.\n";
        return false;
    }

    return true;
}

void generateDataset()
{
    int totalVehicles;

    if (!readInteger("How many vehicles should be generated? ", totalVehicles))
        return;

    if (totalVehicles < 1 || totalVehicles > 100000)
    {
        cout << "Please enter a value between 1 and 100000.\n";
        return;
    }

    Vehicle* vehicles = new Vehicle[totalVehicles];
    DatasetGenerator generator;
    FileManager fileManager;

    for (int i = 0; i < totalVehicles; i++)
        vehicles[i] = generator.generateVehicle(i + 1);

    if (fileManager.saveVehiclesToFile(
        DATASET_FILE,
        vehicles,
        totalVehicles))
    {
        cout << "Dataset generated successfully.\n";
    }

    delete[] vehicles;
}


void displayVehicleDetails(const Vehicle& vehicle)
{
    cout << "\n---------------------------------------------\n";
    cout << "Vehicle ID: " << vehicle.vehicleId << endl;
    cout << "Number Plate: " << vehicle.numberPlate << endl;
    cout << "Vehicle Type: " << vehicle.vehicleType << endl;
    cout << "Emergency: " << (vehicle.isEmergency ? "Yes" : "No") << endl;
    cout << "Priority: " << vehicle.priority << endl;
    cout << "Source Intersection: " << vehicle.source << endl;
    cout << "Destination Intersection: " << vehicle.destination << endl;
    cout << "Arrival Time: " << vehicle.arrivalTime << endl;
    cout << "Waiting Time: " << vehicle.waitingTime << endl;
    cout << "---------------------------------------------\n";
}

bool loadDatasetIntoModules(
    VehicleModule& vehicleModule,
    NetworkModule& network)
{
    FileManager fileManager;
    Vehicle* vehicles = nullptr;
    int vehicleCount = 0;

    if (!fileManager.loadVehiclesfromfile(
        DATASET_FILE,
        vehicles,
        vehicleCount))
    {
        delete[] vehicles;
        return false;
    }

    vehicleModule.clearLanes();
    vehicleModule.clearEmergencyQueue();
    vehicleModule.clearEvents();
    network.clearVehicles();

    setupVehicleLanes(vehicleModule);

    int loadedCount = 0;
    int failedCount = 0;

    cout << "\n========== LOADED VEHICLE DETAILS ==========\n";

    for (int i = 0; i < vehicleCount; i++)
    {
        Vehicle vehicle = vehicles[i];

        int laneID = getLaneIDForRoute(
            vehicle.source,
            vehicle.destination
        );

        if (laneID == -1 ||
            !network.checkRoute(vehicle.source, vehicle.destination))
        {
            failedCount++;
            continue;
        }

        if (!vehicleModule.enqueueVehicle(vehicle, laneID))
        {
            failedCount++;
            continue;
        }

        network.registerVehicle(vehicle);

        Event arrivalEvent{};
        arrivalEvent.eventTime = vehicle.arrivalTime;
        arrivalEvent.vehicle = vehicle;
        arrivalEvent.type = EventType::VEHICLE_ARRIVAL;
        arrivalEvent.intersectionID = vehicle.source;
        arrivalEvent.laneID = laneID;

        vehicleModule.insertEvent(arrivalEvent);
        displayVehicleDetails(vehicle);
        loadedCount++;
    }

    delete[] vehicles;

    cout << "\nDataset integration completed.\n";
    cout << "Vehicles added to module: " << loadedCount << endl;
    cout << "Vehicles skipped: " << failedCount << endl;
    cout << "Emergency vehicles: "
        << vehicleModule.getEmergencyVehicleCount() << endl;
    cout << "Events in MinHeap: "
        << vehicleModule.getEventCount() << endl;

    return loadedCount > 0;
}

void displayLaneQueues(VehicleModule& vehicleModule)
{
    cout << "\n========== NORMAL VEHICLE LANE QUEUES ==========\n";

    bool foundQueue = false;

    for (int laneID = 1; laneID <= 12; laneID++)
    {
        LaneQueue* queue = vehicleModule.getLaneQueue(laneID);

        if (queue != nullptr && !queue->isEmpty())
        {
            foundQueue = true;

            cout << "\nLane " << laneID
                << " | Vehicles: " << queue->getSize() << endl;

            vehicleModule.displayLane(laneID);
        }
    }

    if (!foundQueue)
        cout << "No normal vehicles are currently loaded into lane queues.\n";

    cout << "Emergency vehicles are stored separately in PriorityQueue.\n";
}

void searchVehicle(NetworkModule& network)
{
    string plate;
    Vehicle foundVehicle{};

    cout << "Enter number plate: ";
    cin >> plate;

    if (network.searchVehicle(plate, foundVehicle))
    {
        cout << "\nVehicle found.\n";
        cout << "Vehicle ID: " << foundVehicle.vehicleId << endl;
        cout << "Number Plate: " << foundVehicle.numberPlate << endl;
        cout << "Vehicle Type: " << foundVehicle.vehicleType << endl;
        cout << "Emergency: "
            << (foundVehicle.isEmergency ? "Yes" : "No") << endl;
        cout << "Priority: " << foundVehicle.priority << endl;
        cout << "Route: " << foundVehicle.source
            << " -> " << foundVehicle.destination << endl;
        cout << "Arrival Time: " << foundVehicle.arrivalTime << endl;
    }
    else
    {
        cout << "Vehicle not found.\n";
    }
}

void runOneSimulation(NetworkModule& network, SignalMode mode)
{
    Simulation simulation(network);

    if (!simulation.initialize(DATASET_FILE, mode))
    {
        cout << "Generate a dataset first, then try again.\n";
        return;
    }

    if (mode == SignalMode::FIXED)
        simulation.run("fixed_results.csv");
    else
        simulation.run("adaptive_results.csv");
}

void compareSimulations(NetworkModule& network)
{
    Simulation fixedSimulation(network);
    Simulation adaptiveSimulation(network);

    cout << "\n========== FIXED-TIME SIMULATION ==========\n";

    if (!fixedSimulation.initialize(DATASET_FILE, SignalMode::FIXED))
    {
        cout << "Generate a dataset first, then try again.\n";
        return;
    }

    fixedSimulation.run("fixed_results.csv");

    cout << "\n========== ADAPTIVE-TIME SIMULATION ==========\n";

    if (!adaptiveSimulation.initialize(DATASET_FILE, SignalMode::ADAPTIVE))
    {
        cout << "Unable to initialize adaptive simulation.\n";
        return;
    }

    adaptiveSimulation.run("adaptive_results.csv");

    cout << "\n========== PERFORMANCE COMPARISON ==========\n";
    cout << "Vehicles processed (fixed): "
        << fixedSimulation.getProcessedVehicles() << endl;
    cout << "Vehicles processed (adaptive): "
        << adaptiveSimulation.getProcessedVehicles() << endl;

    cout << "Fixed average waiting time: "
        << fixedSimulation.getAverageWaitingTime() << " seconds\n";
    cout << "Adaptive average waiting time: "
        << adaptiveSimulation.getAverageWaitingTime() << " seconds\n";

    cout << "Fixed average delay: "
        << fixedSimulation.getAverageDelay() << " seconds\n";
    cout << "Adaptive average delay: "
        << adaptiveSimulation.getAverageDelay() << " seconds\n";

    if (adaptiveSimulation.getAverageWaitingTime() <
        fixedSimulation.getAverageWaitingTime())
    {
        cout << "Adaptive timing produced a lower average waiting time.\n";
    }
    else if (adaptiveSimulation.getAverageWaitingTime() >
        fixedSimulation.getAverageWaitingTime())
    {
        cout << "Fixed timing produced a lower average waiting time.\n";
    }
    else
    {
        cout << "Both modes produced the same average waiting time.\n";
    }
}

void displayMenu()
{
    cout << "\n";
    cout << "====================================================\n";
    cout << "          TRAFFIC INTERSECTION SIMULATION\n";
    cout << "====================================================\n";
    cout << "1. Generate Vehicle Dataset\n";
    cout << "2. Load Dataset into Data Structures\n";
    cout << "3. Display Road Network\n";
    cout << "4. Display Normal Lane Queues\n";
    cout << "5. Display Emergency Priority Queue\n";
    cout << "6. Display Event MinHeap\n";
    cout << "7. Search Vehicle by Number Plate\n";
    cout << "8. Display Vehicle Hash Table\n";
    cout << "9. Run Fixed-Time Simulation\n";
    cout << "10. Run Adaptive-Time Simulation\n";
    cout << "11. Compare Fixed and Adaptive Simulation\n";
    cout << "0. Exit\n";
    cout << "====================================================\n";
}

void clearConsole()
{
    // Windows console (the project is developed in Visual Studio).
    system("cls");
}

void pauseConsole()
{
    cout << "\nPress Enter to return to the main menu...";
    cin.ignore(10000, '\n');
    cin.get();
}

int main()
{
    NetworkModule network(4, 101);
    VehicleModule vehicleModule;

    setupNetwork(network);
    setupVehicleLanes(vehicleModule);

    int choice = -1;

    do
    {
        clearConsole();
        displayMenu();

        if (!readInteger("Enter your choice: ", choice))
        {
            pauseConsole();
            continue;
        }

        switch (choice)
        {
        case 1:
            generateDataset();
            break;

        case 2:
            loadDatasetIntoModules(vehicleModule, network);
            break;

        case 3:
            network.displayNetwork();
            break;

        case 4:
            displayLaneQueues(vehicleModule);
            break;

        case 5:
            vehicleModule.displayEmergencyQueue();
            break;

        case 6:
            vehicleModule.displayEvents();
            break;

        case 7:
            searchVehicle(network);
            break;

        case 8:
            network.displayVehicleTable();
            break;

        case 9:
            runOneSimulation(network, SignalMode::FIXED);
            break;

        case 10:
            runOneSimulation(network, SignalMode::ADAPTIVE);
            break;

        case 11:
            compareSimulations(network);
            break;

        case 0:
            cout << "Exiting Traffic Intersection Simulation.\n";
            break;

        default:
            cout << "Invalid choice. Please select from the menu.\n";
        }

        if (choice != 0)
            pauseConsole();

    } while (choice != 0);

    return 0;
}
