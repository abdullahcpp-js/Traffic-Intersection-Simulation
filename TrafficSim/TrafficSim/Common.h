
#pragma once

enum class SignalState
{
    RED,
    YELLOW,
    GREEN
};

enum class VehicleType
{
    NORMAL,
    EMERGENCY
};

enum class SignalMode
{
    FIXED,
    ADAPTIVE
};

enum class EventType
{
    VEHICLE_ARRIVAL,
    SIGNAL_CHANGE,
    VEHICLE_DEPARTURE
};
