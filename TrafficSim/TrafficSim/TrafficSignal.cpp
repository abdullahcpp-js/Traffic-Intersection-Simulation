
#include <iostream>
#include "TrafficSignal.h"

using namespace std;

TrafficSignal::TrafficSignal()
{
    currentState = SignalState::RED;

    redTime = 30;
    yellowTime = 5;
    greenTime = 25;

    remainingTime = redTime;
}

TrafficSignal::TrafficSignal(int red, int yellow, int green)
{
    currentState = SignalState::RED;

    redTime = red;
    yellowTime = yellow;
    greenTime = green;

    remainingTime = redTime;
}

void TrafficSignal::setState(SignalState state)
{
    currentState = state;

    if (currentState == SignalState::RED)
        remainingTime = redTime;

    else if (currentState == SignalState::YELLOW)
        remainingTime = yellowTime;

    else if (currentState == SignalState::GREEN)
        remainingTime = greenTime;
}

SignalState TrafficSignal::getState()
{
    return currentState;
}

void TrafficSignal::setTiming(int red, int yellow, int green)
{
    if (red <= 0 || yellow <= 0 || green <= 0)
        return;

    redTime = red;
    yellowTime = yellow;
    greenTime = green;

    setState(currentState);
}

void TrafficSignal::changeSignal()
{
    if (currentState == SignalState::RED)
        setState(SignalState::GREEN);

    else if (currentState == SignalState::GREEN)
        setState(SignalState::YELLOW);

    else
        setState(SignalState::RED);
}

void TrafficSignal::updateTime(int seconds)
{
    if (seconds <= 0)
        return;

    remainingTime -= seconds;

    while (remainingTime <= 0)
    {
        int extraTime = -remainingTime;

        changeSignal();

        remainingTime -= extraTime;
    }
}

int TrafficSignal::getRemainingTime()
{
    return remainingTime;
}

void TrafficSignal::display()
{
    cout << "Traffic Signal: ";

    if (currentState == SignalState::RED)
        cout << "RED";

    else if (currentState == SignalState::YELLOW)
        cout << "YELLOW";

    else
        cout << "GREEN";

    cout << endl;

    cout << "Remaining Time: "
        << remainingTime << " seconds" << endl;
}
