
#include "Graph.h"
#include <iostream>

using namespace std;

RoadEdge::RoadEdge(int dest, double dist)
{
    destination = dest;
    distance = dist;
    next = nullptr;
}

Graph::Vertex::Vertex()
{
    intersectionID = -1;
    head = nullptr;
}

Graph::Graph(int maxIntersections)
{
    capacity = maxIntersections;
    vertexCount = 0;

    vertices = new Vertex[capacity];
}

int Graph::findVertex(int intersectionID)
{
    for (int i = 0; i < vertexCount; i++)
    {
        if (vertices[i].intersectionID == intersectionID)
            return i;
    }

    return -1;
}

void Graph::addIntersection(int intersectionID)
{
    if (vertexCount >= capacity)
    {
        cout << "Graph is full.\n";
        return;
    }

    if (findVertex(intersectionID) != -1)
    {
        cout << "Intersection already exists.\n";
        return;
    }

    vertices[vertexCount].intersectionID = intersectionID;
    vertexCount++;
}

void Graph::addRoad(int source, int destination, double distance)
{
    int sourceIndex = findVertex(source);
    int destinationIndex = findVertex(destination);

    if (sourceIndex == -1 || destinationIndex == -1)
    {
        cout << "Invalid intersection ID.\n";
        return;
    }

    if (distance <= 0)
    {
        cout << "Invalid road distance.\n";
        return;
    }

    RoadEdge* newEdge = new RoadEdge(destination, distance);

    newEdge->next = vertices[sourceIndex].head;
    vertices[sourceIndex].head = newEdge;
}

void Graph::displayGraph()
{
    cout << "\n========== ROAD NETWORK ==========\n";

    for (int i = 0; i < vertexCount; i++)
    {
        cout << "\nIntersection "
            << vertices[i].intersectionID << " -> ";

        RoadEdge* current = vertices[i].head;

        if (current == nullptr)
        {
            cout << "No outgoing roads";
        }

        while (current != nullptr)
        {
            cout << current->destination
                << " (" << current->distance << " km)";

            if (current->next != nullptr)
                cout << " -> ";

            current = current->next;
        }

        cout << endl;
    }
}

bool Graph::findRoute(int source, int destination)
{
    int sourceIndex = findVertex(source);
    int destinationIndex = findVertex(destination);

    if (sourceIndex == -1 || destinationIndex == -1)
        return false;

    bool* visited = new bool[vertexCount];

    for (int i = 0; i < vertexCount; i++)
        visited[i] = false;

    int* queue = new int[vertexCount];
    int front = 0;
    int rear = 0;

    queue[rear++] = sourceIndex;
    visited[sourceIndex] = true;

    while (front < rear)
    {
        int currentIndex = queue[front++];

        if (currentIndex == destinationIndex)
        {
            delete[] visited;
            delete[] queue;
            return true;
        }

        RoadEdge* current = vertices[currentIndex].head;

        while (current != nullptr)
        {
            int nextIndex = findVertex(current->destination);

            if (!visited[nextIndex])
            {
                visited[nextIndex] = true;
                queue[rear++] = nextIndex;
            }

            current = current->next;
        }
    }

    delete[] visited;
    delete[] queue;

    return false;
}

Graph::~Graph()
{
    for (int i = 0; i < vertexCount; i++)
    {
        RoadEdge* current = vertices[i].head;

        while (current != nullptr)
        {
            RoadEdge* temp = current;
            current = current->next;
            delete temp;
        }
    }

    delete[] vertices;
}
