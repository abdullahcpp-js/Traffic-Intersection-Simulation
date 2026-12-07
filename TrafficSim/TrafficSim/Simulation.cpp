#include "Simulation.h"
#include <iostream>

using namespace std;

Simulation::Simulation(NetworkModule& network)
    : networkModule(network),
    vehicleModule(),
    congestionHeap(10000),
    vehicles(nullptr),
    vehicleCount(0),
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
    signalChangeScheduled(false),
    signalMode(SignalMode::FIXED)
{}

Simulation::~Simulation()
{
    delete[] vehicles;
}

int Simulation::getLaneIDForRoute(int source, int destination) const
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

void Simulation::setupVehicleLanes()
{
    vehicleModule.clearLanes();

    for (int source = 1; source <= 4; source++)
    {
        for (int destination = 1; destination <= 4; destination++)
        {
            if (source == destination)
                continue;

            int laneID = getLaneIDForRoute(source, destination);

            vehicleModule.addLane(laneID, source, destination);
        }
    }
}

int Simulation::getNormalQueueCount() const
{
    int total = 0;

    for (int laneID = 1; laneID <= 12; laneID++)
    {
        const LaneQueue* queue = vehicleModule.getLaneQueue(laneID);

        if (queue != nullptr)
            total += queue->getSize();
    }

    return total;
}

bool Simulation::initialize(const string& filename, SignalMode mode)
{
    delete[] vehicles;
    vehicles = nullptr;
    vehicleCount = 0;

    vehicleModule.clearEvents();
    vehicleModule.clearEmergencyQueue();
    setupVehicleLanes();

    congestionHeap.clear();

    currentTime = 0.0;
    processedArrivalEvents = 0;
    processedDepartureEvents = 0;
    totalWaitingTime = 0.0;
    totalDelay = 0.0;
    laneBusy = false;
    signalChangeScheduled = false;
    signalMode = mode;

    greenDuration = 25;
    yellowDuration = 5;
    redDuration = 30;

    trafficSignal.setTiming(redDuration, yellowDuration, greenDuration);
    trafficSignal.setState(SignalState::RED);

    if (!fileManager.loadVehiclesfromfile(filename, vehicles, vehicleCount))
    {
        cout << "Simulation could not load vehicle records.\n";
        return false;
    }

	networkModule.clearVehicles();

    for (int i = 0; i < vehicleCount; i++)
    {
        if (!networkModule.checkRoute(
            vehicles[i].source,
            vehicles[i].destination))
        {
            cout << "Invalid route for vehicle "
                << vehicles[i].numberPlate << ".\n";

            delete[] vehicles;
            vehicles = nullptr;
            vehicleCount = 0;
            return false;
        }

        networkModule.registerVehicle(vehicles[i]);
    }

    scheduleArrivalEvents();

    bool hasNormalVehicle = false;

    for (int i = 0; i < vehicleCount; i++)
    {
        if (!vehicles[i].isEmergency)
        {
            hasNormalVehicle = true;
            break;
        }
    }

    if (hasNormalVehicle)
        scheduleFirstSignalChange();

    cout << "Simulation initialized with "
        << vehicleCount << " vehicles.\n";

    if (signalMode == SignalMode::FIXED)
        cout << "Signal mode: FIXED\n";
    else
        cout << "Signal mode: ADAPTIVE\n";

    return true;
}

void Simulation::scheduleArrivalEvents()
{
    for (int i = 0; i < vehicleCount; i++)
    {
        Event arrivalEvent{};

        arrivalEvent.eventTime = vehicles[i].arrivalTime;
        arrivalEvent.vehicle = vehicles[i];
        arrivalEvent.type = EventType::VEHICLE_ARRIVAL;
        arrivalEvent.intersectionID = vehicles[i].source;
        arrivalEvent.laneID = getLaneIDForRoute(
            vehicles[i].source,
            vehicles[i].destination
        );

        vehicleModule.insertEvent(arrivalEvent);
    }
}

void Simulation::scheduleFirstSignalChange()
{
    Event signalEvent{};

    signalEvent.eventTime = redDuration;
    signalEvent.type = EventType::SIGNAL_CHANGE;
    signalEvent.intersectionID = -1;
    signalEvent.laneID = -1;

    vehicleModule.insertEvent(signalEvent);
    signalChangeScheduled = true;
}

void Simulation::scheduleNextSignalChange()
{
    bool workRemains =
        processedArrivalEvents < vehicleCount ||
        getNormalQueueCount() > 0 ||
        vehicleModule.hasEmergencyVehicles();

    if (!workRemains || signalChangeScheduled)
        return;

    int duration = redDuration;

    SignalState state = trafficSignal.getState();

    if (state == SignalState::GREEN)
        duration = greenDuration;
    else if (state == SignalState::YELLOW)
        duration = yellowDuration;

    Event signalEvent{};

    signalEvent.eventTime = currentTime + duration;
    signalEvent.type = EventType::SIGNAL_CHANGE;
    signalEvent.intersectionID = -1;
    signalEvent.laneID = -1;

    vehicleModule.insertEvent(signalEvent);
    signalChangeScheduled = true;
}

void Simulation::recordCongestion()
{
    int waitingVehicles =
        getNormalQueueCount() + vehicleModule.getEmergencyVehicleCount();

    if (!congestionHeap.isFull())
        congestionHeap.insert(waitingVehicles);
}

