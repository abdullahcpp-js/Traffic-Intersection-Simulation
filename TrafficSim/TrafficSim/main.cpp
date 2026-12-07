#include "TrafficSignal.h"
#include <iostream>
#include "Vehicle.h"
#include "Event.h"
#include "LaneQueue.h"
#include "PriorityQueue.h"
#include "MaxHeap.h"
#include "FileManager.h"
#include "Intersection.h"
#include "Graph.h"
#include <vector>
#include "Simulation.h"
#include "HashTable.h"
#include "NetworkModule.h"
using namespace std;

Vehicle createVehicle(int id,string plate,string type,bool emergency,int source,int destination,double arrivalTime)
{
    Vehicle vehicle{};

    vehicle.vehicleId = id;
    vehicle.numberPlate = plate;
    vehicle.vehicleType = type;
    vehicle.isEmergency = emergency;
    vehicle.priority = emergency ? 3 : 1;
    vehicle.source = source;
    vehicle.destination = destination;
    vehicle.arrivalTime = arrivalTime;
    vehicle.waitingTime = 0;

    return vehicle;
}

void demonstrateVehicles()
{
    cout << "\n========== VEHICLE DEMONSTRATION ==========\n";

    Vehicle car = createVehicle(1, "CAR-101", "Car", false, 1, 3, 2.5);

    Vehicle ambulance = createVehicle(2, "AMB-202", "Ambulance", true, 2, 4, 3.0);

    cout << "Vehicle ID: " << car.vehicleId << endl;
    cout << "Number Plate: " << car.numberPlate << endl;
    cout << "Vehicle Type: " << car.vehicleType << endl;
    cout << "Emergency: "<< (car.isEmergency ? "Yes" : "No") << endl;

    cout << "\nVehicle ID: " << ambulance.vehicleId << endl;
    cout << "Number Plate: " << ambulance.numberPlate << endl;
    cout << "Vehicle Type: " << ambulance.vehicleType << endl;
    cout << "Emergency: "<< (ambulance.isEmergency ? "Yes" : "No") << endl;
}

void demonstrateEvents()
{
    cout << "\n========== EVENT DEMONSTRATION ==========\n";

    Event arrivalEvent{};

    arrivalEvent.eventTime = 5.5;
    arrivalEvent.type = EventType::VEHICLE_ARRIVAL;

    arrivalEvent.vehicle = createVehicle(3, "CAR-303", "Car", false, 1, 2, 5.5);

    arrivalEvent.intersectionID = 1;
    arrivalEvent.laneID = 2;

    cout << "Event Time: " << arrivalEvent.eventTime << endl;

    cout << "Event Type: ";

    if (arrivalEvent.type == EventType::VEHICLE_ARRIVAL)
    {
        cout << "Vehicle Arrival\n";
    }
    else
    {
        cout << "Signal Change\n";
    }

    cout << "Vehicle Plate: "
        << arrivalEvent.vehicle.numberPlate << endl;

    cout << "Intersection ID: "<< arrivalEvent.intersectionID << endl;

    cout << "Lane ID: "<< arrivalEvent.laneID << endl;
}

void demonstrateLaneQueue()
{
    cout << "\n========== LANE QUEUE DEMONSTRATION ==========\n";

    LaneQueue lane1(1);

    Vehicle car = createVehicle(10, "CAR-101", "Car", false, 1, 3, 1.0);

    Vehicle bus = createVehicle(11, "BUS-202", "Bus", false, 1, 4, 2.0);

    Vehicle truck = createVehicle(12, "TRK-303", "Truck", false, 1, 2, 3.0);

    cout << "\nInserting vehicles into Lane 1...\n";

    lane1.enqueue(car);
    lane1.enqueue(bus);
    lane1.enqueue(truck);

    cout << "\nLane ID: " << lane1.getLaneID() << endl;
    cout << "Queue Size: " << lane1.getSize() << endl;

    lane1.display();

    Vehicle frontVehicle{};

    if (lane1.peek(frontVehicle))
    {
        cout << "\nFirst vehicle: "<< frontVehicle.numberPlate << endl;
    }

    Vehicle removedVehicle{};

    if (lane1.dequeue(removedVehicle))
    {
        cout << "\nRemoved Vehicle: "<< removedVehicle.numberPlate << endl;
    }

    cout << "\nLane after dequeue:\n";

    lane1.display();

    cout << "\nRemaining Vehicles: "<< lane1.getSize() << endl;
}

