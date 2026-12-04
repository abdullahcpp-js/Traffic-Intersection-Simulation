
#ifndef SIMULATION_H
#define SIMULATION_H

#include <string>
#include <vector>

#include "Filemanager.h"
#include "MinHeap.h"
#include "Event.h"
#include "MaxHeap.h"
#include "LaneQueue.h"
#include "PriorityQueue.h"
#include "TrafficSignal.h"

class Simulation
{
private:
    FileManager fileManager;
    MinHeap eventQueue;
    MaxHeap congestionHeap;

    std::vector<Vehicle> vehicles;

    LaneQueue vehicleQueue;
    PriorityQueue emergencyQueue;
    TrafficSignal trafficSignal;

    double currentTime;

    int processedArrivalEvents;
    int processedDepartureEvents;

    double totalWaitingTime;
    double totalDelay;

    int greenDuration;
    int yellowDuration;
    int redDuration;

    bool laneBusy;
    bool signalChangeScheduled;

    void scheduleArrivalEvents();
    void scheduleFirstSignalChange();
    void scheduleNextSignalChange();

    void processArrivalEvent(const Event& event);
    void processSignalChangeEvent();
    void processDepartureEvent(const Event& event);

    void scheduleDepartureEvent(const Vehicle& vehicle);
    void dispatchNextVehicle();
    void recordCongestion();

public:
    Simulation();

    bool initialize(const std::string& filename);
    void run();
    void displaySummary();

    double getAverageWaitingTime() const;
    double getAverageDelay() const;
    int getProcessedVehicles() const;
};

#endif
