#pragma once
#include <iostream>
#include "Patient.h"
using namespace std;

// AVL tree ordered by priority score.
// The biggest (right-most) node is the most critical patient.
struct AVLNode
{
    Patient data;
    AVLNode* left;
    AVLNode* right;
    int height;
};

class AVLTree
{
private:
    AVLNode* root;
    int count;

    bool higher(Patient a, Patient b);
    int getHeight(AVLNode* node);
    void updateHeight(AVLNode* node);
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* balance(AVLNode* node);
    AVLNode* insertNode(AVLNode* node, Patient p);
    AVLNode* removeMaxNode(AVLNode* node, Patient& result);
    void showNode(AVLNode* node, int& rank);
    void deleteAll(AVLNode* node);

public:
    AVLTree();
    ~AVLTree();
    void insert(Patient p);
    bool peekMax(Patient& p);
    bool removeMax(Patient& p);
    int size();
    void showRanked();
};