void demonstratePriorityQueue()
{
    cout << "\n========== PRIORITY QUEUE DEMONSTRATION ==========\n";

    PriorityQueue emergencyQueue;

    Vehicle ambulance = createVehicle(20, "AMB-101", "Ambulance", true, 1, 3, 1.0);

    Vehicle fireTruck = createVehicle(21, "FIRE-202", "Fire Truck", true, 2, 4, 2.0);

    Vehicle police = createVehicle(22, "POL-303", "Police Vehicle", true, 3, 1, 3.0);

    cout << "\nInserting emergency vehicles...\n";

    emergencyQueue.enqueue(ambulance, 3);
    emergencyQueue.enqueue(fireTruck, 2);
    emergencyQueue.enqueue(police, 3);

    cout << "\nPriority Queue Size: "<< emergencyQueue.getSize() << endl;

    emergencyQueue.display();

    Vehicle frontVehicle{};
    int frontPriority;

    if (emergencyQueue.peek(frontVehicle, frontPriority))
    {
        cout << "\nNext emergency vehicle: "<< frontVehicle.numberPlate << endl;

        cout << "Priority: "<< frontPriority << endl;
    }

    cout << "\nProcessing Emergency Vehicles:\n";

    Vehicle removedVehicle{};
    int removedPriority;

    while (emergencyQueue.dequeue(removedVehicle, removedPriority))
    {
        cout << "Vehicle: "
            << removedVehicle.numberPlate
            << " | Type: "
            << removedVehicle.vehicleType
            << " | Priority: "
            << removedPriority << endl;
    }

    cout << "\nRemaining Emergency Vehicles: "
        << emergencyQueue.getSize() << endl;
}

void demonstrateTrafficSignal()
{
    cout << "\n========== TRAFFIC SIGNAL DEMONSTRATION ==========\n";

    TrafficSignal signal(10, 3, 8);

    cout << "\nInitial Signal:\n";
    signal.display();

    cout << "\nChanging Signal:\n";
    signal.changeSignal();
    signal.display();

    cout << "\nUpdating Time by 4 seconds:\n";
    signal.updateTime(4);
    signal.display();

    cout << "\nUpdating Time by 8 seconds:\n";
    signal.updateTime(8);
    signal.display();

    cout << "\nManually Changing Signal to RED:\n";
    signal.setState(SignalState::RED);
    signal.display();
}

void demonstrateMaxHeap()
{
    cout << "\n========== MAX HEAP DEMONSTRATION ==========\n";

    MaxHeap congestionHeap(10);

    cout << "\nInserting intersection congestion values...\n";

    congestionHeap.insert(12);
    congestionHeap.insert(35);
    congestionHeap.insert(8);
    congestionHeap.insert(24);

    cout << "\nCurrent MaxHeap:\n";
    congestionHeap.Display();

    cout << "\nMaximum Congestion: "
        << congestionHeap.getMax() << endl;

    cout << "\nExtracting maximum congestion...\n";

    int removed = congestionHeap.extractMax();

    cout << "Removed congestion: " << removed << endl;

    cout << "\nHeap after extraction:\n";
    congestionHeap.Display();

    cout << "\nNew Maximum Congestion: "
        << congestionHeap.getMax() << endl;
}

