#pragma once
#include "Queue.h"
#include "AVLTree.h"
#include "HashTable.h"
#include "DoctorBST.h"
#include "Graph.h"

// File names
// patients.txt    : id severity status age heartRate spo2 spec score name
// doctors.txt     : id spec available name
// departments.txt : V id name   /   E idA idB distance
// history.log     : text log (only written, never read)

bool loadPatients(Queue& q, AVLTree& avl, HashTable& ht, int& nextId);
void savePatients(Queue& q, HashTable& ht);
bool loadDoctors(DoctorBST& bst);
void saveDoctors(DoctorBST& bst);
bool loadGraph(Graph& g);
void saveGraph(Graph& g);
