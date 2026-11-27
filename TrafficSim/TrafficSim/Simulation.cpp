#include "Simulation.h"

#include <iostream>
#include <iomanip>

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
    redDuration(30)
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

    bool loaded =
        fileManager.loadVehiclesfromfile(filename, vehicles);

    if (!loaded)
    {
        cout << "Simulation initialization failed.\n";
        return false;
    }

    scheduleArrivalEvents();

    cout << "\nTotal Arrival Events Scheduled: "
        << eventQueue.getSize()
        << endl;

    cout << "Simulation initialized successfully.\n";

    return true;
}

void Simulation::scheduleArrivalEvents()
{
    for (const Vehicle& vehicle : vehicles)
    {
        Event newEvent{};

        newEvent.eventTime = vehicle.arrivalTime;

        newEvent.vehicle = vehicle;

        newEvent.type =
            EventType::VEHICLE_ARRIVAL;

        newEvent.intersectionID =
            vehicle.source;

        newEvent.laneID = 1;

        eventQueue.insert(newEvent);
    }
}

void Simulation::processArrivalEvent(const Event& event)
{
    cout << "\n--------------------------------\n";

    cout << "Vehicle Arrival Event\n";

    cout << "Simulation Time: "
        << currentTime
        << " seconds\n";

    cout << "Vehicle ID: "
        << event.vehicle.vehicleId
        << endl;

    cout << "Number Plate: "
        << event.vehicle.numberPlate
        << endl;

    cout << "Vehicle Type: "
        << event.vehicle.vehicleType
        << endl;

    cout << "Emergency: "
        << (event.vehicle.isEmergency ? "Yes" : "No")
        << endl;

    cout << "Source Intersection: "
        << event.vehicle.source
        << endl;

    cout << "Destination Intersection: "
        << event.vehicle.destination
        << endl;

    cout << "Arrival Time: "
        << event.eventTime
        << " seconds\n";

    if (event.vehicle.isEmergency)
    {
        emergencyQueue.enqueue(
            event.vehicle,
            event.vehicle.priority
        );

        cout << "Emergency vehicle added to priority queue.\n";
    }
    else
    {
        Vehicle vehicle = event.vehicle;

        vehicleQueue.enqueue(vehicle);

        int currentCongestion =
            vehicleQueue.getSize();

        congestionHeap.insert(
            currentCongestion
        );

        cout << "Vehicle added to lane queue.\n";

        cout << "Current Congestion: "
            << currentCongestion
            << " vehicles\n";
    }

    processedArrivalEvents++;

    cout << "--------------------------------\n";
}

bool Simulation::canVehicleMove(const Vehicle& vehicle)
{
    if (vehicle.isEmergency)
    {
        return true;
    }

    if (trafficSignal.getState() ==
        SignalState::GREEN)
    {
        return true;
    }

    return false;
}

void Simulation::scheduleDepartureEvent(
    const Vehicle& vehicle)
{
    Event departureEvent{};

    departureEvent.eventTime =
        currentTime + 1.0;

    departureEvent.vehicle =
        vehicle;

    departureEvent.type =
        EventType::VEHICLE_DEPARTURE;

    departureEvent.intersectionID =
        vehicle.source;

    departureEvent.laneID = 1;

    eventQueue.insert(
        departureEvent
    );
}

void Simulation::processDepartureEvent(
    const Event& event)
{
    Vehicle vehicle =
        event.vehicle;

    double waitingTime =
        currentTime - vehicle.arrivalTime;

    if (waitingTime < 0)
    {
        waitingTime = 0;
    }

    vehicle.waitingTime =
        waitingTime;

    totalWaitingTime +=
        waitingTime;

    totalDelay +=
        waitingTime;

    processedDepartureEvents++;

    cout << "\nVehicle Movement\n";

    cout << "Vehicle ID: "
        << vehicle.vehicleId
        << endl;

    cout << "Vehicle moved from Intersection "
        << vehicle.source
        << " to Intersection "
        << vehicle.destination
        << endl;

    cout << "Waiting Time: "
        << waitingTime
        << " seconds"
        << endl;
}

