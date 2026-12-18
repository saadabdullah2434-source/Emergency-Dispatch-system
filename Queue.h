#pragma once
#include <iostream>
#include <fstream>
#include "Patient.h"
using namespace std;

// Linked-list queue: patients waiting for triage (first in, first out)
struct QNode
{
    Patient data;
    QNode* next;
};

class Queue
{
private:
    QNode* front;
    QNode* rear;
    int count;

public:
    Queue();
    ~Queue();
    void enqueue(Patient p);
    bool dequeue(Patient& p);
    bool isEmpty();
    int size();
    void display();
    void saveTo(ofstream& out);
    bool peek(Patient& p);                    // look at the first patient
    int fill(Patient arr[], int maxCount);    // copy the line into an array
};
