#include "DoctorBST.h"

DoctorBST::DoctorBST()
{
    root = NULL;
    count = 0;
}

DoctorBST::~DoctorBST()
{
    deleteAll(root);
}

void DoctorBST::deleteAll(DocNode* node)
{
    if (node == NULL)
        return;
    deleteAll(node->left);
    deleteAll(node->right);
    delete node;
}

DocNode* DoctorBST::insertNode(DocNode* node, Doctor d)
{
    if (node == NULL)
    {
        DocNode* n = new DocNode;
        n->data = d;
        n->left = NULL;
        n->right = NULL;
        return n;
    }
    if (d.spec < node->data.spec)
        node->left = insertNode(node->left, d);
    else
        node->right = insertNode(node->right, d);   // same spec goes right
    return node;
}

void DoctorBST::insert(Doctor d)
{
    root = insertNode(root, d);
    count++;
}

// look for a FREE doctor with exactly this specialization
Doctor* DoctorBST::findExact(DocNode* node, int spec)
{
    if (node == NULL)
        return NULL;
    if (spec < node->data.spec)
        return findExact(node->left, spec);
    if (spec > node->data.spec)
        return findExact(node->right, spec);

    // same specialization
    if (node->data.available == 1)
        return &node->data;
    return findExact(node->right, spec);   // other doctors with same spec are on the right
}

// look at every doctor and keep the free one with the closest specialization code
void DoctorBST::findNearest(DocNode* node, int spec, Doctor*& best, int& bestDiff)
{
    if (node == NULL)
        return;

    findNearest(node->left, spec, best, bestDiff);

    if (node->data.available == 1)
    {
        int diff = node->data.spec - spec;
        if (diff < 0)
            diff = -diff;
        if (diff < bestDiff)
        {
            bestDiff = diff;
            best = &node->data;
        }
    }

    findNearest(node->right, spec, best, bestDiff);
}

Doctor* DoctorBST::findAvailable(int spec)
{
    Doctor* d = findExact(root, spec);
    if (d != NULL)
        return d;

    Doctor* best = NULL;
    int bestDiff = 1000;
    findNearest(root, spec, best, bestDiff);
    return best;
}

Doctor* DoctorBST::searchById(DocNode* node, int id)
{
    if (node == NULL)
        return NULL;
    if (node->data.id == id)
        return &node->data;
    Doctor* d = searchById(node->left, id);
    if (d != NULL)
        return d;
    return searchById(node->right, id);
}

Doctor* DoctorBST::findById(int id)
{
    return searchById(root, id);
}

int DoctorBST::size()
{
    return count;
}

void DoctorBST::showNode(DocNode* node)
{
    if (node == NULL)
        return;
    showNode(node->left);
    cout << "  ID " << node->data.id << "  " << node->data.name << "  "
         << specName(node->data.spec) << "  ";
    if (node->data.available == 1)
        cout << "AVAILABLE" << endl;
    else
        cout << "busy" << endl;
    showNode(node->right);
}

void DoctorBST::showAll()
{
    if (root == NULL)
    {
        cout << "  No doctors." << endl;
        return;
    }
    showNode(root);
}

void DoctorBST::saveNode(DocNode* node, ofstream& out)
{
    if (node == NULL)
        return;
    saveNode(node->left, out);
    out << node->data.id << " " << node->data.spec << " "
        << node->data.available << " " << node->data.name << endl;
    saveNode(node->right, out);
}

void DoctorBST::saveTo(ofstream& out)
{
    saveNode(root, out);
}

void DoctorBST::fillNode(DocNode* node, Doctor arr[], int maxCount, int& n)
{
    if (node == NULL)
        return;
    fillNode(node->left, arr, maxCount, n);
    if (n < maxCount)
    {
        arr[n] = node->data;
        n++;
    }
    fillNode(node->right, arr, maxCount, n);
}

int DoctorBST::fillAll(Doctor arr[], int maxCount)
{
    int n = 0;
    fillNode(root, arr, maxCount, n);
    return n;
}
