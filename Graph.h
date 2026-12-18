#pragma once
#include <iostream>
#include <fstream>
using namespace std;

// Graph using adjacency lists (linked lists).
// Each department is a vertex, each corridor is an edge with a distance.
struct GEdge
{
    int to;          // id of the department at the other end
    int weight;      // distance in meters
    GEdge* next;
};

struct GVertex
{
    int id;
    char name[50];
    GEdge* edges;    // list of corridors
    int dist;        // used by Dijkstra
    GVertex* prev;   // used by Dijkstra
    bool done;       // used by Dijkstra
    GVertex* next;   // next vertex in the list
};

class Graph
{
private:
    GVertex* head;
    int count;

    GVertex* findVertex(int id);
    void dijkstra(int start);
    void printPath(ostream& out, GVertex* v);

public:
    Graph();
    ~Graph();
    void addVertex(int id, const char name[]);
    void addEdge(int a, int b, int weight);
    int shortestPath(int from, int to, ostream& out);   // prints path, returns distance
    int size();
    void showMap();
    void saveTo(ofstream& out);
    GVertex* getHead();                      // for drawing the map
    const char* nameOf(int id);
    // same as shortestPath but fills an array with the department ids
    int pathIds(int from, int to, int ids[], int maxIds, int& n);
};
