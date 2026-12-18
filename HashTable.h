#pragma once
#include <iostream>
#include <fstream>
#include "Patient.h"
using namespace std;

const int TABLE_SIZE = 11;

// Hash table with chaining: each slot is a linked list
struct HashNode
{
    Patient data;
    HashNode* next;
};

class HashTable
{
private:
    HashNode* table[TABLE_SIZE];
    int count;
    int hashFunction(int id);

public:
    HashTable();
    ~HashTable();
    void insert(Patient p);
    Patient* find(int id);
    int size();
    void saveTo(ofstream& out);
    int countByStatus(int status);
};
