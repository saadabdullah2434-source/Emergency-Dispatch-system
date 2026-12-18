#pragma once

struct Doctor
{
    int id;
    char name[50];
    int spec;        // specialization code (1 to 6)
    int available;   // 1 = free, 0 = busy
};

inline const char* specName(int code)
{
    if (code == 1) return "General Medicine";
    if (code == 2) return "Cardiology";
    if (code == 3) return "Neurology";
    if (code == 4) return "Orthopedics";
    if (code == 5) return "Pediatrics";
    if (code == 6) return "Trauma";
    return "Unknown";
}
