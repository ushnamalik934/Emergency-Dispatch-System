// Stores one emergency incident and its basic information.
// This class is used by the dispatcher and priority queue.
#ifndef INCIDENT_H
#define INCIDENT_H
#include <string>
struct Incident {
    int id = 0;
    std::string description;
    int severity = 1; // 4=Critical, 3=High, 2=Medium, 1=Low
    int x = 0, y = 0;
    std::string status = "Pending";
    int unitId = -1;
};
#endif
