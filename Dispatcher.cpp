// Implements the main dispatch operations and text-file storage.
// AI score is a transparent classroom heuristic, not a trained AI model.
#include "Dispatcher.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
Dispatcher::Dispatcher() {
    addUnit("Ambulance-01","Ambulance",1,2);
    addUnit("Police-01","Police",4,1);
    addUnit("Fire-01","Fire",5,4);
}
void Dispatcher::saveData() const {
    std::ofstream a("incidents.txt");
    for(const auto&i:incidents) a<<i.id<<"|"<<i.description<<"|"<<i.severity<<"|"<<i.x<<"|"<<i.y<<"|"<<i.status<<"|"<<i.unitId<<"\n";
    std::ofstream b("units.txt");
    for(const auto&u:units) b<<u.id<<"|"<<u.name<<"|"<<u.type<<"|"<<u.x<<"|"<<u.y<<"|"<<u.available<<"\n";
    std::ofstream c("database.txt"); c<<"Emergency 911 Dispatch System - demo data\nIncidents: "<<incidents.size()<<"\nUnits: "<<units.size()<<"\n";
}
void Dispatcher::addIncident(std::string d,int s,int x,int y) {
    Incident i; i.id=nextIncident++;i.description=d;i.severity=s;i.x=x;i.y=y;
    incidents.push_back(i);saveData();
}
void Dispatcher::addUnit(std::string n,std::string t,int x,int y) {
    ResponseUnit u;u.id=nextUnit++;u.name=n;u.type=t;u.x=x;u.y=y;
    units.push_back(u);saveData();
}
std::string Dispatcher::incidentList() const {
    PriorityQueue q; for(const auto&i:incidents)if(i.status=="Pending")q.push(i);
    std::ostringstream o;o<<"PENDING INCIDENTS (highest severity first)\r\n";
    while(!q.empty()){auto i=q.pop();o<<"#"<<i.id<<" | "<<i.description<<" | Severity "<<i.severity<<" | ("<<i.x<<","<<i.y<<")\r\n";}
    if(incidents.empty())o<<"No incidents added yet.\r\n";
    return o.str();
}
std::string Dispatcher::unitList() const {
    std::ostringstream o;o<<"RESPONSE UNITS\r\n";
    for(const auto&u:units)o<<"#"<<u.id<<" "<<u.name<<" ("<<u.type<<") | ("<<u.x<<","<<u.y<<") | "<<(u.available?"Available":"Assigned")<<"\r\n";
    return o.str();
}
std::string Dispatcher::summary() const {
    int pending=0,done=0,busy=0;
    for(const auto&i:incidents)if(i.status=="Resolved")done++;else pending++;
    for(const auto&u:units)if(!u.available)busy++;
    std::ostringstream o;o<<"DISPATCH SUMMARY\r\nTotal incidents: "<<incidents.size()<<"\r\nPending/assigned incidents: "<<pending<<"\r\nResolved incidents: "<<done<<"\r\nTotal units: "<<units.size()<<"\r\nBusy units: "<<busy<<"\r\n";
    return o.str();
}
std::string Dispatcher::assignBest() {
    PriorityQueue q;for(const auto&i:incidents)if(i.status=="Pending")q.push(i);
    if(q.empty())return "No pending incident is available.";
    Incident target=q.top();KDTree tree;tree.build(units);
    int nearestId=tree.nearestIndex(target.x,target.y);
    if(nearestId<0)return "No available response unit. Add a unit or resolve an assignment.";
    std::vector<int> freeIds;for(const auto&u:units)if(u.available)freeIds.push_back(u.id);
    int chosen=-1;double best=1e18;Graph graph;
    for(int id:freeIds)for(int j=0;j<(int)units.size();++j)if(units[j].id==id){
        double dx=units[j].x-target.x,dy=units[j].y-target.y;
        double score=0.7*graph.shortestCost(0,5)+0.3*std::sqrt(dx*dx+dy*dy);
        if(id==nearestId) score-=0.001;
        if(score<best){best=score;chosen=j;}
    }
    if(chosen<0)return "No suitable unit found.";
    units[chosen].available=false;
    for(auto&i:incidents)if(i.id==target.id){i.status="Assigned";i.unitId=units[chosen].id;}
    saveData();std::ostringstream o;
    o<<"Processing highest priority incident #"<<target.id<<"\r\nNearest available unit: "<<units[chosen].name<<"\r\nAI recommendation: "<<units[chosen].name<<" (weighted demo score)\r\nShortest sample route: "<<graph.route(0,5)<<"\r\nIncident assigned successfully!";
    return o.str();
}
std::string Dispatcher::resolveNext() {
    for(auto&i:incidents)if(i.status=="Assigned"){
        i.status="Resolved";
        for(auto&u:units)if(u.id==i.unitId)u.available=true;
        saveData();return "Incident #"+std::to_string(i.id)+" marked Resolved. Assigned unit is available again.";
    }
    return "No assigned incident is waiting to be resolved.";
}
