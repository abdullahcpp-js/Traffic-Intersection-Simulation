#include <iostream>
#include "MaxHeap.h"

using namespace std;

MaxHeap::MaxHeap(int capacity)
{
    if (capacity < 1)
        capacity = 10;

    this->capcity = capacity;
    this->size = 0;
    Heap = new int[capacity];
}

MaxHeap::~MaxHeap()
{
    delete[] Heap;
}

bool MaxHeap::isEmpty() const
{
    return size == 0;
}

bool MaxHeap::isFull() const
{
    return size == capcity;
}

int MaxHeap::getMax() const
{
    if (isEmpty())
    {
        return -1;
    }

    return Heap[0];
}

void MaxHeap::insert(int value)
{
    if (isFull())
    {
        cout << "Heap is full!" << endl;
        return;
    }

    Heap[size] = value;
    Heapifyup(size);
    size++;
}

void MaxHeap::Heapifyup(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;

        if (Heap[index] > Heap[parent])
        {
            int temp = Heap[index];
            Heap[index] = Heap[parent];
            Heap[parent] = temp;
            index = parent;
        }
        else
        {
            break;
        }
    }
}

void MaxHeap::Display() const
{
    if (isEmpty())
    {
        cout << "MaxHeap is empty!" << endl;
        return;
    }

    cout << "MaxHeap :";

    for (int i = 0; i < size; i++)
    {
        cout << Heap[i] << " ";
    }

    cout << endl;
}

void MaxHeap::Heapifydown(int index)
{
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < size && Heap[left] > Heap[largest])
    {
        largest = left;
    }

    if (right < size && Heap[right] > Heap[largest])
    {
        largest = right;
    }

    if (largest != index)
    {
        int temp = Heap[index];
        Heap[index] = Heap[largest];
        Heap[largest] = temp;
        Heapifydown(largest);
    }
}

int MaxHeap::extractMax()
{
    if (isEmpty())
    {
        cout << "Heap is empty!" << endl;
        return -1;
    }

    int maxValue = Heap[0];

    Heap[0] = Heap[size - 1];

    size--;

    if (size > 0)
    {
        Heapifydown(0);
    }

    return maxValue;
}

void MaxHeap::clear()
{
    size = 0;
}