void Simulation::updateWaitingTimes()
{
    cout << "\nCurrent Queue Size: "
        << vehicleQueue.getSize()
        << endl;
}

void Simulation::run()
{
    cout << "\n=========== STARTING FIXED-TIME SIMULATION ===========\n";

    Event currentEvent{};

    while (eventQueue.extractMin(currentEvent))
    {
        currentTime =
            currentEvent.eventTime;

        if (currentEvent.type ==
            EventType::VEHICLE_ARRIVAL)
        {
            processArrivalEvent(
                currentEvent
            );

            if (currentEvent.vehicle.isEmergency)
            {
                Vehicle emergencyVehicle;

                int priority;

                if (emergencyQueue.dequeue(
                    emergencyVehicle,
                    priority))
                {
                    scheduleDepartureEvent(
                        emergencyVehicle
                    );
                }
            }
            else
            {
                Vehicle frontVehicle;

                if (!vehicleQueue.isEmpty())
                {
                    if (vehicleQueue.peek(
                        frontVehicle))
                    {
                        if (canVehicleMove(
                            frontVehicle))
                        {
                            vehicleQueue.dequeue(
                                frontVehicle
                            );

                            int currentCongestion =
                                vehicleQueue.getSize();

                            congestionHeap.insert(
                                currentCongestion
                            );

                            scheduleDepartureEvent(
                                frontVehicle
                            );
                        }
                    }
                }
            }
        }
        else if (
            currentEvent.type ==
            EventType::VEHICLE_DEPARTURE)
        {
            processDepartureEvent(
                currentEvent
            );

            Vehicle nextVehicle;

            if (!vehicleQueue.isEmpty())
            {
                if (vehicleQueue.peek(
                    nextVehicle))
                {
                    if (canVehicleMove(
                        nextVehicle))
                    {
                        vehicleQueue.dequeue(
                            nextVehicle
                        );

                        int currentCongestion =
                            vehicleQueue.getSize();

                        congestionHeap.insert(
                            currentCongestion
                        );

                        scheduleDepartureEvent(
                            nextVehicle
                        );
                    }
                }
            }
        }
    }

    cout << "\n================ SIMULATION COMPLETED ================\n";

    displaySummary();
}

void Simulation::displaySummary()
{
    cout << "\n========== SIMULATION SUMMARY ==========\n";

    cout << fixed
        << setprecision(2);

    cout << "Total Vehicles Loaded: "
        << vehicles.size()
        << endl;

    cout << "Arrival Events Processed: "
        << processedArrivalEvents
        << endl;

    cout << "Departure Events Processed: "
        << processedDepartureEvents
        << endl;

    cout << "Average Waiting Time: "
        << getAverageWaitingTime()
        << " seconds"
        << endl;

    cout << "Average Delay: "
        << getAverageDelay()
        << " seconds"
        << endl;

    cout << "Final Simulation Time: "
        << currentTime
        << " seconds"
        << endl;

    cout << "Vehicles Remaining in Queue: "
        << vehicleQueue.getSize()
        << endl;

    cout << "Emergency Vehicles Remaining: "
        << emergencyQueue.getSize()
        << endl;

    int maximumCongestion = 0;

    if (!congestionHeap.isEmpty())
    {
        maximumCongestion =
            congestionHeap.getMax();
    }

    cout << "Maximum Congestion: "
        << maximumCongestion
        << " vehicles"
        << endl;

    cout << "=========================================\n";
}

double Simulation::getAverageWaitingTime() const
{
    if (processedDepartureEvents == 0)
    {
        return 0.0;
    }

    return totalWaitingTime /
        processedDepartureEvents;
}

double Simulation::getAverageDelay() const
{
    if (processedDepartureEvents == 0)
    {
        return 0.0;
    }

    return totalDelay /
        processedDepartureEvents;
}

int Simulation::getProcessedVehicles() const
{
    return processedDepartureEvents;
}