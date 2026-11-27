#ifndef MAXHEAP_H
#define MAXHEAP_H

class MaxHeap
{
private:
    int* Heap;
    int capcity;
    int size;

    void Heapifyup(int index);
    void Heapifydown(int index);

public:
    MaxHeap(int capacity);
    ~MaxHeap();

    void insert(int value);
    int extractMax();
    int getMax() const;
    bool isEmpty() const;
    bool isFull() const;
    void Display() const;
    void clear();
};

#endif