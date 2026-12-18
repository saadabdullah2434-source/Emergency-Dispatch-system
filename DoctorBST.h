#pragma once
#include <iostream>
#include <fstream>
#include "Doctor.h"
using namespace std;

// Binary search tree ordered by specialization code
struct DocNode
{
    Doctor data;
    DocNode* left;
    DocNode* right;
};

class DoctorBST
{
private:
    DocNode* root;
    int count;

    DocNode* insertNode(DocNode* node, Doctor d);
    Doctor* findExact(DocNode* node, int spec);
    void findNearest(DocNode* node, int spec, Doctor*& best, int& bestDiff);
    Doctor* searchById(DocNode* node, int id);
    void showNode(DocNode* node);
    void saveNode(DocNode* node, ofstream& out);
    void deleteAll(DocNode* node);
    void fillNode(DocNode* node, Doctor arr[], int maxCount, int& n);

public:
    DoctorBST();
    ~DoctorBST();
    void insert(Doctor d);
    Doctor* findAvailable(int spec);
    Doctor* findById(int id);
    int size();
    void showAll();
    void saveTo(ofstream& out);
    int fillAll(Doctor arr[], int maxCount);   // in specialization order
};
