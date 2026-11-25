
#ifndef GRAPH_H
#define GRAPH_H

struct RoadEdge
{
    int destination;
    double distance;
    RoadEdge* next;

    RoadEdge(int dest, double dist);
};

class Graph
{
private:
    struct Vertex
    {
        int intersectionID;
        RoadEdge* head;

        Vertex();
    };

    Vertex* vertices;
    int vertexCount;
    int capacity;

    int findVertex(int intersectionID);

public:
    Graph(int maxIntersections);

    void addIntersection(int intersectionID);

    void addRoad(int source, int destination, double distance);

    void displayGraph();

    bool findRoute(int source, int destination);

    ~Graph();
};

#endif
