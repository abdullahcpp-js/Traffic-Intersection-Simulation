
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Vehicle.h"
#include <string>

using namespace std;

class HashTable
{
private:
    struct HashNode
    {
        Vehicle vehicle;
        HashNode* next;

        HashNode(const Vehicle& v);
    };

    HashNode** table;
    int capacity;

    int hashFunction(const string& plate);

public:
    HashTable(int size);

    void insert(const Vehicle& vehicle);

    bool search(const string& plate, Vehicle& foundVehicle);

    bool remove(const string& plate);

    void display();
    void clear();
    ~HashTable();
};

#endif
