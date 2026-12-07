
#include "HashTable.h"
#include <iostream>

using namespace std;

HashTable::HashNode::HashNode(const Vehicle& v)
{
    vehicle = v;
    next = nullptr;
}

HashTable::HashTable(int size)
{
    capacity = size;

    table = new HashNode * [capacity];

    for (int i = 0; i < capacity; i++)
    {
        table[i] = nullptr;
    }
}

int HashTable::hashFunction(const string& plate)
{
    int hash = 0;

    for (int i = 0; i < plate.length(); i++)
    {
        hash = (hash * 31 + plate[i]) % capacity;
    }

    return hash;
}

void HashTable::insert(const Vehicle& vehicle)
{
    int index = hashFunction(vehicle.numberPlate);

    HashNode* current = table[index];

    while (current != nullptr)
    {
        if (current->vehicle.numberPlate == vehicle.numberPlate)
        {
            current->vehicle = vehicle;
            cout << "Vehicle updated successfully.\n";
            return;
        }

        current = current->next;
    }

    HashNode* newNode = new HashNode(vehicle);

    newNode->next = table[index];
    table[index] = newNode;

    cout << "Vehicle inserted successfully.\n";
}

bool HashTable::search(const string& plate, Vehicle& foundVehicle)
{
    int index = hashFunction(plate);

    HashNode* current = table[index];

    while (current != nullptr)
    {
        if (current->vehicle.numberPlate == plate)
        {
            foundVehicle = current->vehicle;
            return true;
        }

        current = current->next;
    }

    return false;
}

bool HashTable::remove(const string& plate)
{
    int index = hashFunction(plate);

    HashNode* current = table[index];
    HashNode* previous = nullptr;

    while (current != nullptr)
    {
        if (current->vehicle.numberPlate == plate)
        {
            if (previous == nullptr)
                table[index] = current->next;
            else
                previous->next = current->next;

            delete current;

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

void HashTable::display()
{
    cout << "\n========== VEHICLE HASH TABLE ==========\n";

    for (int i = 0; i < capacity; i++)
    {
        cout << "Index " << i << ": ";

        HashNode* current = table[i];

        while (current != nullptr)
        {
            cout << current->vehicle.numberPlate << " -> ";
            current = current->next;
        }

        cout << "NULL\n";
    }
}

void HashTable::clear()
{
    for (int i = 0; i < capacity; i++)
    {
        HashNode* current = table[i];

        while (current != nullptr)
        {
            HashNode* temp = current;

            current = current->next;

            delete temp;
        }

        table[i] = nullptr;
    }

    cout << "Hash Table cleared successfully.\n";
}


HashTable::~HashTable()
{
    for (int i = 0; i < capacity; i++)
    {
        HashNode* current = table[i];

        while (current != nullptr)
        {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    delete[] table;
}