void demonstrateMaxHeapEdgeCases()
{
    cout << "\n========== MAX HEAP EDGE CASE TESTING ==========\n";
    cout << "\nTEST 1: Extracting from an empty heap\n";

    MaxHeap emptyHeap(3);

    int result = emptyHeap.extractMax();

    cout << "Returned value: " << result << endl;
    cout << "\nTEST 2: Inserting into a full heap\n";

    MaxHeap fullHeap(3);

    fullHeap.insert(10);
    fullHeap.insert(20);
    fullHeap.insert(30);
    fullHeap.insert(40);

    cout << "Heap after insertion attempts:\n";
    fullHeap.Display();
    cout << "\nTEST 3: Extracting all elements\n";

    MaxHeap orderHeap(5);

    orderHeap.insert(15);
    orderHeap.insert(40);
    orderHeap.insert(10);
    orderHeap.insert(30);
    orderHeap.insert(20);

    cout << "Extracted values: ";

    while (!orderHeap.isEmpty())
    {
        cout << orderHeap.extractMax() << " ";
    }

    cout << "\nHeap testing completed!\n";
}


void demonstrateFileManager()
{
    cout << "\n========== FILE MANAGER DEMONSTRATION ==========\n";

    FileManager manager;

    Vehicle* vehicles = nullptr;
    int vehicleCount = 0;

    bool success = manager.loadVehiclesfromfile(
        "Dataset/vehicle.csv",
        vehicles,
        vehicleCount
    );

    if (success)
    {
        cout << "\nLoaded Vehicle Records:\n";

        for (int i = 0; i < vehicleCount; i++)
        {
            cout << "\nVehicle ID: " << vehicles[i].vehicleId;
            cout << "\nNumber Plate: " << vehicles[i].numberPlate;
            cout << "\nVehicle Type: " << vehicles[i].vehicleType;

            cout << "\nEmergency: "
                << (vehicles[i].isEmergency ? "Yes" : "No");

            cout << "\nSource: " << vehicles[i].source;
            cout << "\nDestination: " << vehicles[i].destination;
            cout << "\nArrival Time: " << vehicles[i].arrivalTime;
            cout << "\nWaiting Time: " << vehicles[i].waitingTime;

            cout << "\n-----------------------------\n";
        }
    }
    else
    {
        cout << "Unable to load vehicle dataset!" << endl;
    }

    delete[] vehicles;
    vehicles = nullptr;
}


void demonstrateIntersection()
{
    cout << "\n========== INTERSECTION DEMONSTRATION ==========\n";

    Intersection intersection(1, 4);

    intersection.addLane(1);
    intersection.addLane(2);

    Vehicle car = createVehicle(30, "CAR-301", "Car", false, 1, 2, 1.0);

    Vehicle bus = createVehicle(31, "BUS-302", "Bus", false, 1, 3, 2.0);

    Vehicle ambulance = createVehicle(32, "AMB-303", "Ambulance", true, 2, 4, 3.0);

    intersection.getLane(1)->enqueue(car);
    intersection.getLane(1)->enqueue(bus);

    intersection.getLane(2)->enqueue(ambulance);

    intersection.display();
}

void demonstrateGraph()
{
    cout << "\n========== GRAPH DEMONSTRATION ==========\n";

    Graph roadNetwork(5);

    roadNetwork.addIntersection(1);
    roadNetwork.addIntersection(2);
    roadNetwork.addIntersection(3);
    roadNetwork.addIntersection(4);

    roadNetwork.addRoad(1, 2, 2.5);
    roadNetwork.addRoad(1, 3, 4.0);
    roadNetwork.addRoad(2, 3, 1.5);
    roadNetwork.addRoad(3, 4, 3.0);

    roadNetwork.displayGraph();

    cout << "\nChecking routes:\n";

    if (roadNetwork.findRoute(1, 4))
        cout << "Route exists from 1 to 4.\n";
    else
        cout << "No route found.\n";

    if (roadNetwork.findRoute(4, 1))
        cout << "Route exists from 4 to 1.\n";
    else
        cout << "No route found.\n";
}

