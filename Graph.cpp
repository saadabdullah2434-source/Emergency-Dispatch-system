#include "Graph.h"
#include "Utils.h"

const int INFINITE_DIST = 999999;

Graph::Graph()
{
    head = NULL;
    count = 0;
}

Graph::~Graph()
{
    while (head != NULL)
    {
        GVertex* v = head;
        head = head->next;
        while (v->edges != NULL)
        {
            GEdge* e = v->edges;
            v->edges = e->next;
            delete e;
        }
        delete v;
    }
}

GVertex* Graph::findVertex(int id)
{
    GVertex* cur = head;
    while (cur != NULL)
    {
        if (cur->id == id)
            return cur;
        cur = cur->next;
    }
    return NULL;
}

void Graph::addVertex(int id, const char name[])
{
    if (findVertex(id) != NULL)
        return;

    GVertex* v = new GVertex;
    v->id = id;
    copyText(v->name, name);
    v->edges = NULL;
    v->dist = INFINITE_DIST;
    v->prev = NULL;
    v->done = false;
    v->next = NULL;

    // add at the end of the vertex list
    if (head == NULL)
        head = v;
    else
    {
        GVertex* last = head;
        while (last->next != NULL)
            last = last->next;
        last->next = v;
    }
    count++;
}

void Graph::addEdge(int a, int b, int weight)
{
    GVertex* va = findVertex(a);
    GVertex* vb = findVertex(b);
    if (va == NULL || vb == NULL)
        return;

    GEdge* e1 = new GEdge;
    e1->to = b;
    e1->weight = weight;
    e1->next = va->edges;
    va->edges = e1;

    GEdge* e2 = new GEdge;     // corridors work both ways
    e2->to = a;
    e2->weight = weight;
    e2->next = vb->edges;
    vb->edges = e2;
}

void Graph::dijkstra(int start)
{
    GVertex* v = head;
    while (v != NULL)
    {
        v->dist = INFINITE_DIST;
        v->prev = NULL;
        v->done = false;
        v = v->next;
    }

    GVertex* s = findVertex(start);
    if (s == NULL)
        return;
    s->dist = 0;

    while (true)
    {
        // pick the unfinished vertex with the smallest distance
        GVertex* u = NULL;
        v = head;
        while (v != NULL)
        {
            if (!v->done && v->dist < INFINITE_DIST)
            {
                if (u == NULL || v->dist < u->dist)
                    u = v;
            }
            v = v->next;
        }
        if (u == NULL)
            break;

        u->done = true;

        // try to improve the neighbours
        GEdge* e = u->edges;
        while (e != NULL)
        {
            GVertex* neighbour = findVertex(e->to);
            if (neighbour != NULL && !neighbour->done)
            {
                if (u->dist + e->weight < neighbour->dist)
                {
                    neighbour->dist = u->dist + e->weight;
                    neighbour->prev = u;
                }
            }
            e = e->next;
        }
    }
}

void Graph::printPath(ostream& out, GVertex* v)
{
    if (v->prev != NULL)
    {
        printPath(out, v->prev);
        out << " -> ";
    }
    out << v->name;
}

int Graph::shortestPath(int from, int to, ostream& out)
{
    GVertex* target = findVertex(to);
    if (target == NULL || findVertex(from) == NULL)
        return -1;

    dijkstra(from);
    if (target->dist >= INFINITE_DIST)
        return -1;

    printPath(out, target);
    return target->dist;
}

int Graph::size()
{
    return count;
}

void Graph::showMap()
{
    GVertex* v = head;
    while (v != NULL)
    {
        cout << "  [" << v->id << "] " << v->name << " connects to:";
        GEdge* e = v->edges;
        while (e != NULL)
        {
            cout << " " << findVertex(e->to)->name << "(" << e->weight << "m)";
            e = e->next;
        }
        cout << endl;
        v = v->next;
    }
}

void Graph::saveTo(ofstream& out)
{
    GVertex* v = head;
    while (v != NULL)
    {
        out << "V " << v->id << " " << v->name << endl;
        v = v->next;
    }
    v = head;
    while (v != NULL)
    {
        GEdge* e = v->edges;
        while (e != NULL)
        {
            if (v->id < e->to)      // write each corridor only once
                out << "E " << v->id << " " << e->to << " " << e->weight << endl;
            e = e->next;
        }
        v = v->next;
    }
}

GVertex* Graph::getHead()
{
    return head;
}

const char* Graph::nameOf(int id)
{
    GVertex* v = findVertex(id);
    if (v == NULL)
        return "?";
    return v->name;
}

int Graph::pathIds(int from, int to, int ids[], int maxIds, int& n)
{
    n = 0;
    GVertex* target = findVertex(to);
    if (target == NULL || findVertex(from) == NULL)
        return -1;

    dijkstra(from);
    if (target->dist >= INFINITE_DIST)
        return -1;

    // walk back from the target, then reverse
    int temp[50];
    int count = 0;
    GVertex* v = target;
    while (v != NULL && count < 50)
    {
        temp[count] = v->id;
        count++;
        v = v->prev;
    }
    for (int i = 0; i < count && i < maxIds; i++)
    {
        ids[i] = temp[count - 1 - i];
        n++;
    }
    return target->dist;
}
