#pragma once
#include <iostream>
using namespace std;

// Patient status values
const int WAITING = 0;      // in the check-in queue
const int TRIAGED = 1;      // on the ranked board (AVL tree)
const int DISPATCHED = 2;   // sent to a doctor

struct Patient
{
    int id;
    char name[50];
    int age;
    int severity;    // 1 (minor) to 5 (critical)
    int heartRate;
    int spo2;        // oxygen level %
    int spec;        // specialization needed (1 to 6)
    int score;       // priority score
    int status;
};

// Priority score: higher = more critical
inline int computeScore(int severity, int age, int heartRate, int spo2)
{
    int score = severity * 20;
    if (age < 5 || age > 65)
        score = score + 10;
    if (spo2 < 90)
        score = score + 15;
    if (heartRate > 120 || heartRate < 50)
        score = score + 10;
    return score;
}

// One patient per line in patients.txt
inline void writePatient(ostream& out, const Patient& p)
{
    out << p.id << " " << p.severity << " " << p.status << " " << p.age << " "
        << p.heartRate << " " << p.spo2 << " " << p.spec << " " << p.score
        << " " << p.name << endl;
}