void demonstrateSimulationEngine()
{
    cout << "\n========== SIMULATION ENGINE DEMONSTRATION ==========\n";

    
    NetworkModule network(5, 100);

    
    network.addIntersection(1, 4);
    network.addIntersection(2, 4);
    network.addIntersection(3, 4);
    network.addIntersection(4, 4);

    network.addRoad(1, 2, 2.5);
    network.addRoad(1, 3, 4.0);
    network.addRoad(1, 4, 5.0);

    network.addRoad(2, 1, 2.5);
    network.addRoad(2, 3, 1.5);
    network.addRoad(2, 4, 3.0);

    network.addRoad(3, 1, 4.0);
    network.addRoad(3, 2, 1.5);
    network.addRoad(3, 4, 3.0);

    network.addRoad(4, 1, 5.0);
    network.addRoad(4, 2, 3.0);
    network.addRoad(4, 3, 3.0);

 
    Simulation simulation(network);

 
    if (simulation.initialize("dataset/vehicle.csv", SignalMode::ADAPTIVE))
    {
      
        simulation.run();
    }
    else
    {
        cout << "Unable to start simulation!\n";
    }
}

void demonstrateHashTable()
{
    cout << "\n========== HASH TABLE DEMONSTRATION ==========\n";

    HashTable vehicleTable(10);

    Vehicle car = createVehicle(40, "CAR-301", "Car", false, 1, 2, 1.0);
    Vehicle bus = createVehicle(41, "BUS-302", "Bus", false, 2, 3, 2.0);
    Vehicle ambulance = createVehicle(42, "AMB-303", "Ambulance", true, 3, 4, 3.0);

    vehicleTable.insert(car);
    vehicleTable.insert(bus);
    vehicleTable.insert(ambulance);

    vehicleTable.display();

    Vehicle foundVehicle;

    cout << "\nSearching for CAR-301:\n";

    if (vehicleTable.search("CAR-301", foundVehicle))
        cout << "Vehicle found: " << foundVehicle.numberPlate << endl;
    else
        cout << "Vehicle not found.\n";

    cout << "\nRemoving BUS-302:\n";

    if (vehicleTable.remove("BUS-302"))
        cout << "Vehicle removed successfully.\n";
    else
        cout << "Vehicle not found.\n";

    vehicleTable.display();
}


void demonstrateNetworkModule()
{
    cout << "\n========== NETWORK MODULE DEMONSTRATION ==========\n";

    NetworkModule network(5, 10);

    network.addIntersection(1, 3);
    network.addIntersection(2, 3);
    network.addIntersection(3, 3);

    network.addLane(1, 1);
    network.addLane(1, 2);
    network.addLane(2, 1);

    network.addRoad(1, 2, 2.5);
    network.addRoad(2, 3, 3.0);
    network.addRoad(1, 3, 5.0);

    Vehicle car = createVehicle(
        50, "CAR-501", "Car", false, 1, 2, 1.0);

    Vehicle ambulance = createVehicle(
        51, "AMB-502", "Ambulance", true, 1, 3, 2.0);

    network.addVehicleToLane(1, 1, car);
    network.addVehicleToLane(1, 2, ambulance);

    network.registerVehicle(car);
    network.registerVehicle(ambulance);

    network.displayNetwork();

    cout << "\nChecking route from 1 to 3:\n";

    if (network.checkRoute(1, 3))
        cout << "Route exists.\n";
    else
        cout << "No route found.\n";

    Vehicle found;

    cout << "\nSearching for AMB-502:\n";

    if (network.searchVehicle("AMB-502", found))
        cout << "Vehicle found: " << found.numberPlate << endl;
    else
        cout << "Vehicle not found.\n";

    network.displayVehicleTable();
}

int main()
{
    cout << "============================================\n";
    cout << "       TRAFFIC INTERSECTION SIMULATION\n";
    cout << "          CURRENT MODULE DEMO\n";
    cout << "============================================\n";

    demonstrateVehicles();
    demonstrateEvents();
    demonstrateLaneQueue();
    demonstratePriorityQueue();
    demonstrateTrafficSignal();
    demonstrateMaxHeap();
    demonstrateMaxHeapEdgeCases();
    demonstrateFileManager();
    demonstrateIntersection();
    demonstrateGraph();
	demonstrateSimulationEngine();
    demonstrateHashTable();
    demonstrateNetworkModule();
    return 0;
}