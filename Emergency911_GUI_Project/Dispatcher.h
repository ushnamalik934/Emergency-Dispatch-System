// Connects incidents, response units, and the data structures.
// It also saves the demo records in simple text files.
#ifndef DISPATCHER_H
#define DISPATCHER_H
#include "Incident.h"
#include "ResponseUnit.h"
#include "PriorityQueue.h"
#include "KDTree.h"
#include "Graph.h"
#include <vector>
#include <string>
class Dispatcher {
    std::vector<Incident> incidents;
    std::vector<ResponseUnit> units;
    int nextIncident=1, nextUnit=1;
    void saveData() const;
public:
    Dispatcher();
    void addIncident(std::string description,int severity,int x,int y);
    void addUnit(std::string name,std::string type,int x,int y);
    std::string incidentList() const;
    std::string unitList() const;
    std::string summary() const;
    std::string assignBest();
    std::string resolveNext();
};
#endif
