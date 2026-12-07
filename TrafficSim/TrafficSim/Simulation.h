#ifndef SIMULATION_H
#define SIMULATION_H

#include <string>

#include "FileManager.h"
#include "VehicleModule.h"
#include "NetworkModule.h"
#include "MaxHeap.h"
#include "TrafficSignal.h"

class Simulation
{
private:
    FileManager fileManager;

    NetworkModule& networkModule;
    VehicleModule vehicleModule;

    MaxHeap congestionHeap;

    Vehicle* vehicles;
    int vehicleCount;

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

    SignalMode signalMode;

    int getLaneIDForRoute(int source, int destination) const;
    int getNormalQueueCount() const;
    void setupVehicleLanes();

    void scheduleArrivalEvents();
    void scheduleFirstSignalChange();
    void scheduleNextSignalChange();

    void processArrivalEvent(const Event& event);
    void processSignalChangeEvent();
    void processDepartureEvent(const Event& event);

    void scheduleDepartureEvent(const Vehicle& vehicle);
    void dispatchNextVehicle();
    void recordCongestion();
    void updateAdaptiveGreenTime();

public:
    Simulation(NetworkModule& network);
    ~Simulation();

    bool initialize(
        const std::string& filename,
        SignalMode mode = SignalMode::FIXED
    );

    void run(const std::string& resultsFilename = "simulation_results.csv");
    void displaySummary();

    double getAverageWaitingTime() const;
    double getAverageDelay() const;
    int getProcessedVehicles() const;
};

#endif
