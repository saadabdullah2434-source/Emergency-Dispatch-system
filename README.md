# Emergency Dispatch System

A hospital emergency dispatch simulator written in C++17 with an SFML 3 graphical interface. Patients check in, get ranked by how critical they are, and are dispatched to a free doctor along the shortest route through the hospital.

The project is built around data structures written from scratch (no STL containers): a linked-list queue, an AVL tree, a hash table, a binary search tree, and a weighted graph with Dijkstra's algorithm.

## Features

- Check in new patients and keep a first-come, first-served waiting line
- Triage the next patient by entering severity, age, heart rate and SpO2, with a live priority score preview
- A ranked triage board that always puts the most critical patient first
- Dispatch the top patient to a free doctor, with the nearest-specialization fallback when the exact specialist is busy
- Animated shortest route from the Emergency Entrance to the doctor's department
- Search any patient by ID
- Interactive hospital map: click a department to see the route to it
- Dashboard counters for waiting patients, patients on the board, free doctors and total records
- Everything is saved to text files and restored on the next run
- A history log of check-ins, triage results and dispatches

## How it works

1. **Check-in:** the patient is added to the back of the waiting queue and a record is created in the hash table.
2. **Triage:** the patient at the front of the queue is removed, a priority score is computed, and the patient is inserted into the AVL tree.
3. **Dispatch:** the highest-scoring patient is looked up on the AVL tree without removing them. A free doctor is searched for in the doctor tree. If one is found, the patient is removed from the board, the doctor is marked busy, and Dijkstra's algorithm finds the shortest route to the doctor's department.
4. **Records:** the hash table is updated after every status change, so it always holds the current state of every patient.

### Priority score

```
score = severity x 20            (severity is 1 to 5)
      + 10 if age < 5 or age > 65
      + 15 if SpO2 < 90
      + 10 if heart rate > 120 or < 50
```

When two patients have the same score, the one with the lower ID (who arrived earlier) is served first.

## Data structures

- **Queue (linked list):** the check-in line. `enqueue` adds at the rear and `dequeue` removes from the front, both in O(1). `Queue.h`, `Queue.cpp`
- **AVL tree:** the ranked triage board, ordered by priority score. Rotations keep it balanced, so insert and remove-max are O(log n). `AVLTree.h`, `AVLTree.cpp`
- **Hash table (separate chaining):** the permanent patient records, hashed by patient ID with 11 buckets. Average O(1) lookup. `HashTable.h`, `HashTable.cpp`
- **Binary search tree:** doctors ordered by specialization code. Doctors with the same specialization go to the right. If no free doctor matches exactly, the nearest specialization is used. `DoctorBST.h`, `DoctorBST.cpp`
- **Weighted graph (adjacency lists):** hospital departments as vertices and corridors as edges, with Dijkstra's algorithm for shortest routes. `Graph.h`, `Graph.cpp`

## Project structure

- `main.cpp`: creates the data structures, loads saved data (or default data on the first run) and starts the GUI
- `GUI.h`, `GUI.cpp`: the SFML interface
- `Patient.h`, `Doctor.h`: the record types, the priority score and the specialization names
- `Utils.h`: small helpers for working with character arrays
- `FileManager.h`, `FileManager.cpp`: loading and saving
- `Queue`, `AVLTree`, `HashTable`, `DoctorBST`, `Graph`: the data structures (see above)
- `font.ttf`, `fontbold.ttf`: Liberation Sans fonts (free licence)
- `patients.txt`, `doctors.txt`, `departments.txt`, `history.log`: data files
- `Makefile`: build file for Linux and MinGW

## Building

Requires a C++17 compiler and [SFML 3.1.0](https://www.sfml-dev.org/download/).

### Visual Studio (Windows, 64-bit)

1. Download SFML 3.1.0 "Visual C++ 17 (2022) - 64-bit" and extract it, for example to `C:\SFML-3.1.0`.
2. Create a new Console App project and delete the default `.cpp` file.
3. Copy all files from this repository (`.h`, `.cpp`, `.ttf`, `.txt`, `.log`) into the project folder, then add every `.cpp` and `.h` file to the project.
4. Set the platform to x64, then in Project > Properties (All Configurations):
   - C/C++ > General > Additional Include Directories: `C:\SFML-3.1.0\include`
   - C/C++ > Language > C++ Language Standard: ISO C++17
   - Linker > General > Additional Library Directories: `C:\SFML-3.1.0\lib`
5. Linker > Input > Additional Dependencies:
   - Release: `sfml-graphics.lib;sfml-window.lib;sfml-system.lib`
   - Debug: `sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib`
6. Copy the DLLs from `C:\SFML-3.1.0\bin` next to the built `.exe`:
   - Release: `sfml-graphics-3.dll`, `sfml-window-3.dll`, `sfml-system-3.dll`
   - Debug: `sfml-graphics-d-3.dll`, `sfml-window-d-3.dll`, `sfml-system-d-3.dll`
7. Press F5 or Ctrl+F5. Visual Studio runs the program from the project folder, so the fonts and `.txt` files are found there.

### Linux or MinGW

```
make SFML=/path/to/SFML-3.1.0
./hospital
```

If SFML is installed system-wide in `/usr/local`, plain `make` is enough. Run the program from the folder that contains the fonts and the `.txt` files.

## Data files

All files are plain text and sit next to the executable.

- `patients.txt`: one patient per line, `id severity status age heartRate spo2 spec score name`
- `doctors.txt`: one doctor per line, `id spec available name` (`available` is 1 for free and 0 for busy)
- `departments.txt`: `V id name` for a department and `E idA idB distance` for a corridor in meters. Each corridor is written once and works in both directions. A `V` line must come before any `E` line that uses it.
- `history.log`: text log of check-ins, triage results and dispatches. It is only written, never read.

If a data file is missing, the program creates the default data and saves it. The program rewrites these files after every action and on exit, so close it before editing them by hand.

### Default data

Doctors:

- Dr. Khan: General Medicine
- Dr. Ali and Dr. Noor: Cardiology
- Dr. Sara: Neurology
- Dr. Ahmed: Orthopedics
- Dr. Fatima: Pediatrics
- Dr. Usman: Trauma

Departments and corridors (meters): Emergency Entrance to General Medicine (10), Cardiology (25) and Trauma (5); General Medicine to Cardiology (8) and Pediatrics (6); Cardiology to Neurology (5); Neurology to Orthopedics (9) and Trauma (12); Orthopedics to Trauma (7).

## Limits

- Specializations and departments are numbered 1 to 6, with 0 as the Emergency Entrance. Adding more needs changes in `GUI.cpp` and `Doctor.h`.
- The doctors panel shows up to 7 doctors, and the doctor list holds up to 20.
- The nearest-doctor fallback compares specialization codes, not distance on the hospital map.
- The doctor tree is not self-balancing, so it becomes a chain after loading from a file sorted by specialization. This is fine for a handful of doctors.

## Fonts

`font.ttf` and `fontbold.ttf` are Liberation Sans, which has a free licence. If they are missing, the program tries `C:\Windows\Fonts\arial.ttf`.
