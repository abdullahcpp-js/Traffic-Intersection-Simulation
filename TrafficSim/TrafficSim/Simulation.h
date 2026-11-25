
#ifndef SIMULATION_H
#define SIMULATION_H

#include <string>
#include <vector>

#include "Filemanager.h"
#include "MinHeap.h"
#include "Event.h"

class Simulation
{
private:

    FileManager fileManager;

    MinHeap eventQueue;

    std::vector<Vehicle> vehicles;

    double currentTime;

    int processedArrivalEvents;
    void scheduleArrivalEvents();
    void processArrivalEvent(const Event& event);

public:

    Simulation();
    bool initialize(const std::string& filename);
    void run();
    void displaySummary() const;
};

#endif
