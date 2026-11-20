
#pragma once

#include "Common.h"

class TrafficSignal
{
private:
    SignalState currentState;

    int redTime;
    int yellowTime;
    int greenTime;

    int remainingTime;

public:
    TrafficSignal();

    TrafficSignal(int red, int yellow, int green);

    void setState(SignalState state);

    SignalState getState();

    void setTiming(int red, int yellow, int green);

    void changeSignal();

    void updateTime(int seconds);

    int getRemainingTime();

    void display();
};
