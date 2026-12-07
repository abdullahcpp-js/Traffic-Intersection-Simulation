#include "MinHeap.h"
#include <iostream>

using namespace std;

MinHeap::MinHeap(int initialCapacity)
    : heap(nullptr), size(0), capacity(initialCapacity), nextOrder(0)
{
    if (capacity < 1)
    {
        capacity = 10;
    }

    heap = new HeapNode[capacity];
}

void MinHeap::resize()
{
    capacity *= 2;

    HeapNode* newHeap = new HeapNode[capacity];

    for (int i = 0; i < size; i++)
    {
        newHeap[i] = heap[i];
    }

    delete[] heap;

    heap = newHeap;
}

bool MinHeap::hasHigherPriority(int first, int second) const
{
    if (heap[first].event.eventTime < heap[second].event.eventTime)
    {
        return true;
    }

    if (heap[first].event.eventTime == heap[second].event.eventTime &&
        heap[first].order < heap[second].order)
    {
        return true;
    }

    return false;
}

void MinHeap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (hasHigherPriority(index, parent))
        {
            HeapNode temp = heap[index];
            heap[index] = heap[parent];
            heap[parent] = temp;

            index = parent;
        }
        else
        {
            break;
        }
    }
}

void MinHeap::heapifyDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        int smallest = index;

        if (left < size && hasHigherPriority(left, smallest))
        {
            smallest = left;
        }

        if (right < size && hasHigherPriority(right, smallest))
        {
            smallest = right;
        }

        if (smallest == index)
        {
            break;
        }

        HeapNode temp = heap[index];
        heap[index] = heap[smallest];
        heap[smallest] = temp;

        index = smallest;
    }
}

void MinHeap::insert(const Event& event)
{
    if (size == capacity)
    {
        resize();
    }

    heap[size].event = event;
    heap[size].order = nextOrder;

    nextOrder++;
    size++;

    heapifyUp(size - 1);
}

bool MinHeap::extractMin(Event& removedEvent)
{
    if (isEmpty())
    {
        return false;
    }

    removedEvent = heap[0].event;

    heap[0] = heap[size - 1];

    size--;

    if (size > 0)
    {
        heapifyDown(0);
    }

    return true;
}

bool MinHeap::peek(Event& earliestEvent) const
{
    if (isEmpty())
    {
        return false;
    }

    earliestEvent = heap[0].event;

    return true;
}

bool MinHeap::isEmpty() const
{
    return size == 0;
}

int MinHeap::getSize() const
{
    return size;
}

void MinHeap::display() const
{
    if (isEmpty())
    {
        cout << "MinHeap is empty.\n";
        return;
    }

    cout << "\nEvents in MinHeap:\n";
    cout << "-----------------------------------\n";

    for (int i = 0; i < size; i++)
    {
        cout << "Event Time: "
            << heap[i].event.eventTime << endl;

        cout << "Event Type: ";

        if (heap[i].event.type == EventType::VEHICLE_ARRIVAL)
        {
            cout << "Vehicle Arrival\n";
        }
        else if (heap[i].event.type == EventType::SIGNAL_CHANGE)
        {
            cout << "Signal Change\n";
        }
        else
        {
            cout << "Vehicle Departure\n";
        }

        cout << "Insertion Order: "
            << heap[i].order << endl;

        cout << "-----------------------------------\n";
    }
}

void MinHeap::clear()
{
    size = 0;
    nextOrder = 0;
}

MinHeap::~MinHeap()
{
    delete[] heap;
}