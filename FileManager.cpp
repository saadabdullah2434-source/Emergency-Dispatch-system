#include "FileManager.h"

bool loadPatients(Queue& q, AVLTree& avl, HashTable& ht, int& nextId)
{
    ifstream in("patients.txt");
    if (!in)
        return false;

    Patient p;
    while (in >> p.id)
    {
        in >> p.severity >> p.status >> p.age >> p.heartRate
           >> p.spo2 >> p.spec >> p.score;
        in.ignore();                 // skip the space before the name
        in.getline(p.name, 50);

        ht.insert(p);
        if (p.status == WAITING)
            q.enqueue(p);
        else if (p.status == TRIAGED)
            avl.insert(p);

        if (p.id >= nextId)
            nextId = p.id + 1;
    }
    in.close();
    return true;
}

void savePatients(Queue& q, HashTable& ht)
{
    ofstream out("patients.txt");
    if (!out)
    {
        cout << "  Could not save patients.txt" << endl;
        return;
    }
    q.saveTo(out);     // waiting patients, in arrival order
    ht.saveTo(out);    // all the others
    out.close();
}

bool loadDoctors(DoctorBST& bst)
{
    ifstream in("doctors.txt");
    if (!in)
        return false;

    Doctor d;
    while (in >> d.id)
    {
        in >> d.spec >> d.available;
        in.ignore();
        in.getline(d.name, 50);
        bst.insert(d);
    }
    in.close();
    return true;
}

void saveDoctors(DoctorBST& bst)
{
    ofstream out("doctors.txt");
    if (!out)
    {
        cout << "  Could not save doctors.txt" << endl;
        return;
    }
    bst.saveTo(out);
    out.close();
}

bool loadGraph(Graph& g)
{
    ifstream in("departments.txt");
    if (!in)
        return false;

    char type;
    while (in >> type)
    {
        if (type == 'V')
        {
            int id;
            char name[50];
            in >> id;
            in.ignore();
            in.getline(name, 50);
            g.addVertex(id, name);
        }
        else if (type == 'E')
        {
            int a, b, w;
            in >> a >> b >> w;
            g.addEdge(a, b, w);
        }
    }
    in.close();
    return g.size() > 0;
}

void saveGraph(Graph& g)
{
    ofstream out("departments.txt");
    if (!out)
    {
        cout << "  Could not save departments.txt" << endl;
        return;
    }
    g.saveTo(out);
    out.close();
}
