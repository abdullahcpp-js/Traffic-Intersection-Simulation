
#include "Simulation.h"

#include <algorithm>
#include <iomanip>
#include <iostream>

using namespace std;

Simulation::Simulation()
    : eventQueue(50),
    congestionHeap(10000),
    vehicleQueue(1),
    trafficSignal(30, 5, 25),
    currentTime(0.0),
    processedArrivalEvents(0),
    processedDepartureEvents(0),
    totalWaitingTime(0.0),
    totalDelay(0.0),
    greenDuration(25),
    yellowDuration(5),
    redDuration(30),
    laneBusy(false),
    signalChangeScheduled(false)
{}

bool Simulation::initialize(const string& filename)
{
    cout << "\n============ INITIALIZE SIMULATION ============\n";

    vehicles.clear();
    eventQueue.clear();
    vehicleQueue.clear();
    emergencyQueue.clear();
    congestionHeap.clear();

    currentTime = 0.0;
    processedArrivalEvents = 0;
    processedDepartureEvents = 0;

    totalWaitingTime = 0.0;
    totalDelay = 0.0;

    laneBusy = false;
    signalChangeScheduled = false;

    trafficSignal.setTiming(
        redDuration,
        yellowDuration,
        greenDuration
    );

    trafficSignal.setState(SignalState::RED);

    if (!fileManager.loadVehiclesfromfile(filename, vehicles))
    {
        cout << "Simulation initialization failed.\n";
        return false;
    }

    scheduleArrivalEvents();

    bool hasNormalVehicle = false;

    for (const Vehicle& vehicle : vehicles)
    {
        if (!vehicle.isEmergency)
        {
            hasNormalVehicle = true;
            break;
        }
    }

    if (hasNormalVehicle)
    {
        scheduleFirstSignalChange();
    }

    cout << "\nTotal Vehicles Loaded: "
        << vehicles.size() << endl;

    cout << "Total Events Scheduled: "
        << eventQueue.getSize() << endl;

    cout << "Simulation initialized successfully.\n";

    return true;
}

void Simulation::scheduleArrivalEvents()
{
    for (const Vehicle& vehicle : vehicles)
    {
        Event arrivalEvent{};

        arrivalEvent.eventTime = vehicle.arrivalTime;
        arrivalEvent.vehicle = vehicle;
        arrivalEvent.type = EventType::VEHICLE_ARRIVAL;

        arrivalEvent.intersectionID = vehicle.source;
        arrivalEvent.laneID = 1;

        eventQueue.insert(arrivalEvent);
    }
}

void Simulation::scheduleFirstSignalChange()
{
    Event signalEvent{};

    signalEvent.eventTime = redDuration;
    signalEvent.type = EventType::SIGNAL_CHANGE;

    signalEvent.intersectionID = -1;
    signalEvent.laneID = 1;

    eventQueue.insert(signalEvent);

    signalChangeScheduled = true;
}

void Simulation::scheduleNextSignalChange()
{
    bool workRemains =
        processedArrivalEvents < static_cast<int>(vehicles.size()) ||
        !vehicleQueue.isEmpty();

    if (!workRemains || signalChangeScheduled)
    {
        return;
    }

    int duration = redDuration;

    SignalState state = trafficSignal.getState();

    if (state == SignalState::GREEN)
    {
        duration = greenDuration;
    }
    else if (state == SignalState::YELLOW)
    {
        duration = yellowDuration;
    }

    Event signalEvent{};

    signalEvent.eventTime = currentTime + duration;
    signalEvent.type = EventType::SIGNAL_CHANGE;

    signalEvent.intersectionID = -1;
    signalEvent.laneID = 1;

    eventQueue.insert(signalEvent);

    signalChangeScheduled = true;
}

void Simulation::recordCongestion()
{
    int waitingVehicles =
        vehicleQueue.getSize() + emergencyQueue.getSize();

    congestionHeap.insert(waitingVehicles);
}

void Simulation::processArrivalEvent(const Event& event)
{
    const Vehicle& vehicle = event.vehicle;

    cout << "\n----------------------------------------\n";
    cout << "VEHICLE ARRIVAL EVENT\n";

    cout << "Simulation Time: "
        << currentTime << " seconds\n";

    cout << "Vehicle ID: "
        << vehicle.vehicleId << endl;

    cout << "Number Plate: "
        << vehicle.numberPlate << endl;

    cout << "Vehicle Type: "
        << vehicle.vehicleType << endl;

    cout << "Emergency: "
        << (vehicle.isEmergency ? "Yes" : "No") << endl;

    cout << "Source Intersection: "
        << vehicle.source << endl;

    cout << "Destination Intersection: "
        << vehicle.destination << endl;

    cout << "Arrival Time: "
        << vehicle.arrivalTime << " seconds\n";

    if (vehicle.isEmergency)
    {
        emergencyQueue.enqueue(
            vehicle,
            vehicle.priority
        );

        cout << "Added to emergency priority queue.\n";
    }
    else
    {
        Vehicle queuedVehicle = vehicle;

        vehicleQueue.enqueue(queuedVehicle);

        cout << "Added to normal lane queue.\n";
    }

    processedArrivalEvents++;

    recordCongestion();

    cout << "Normal Queue Size: "
        << vehicleQueue.getSize() << endl;

    cout << "Emergency Queue Size: "
        << emergencyQueue.getSize() << endl;

    cout << "----------------------------------------\n";

    dispatchNextVehicle();
}

