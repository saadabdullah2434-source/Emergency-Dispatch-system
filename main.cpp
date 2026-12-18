// Emergency Dispatch System - SFML 3 GUI version
#include <iostream>
#include "Utils.h"
#include "Patient.h"
#include "Doctor.h"
#include "Queue.h"
#include "AVLTree.h"
#include "HashTable.h"
#include "DoctorBST.h"
#include "Graph.h"
#include "FileManager.h"
#include "GUI.h"
using namespace std;

Queue waitingQueue;       // check-in line
AVLTree triageBoard;      // ranked by priority
HashTable records;        // lookup by ID
DoctorBST doctors;        // doctors by specialization
Graph hospital;           // department map
int nextId = 1001;

// Default data used the first time the program runs
void createDefaultMap()
{
    hospital.addVertex(0, "Emergency Entrance");
    hospital.addVertex(1, "General Medicine");
    hospital.addVertex(2, "Cardiology");
    hospital.addVertex(3, "Neurology");
    hospital.addVertex(4, "Orthopedics");
    hospital.addVertex(5, "Pediatrics");
    hospital.addVertex(6, "Trauma");

    hospital.addEdge(0, 1, 10);
    hospital.addEdge(0, 6, 5);
    hospital.addEdge(0, 2, 25);
    hospital.addEdge(1, 2, 8);
    hospital.addEdge(1, 5, 6);
    hospital.addEdge(6, 4, 7);
    hospital.addEdge(6, 3, 12);
    hospital.addEdge(2, 3, 5);
    hospital.addEdge(3, 4, 9);
}

void addDoctor(int id, const char name[], int spec)
{
    Doctor d;
    d.id = id;
    copyText(d.name, name);
    d.spec = spec;
    d.available = 1;
    doctors.insert(d);
}

void createDefaultDoctors()
{
    addDoctor(1, "Dr. Khan", 1);
    
    addDoctor(2, "Dr. Ali", 2);
    addDoctor(3, "Dr. Sara", 3);
    addDoctor(4, "Dr. Ahmed", 4);
    addDoctor(5, "Dr. Fatima", 5);
    addDoctor(6, "Dr. Usman", 6);
    addDoctor(7, "Dr. NoorA", 2);
    addDoctor(1, "Dr. Khan", 1);
}

int main(int argc, char* argv[])
{
    // load saved data (or create defaults the first time)
    if (!loadGraph(hospital))
        createDefaultMap();
    if (!loadDoctors(doctors))
        createDefaultDoctors();
    loadPatients(waitingQueue, triageBoard, records, nextId);

    GUI gui(waitingQueue, triageBoard, records, doctors, hospital, nextId);
    if (!gui.loadFonts())
    {
        cout << "Could not load font.ttf - keep font.ttf and fontbold.ttf next to the program." << endl;
        return 1;
    }
    if (argc > 1)                       // optional: start on a given screen (0-3)
        gui.setScreen(textToInt(argv[1]) % 4);

    gui.run();

    // save everything when the window is closed
    savePatients(waitingQueue, records);
    saveDoctors(doctors);
    saveGraph(hospital);
    return 0;
}
