#ifndef MINHEAP_H
#define MINHEAP_H

#include "Event.h"

class MinHeap
{
private:

    struct HeapNode
    {
        Event event{};
        unsigned long order = 0;
    };

    HeapNode* heap;

    int size;
    int capacity;

    unsigned long long nextOrder;

    void resize();

    void heapifyUp(int index);

    void heapifyDown(int index);

    bool hasHigherPriority(int first, int second) const;

public:

    MinHeap(int initialCapacity = 10);

    void insert(const Event& event);

    bool extractMin(Event& removedEvent);

    bool peek(Event& earliestEvent) const;

    bool isEmpty() const;

    int getSize() const;

    void display() const;

    void clear();

    ~MinHeap();
};

#endif