void Simulation::processSignalChangeEvent()
{
    signalChangeScheduled = false;

    bool workRemains =
        processedArrivalEvents < static_cast<int>(vehicles.size()) ||
        !vehicleQueue.isEmpty();

    if (!workRemains)
    {
        return;
    }

    trafficSignal.changeSignal();

    cout << "\n========== TRAFFIC SIGNAL CHANGE ==========\n";

    trafficSignal.display();

    dispatchNextVehicle();

    scheduleNextSignalChange();
}

void Simulation::dispatchNextVehicle()
{
    if (laneBusy)
    {
        return;
    }

    Vehicle nextVehicle{};

    int priority = 0;

    bool vehicleFound = false;

    // Emergency vehicles get priority.
    if (emergencyQueue.dequeue(nextVehicle, priority))
    {
        vehicleFound = true;

        cout << "\nEmergency priority selected: "
            << nextVehicle.numberPlate
            << " (Priority " << priority << ")\n";
    }

    // Normal vehicles move only when the signal is GREEN.
    else if (trafficSignal.getState() == SignalState::GREEN)
    {
        if (vehicleQueue.dequeue(nextVehicle))
        {
            vehicleFound = true;

            cout << "\nNormal vehicle selected from lane queue: "
                << nextVehicle.numberPlate << endl;
        }
    }

    if (vehicleFound)
    {
        recordCongestion();

        scheduleDepartureEvent(nextVehicle);
    }
}

void Simulation::scheduleDepartureEvent(const Vehicle& vehicle)
{
    Event departureEvent{};

    departureEvent.eventTime = currentTime + 1.0;

    departureEvent.vehicle = vehicle;

    departureEvent.type = EventType::VEHICLE_DEPARTURE;

    departureEvent.intersectionID = vehicle.source;
    departureEvent.laneID = 1;

    eventQueue.insert(departureEvent);

    laneBusy = true;

    cout << "Departure scheduled for "
        << vehicle.numberPlate
        << " at "
        << departureEvent.eventTime
        << " seconds.\n";
}

void Simulation::processDepartureEvent(const Event& event)
{
    laneBusy = false;

    Vehicle completedVehicle = event.vehicle;

    // One second is reserved for vehicle movement.
    double waitingTime =
        (currentTime - 1.0) - completedVehicle.arrivalTime;

    waitingTime = max(0.0, waitingTime);

    completedVehicle.waitingTime = waitingTime;

    totalWaitingTime += waitingTime;
    totalDelay += waitingTime;

    processedDepartureEvents++;

    cout << "\n========== VEHICLE DEPARTURE ==========\n";

    cout << "Vehicle: "
        << completedVehicle.numberPlate << endl;

    cout << "Route: Intersection "
        << completedVehicle.source
        << " -> Intersection "
        << completedVehicle.destination << endl;

    cout << "Waiting Time: "
        << waitingTime << " seconds\n";

    cout << "Vehicle successfully passed the intersection.\n";

    dispatchNextVehicle();
}

void Simulation::run()
{
    cout << "\n=========== STARTING TRAFFIC SIMULATION ===========\n";

    Event currentEvent{};

    while (eventQueue.extractMin(currentEvent))
    {
        currentTime = currentEvent.eventTime;

        switch (currentEvent.type)
        {
        case EventType::VEHICLE_ARRIVAL:

            processArrivalEvent(currentEvent);
            break;

        case EventType::SIGNAL_CHANGE:

            processSignalChangeEvent();
            break;

        case EventType::VEHICLE_DEPARTURE:

            processDepartureEvent(currentEvent);
            break;
        }
    }

    cout << "\n================ SIMULATION COMPLETED ================\n";

    displaySummary();

    int maximumCongestion = congestionHeap.isEmpty()
        ? 0
        : congestionHeap.getMax();

    fileManager.saveResultsToFile(
        "simulation_results.csv",
        getAverageWaitingTime(),
        getAverageDelay(),
        processedDepartureEvents,
        maximumCongestion
    );
}

void Simulation::displaySummary()
{
    int maximumCongestion = congestionHeap.isEmpty()
        ? 0
        : congestionHeap.getMax();

    cout << "\n============== SIMULATION SUMMARY ==============\n";

    cout << fixed << setprecision(2);

    cout << "Total Vehicles Loaded: "
        << vehicles.size() << endl;

    cout << "Arrival Events Processed: "
        << processedArrivalEvents << endl;

    cout << "Vehicles Successfully Passed: "
        << processedDepartureEvents << endl;

    cout << "Vehicles Still in Normal Queue: "
        << vehicleQueue.getSize() << endl;

    cout << "Emergency Vehicles Still Waiting: "
        << emergencyQueue.getSize() << endl;

    cout << "Average Waiting Time: "
        << getAverageWaitingTime() << " seconds\n";

    cout << "Average Delay: "
        << getAverageDelay() << " seconds\n";

    cout << "Maximum Congestion: "
        << maximumCongestion << " vehicles\n";

    cout << "Final Simulation Time: "
        << currentTime << " seconds\n";

    cout << "=================================================\n";
}

double Simulation::getAverageWaitingTime() const
{
    if (processedDepartureEvents == 0)
    {
        return 0.0;
    }

    return totalWaitingTime / processedDepartureEvents;
}

double Simulation::getAverageDelay() const
{
    if (processedDepartureEvents == 0)
    {
        return 0.0;
    }

    return totalDelay / processedDepartureEvents;
}

int Simulation::getProcessedVehicles() const
{
    return processedDepartureEvents;
}