void Simulation::processArrivalEvent(const Event& event)
{
    Vehicle vehicle = event.vehicle;

    int laneID = getLaneIDForRoute(
        vehicle.source,
        vehicle.destination
    );

    if (laneID != -1)
        vehicleModule.enqueueVehicle(vehicle, laneID);

    processedArrivalEvents++;
    recordCongestion();
    dispatchNextVehicle();
}

void Simulation::updateAdaptiveGreenTime()
{
    int waitingCount = getNormalQueueCount();

    greenDuration = 10 + (waitingCount * 2);

    if (greenDuration > 60)
        greenDuration = 60;

    trafficSignal.setTiming(redDuration, yellowDuration, greenDuration);

    cout << "\n[ADAPTIVE SIGNAL UPDATE]\n";
    cout << "Waiting Normal Vehicles: " << waitingCount << endl;
    cout << "New Green Duration: " << greenDuration
        << " seconds\n";
}

void Simulation::processSignalChangeEvent()
{
    signalChangeScheduled = false;

    bool workRemains =
        processedArrivalEvents < vehicleCount ||
        getNormalQueueCount() > 0 ||
        vehicleModule.hasEmergencyVehicles();

    if (!workRemains)
        return;

    // The next state after RED is GREEN, so adjust green time here.
    if (signalMode == SignalMode::ADAPTIVE &&
        trafficSignal.getState() == SignalState::RED)
    {
        updateAdaptiveGreenTime();
    }

    trafficSignal.changeSignal();

    dispatchNextVehicle();
    scheduleNextSignalChange();
}

void Simulation::dispatchNextVehicle()
{
    if (laneBusy)
        return;

    Vehicle nextVehicle{};
    bool vehicleFound = false;

    // Emergency vehicles always receive priority.
    if (vehicleModule.dequeueEmergencyVehicle(nextVehicle))
    {
        vehicleFound = true;
    }
    else if (trafficSignal.getState() == SignalState::GREEN)
    {
        // Find the normal vehicle that arrived earliest across all lanes.
        int selectedLaneID = -1;
        double earliestArrival = 0.0;

        for (int laneID = 1; laneID <= 12; laneID++)
        {
            LaneQueue* queue = vehicleModule.getLaneQueue(laneID);

            if (queue == nullptr)
                continue;

            Vehicle frontVehicle{};

            if (queue->peek(frontVehicle))
            {
                if (selectedLaneID == -1 ||
                    frontVehicle.arrivalTime < earliestArrival)
                {
                    selectedLaneID = laneID;
                    earliestArrival = frontVehicle.arrivalTime;
                }
            }
        }

        if (selectedLaneID != -1)
        {
            LaneQueue* selectedQueue =
                vehicleModule.getLaneQueue(selectedLaneID);

            if (selectedQueue->dequeue(nextVehicle))
                vehicleFound = true;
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
    departureEvent.laneID = getLaneIDForRoute(
        vehicle.source,
        vehicle.destination
    );

    vehicleModule.insertEvent(departureEvent);
    laneBusy = true;
}

void Simulation::processDepartureEvent(const Event& event)
{
    laneBusy = false;

    Vehicle completedVehicle = event.vehicle;

    double waitingTime =
        (currentTime - 1.0) - completedVehicle.arrivalTime;

    if (waitingTime < 0.0)
        waitingTime = 0.0;

    completedVehicle.waitingTime = waitingTime;

    totalWaitingTime += waitingTime;
    totalDelay += waitingTime;
    processedDepartureEvents++;

    dispatchNextVehicle();
}

void Simulation::run(const string& resultsFilename)
{
    cout << "\n========== RUNNING SIMULATION ==========\n";

    Event currentEvent{};

    while (vehicleModule.extractNextEvent(currentEvent))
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

    displaySummary();

    int maximumCongestion = 0;

    if (!congestionHeap.isEmpty())
        maximumCongestion = congestionHeap.getMax();

    fileManager.saveResultsToFile(
        resultsFilename,
        getAverageWaitingTime(),
        getAverageDelay(),
        processedDepartureEvents,
        maximumCongestion
    );
}

void Simulation::displaySummary()
{
    int maximumCongestion = 0;

    if (!congestionHeap.isEmpty())
        maximumCongestion = congestionHeap.getMax();

    cout << "\n========== SIMULATION SUMMARY ==========\n";
    cout << "Vehicles loaded: " << vehicleCount << endl;
    cout << "Arrival events processed: " << processedArrivalEvents << endl;
    cout << "Vehicles passed: " << processedDepartureEvents << endl;
    cout << "Vehicles left in normal queues: " << getNormalQueueCount() << endl;
    cout << "Emergency vehicles left waiting: "
        << vehicleModule.getEmergencyVehicleCount() << endl;
    cout << "Average waiting time: " << getAverageWaitingTime() << " seconds\n";
    cout << "Average delay: " << getAverageDelay() << " seconds\n";
    cout << "Maximum congestion: " << maximumCongestion << " vehicles\n";
    cout << "Final simulation time: " << currentTime << " seconds\n";
    cout << "========================================\n";
}

double Simulation::getAverageWaitingTime() const
{
    if (processedDepartureEvents == 0)
        return 0.0;

    return totalWaitingTime / processedDepartureEvents;
}

double Simulation::getAverageDelay() const
{
    if (processedDepartureEvents == 0)
        return 0.0;

    return totalDelay / processedDepartureEvents;
}

int Simulation::getProcessedVehicles() const
{
    return processedDepartureEvents;
}
