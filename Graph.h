// Represents sample Mianwali demo zones as a weighted graph.
// Dijkstra finds a minimum-cost route between two demo zones.
#ifndef GRAPH_H
#define GRAPH_H
#include <string>
#include <vector>
#include <utility>
class Graph {
    std::vector<std::vector<std::pair<int,int>>> adj;
public:
    Graph();
    int shortestCost(int start, int finish) const;
    std::string route(int start, int finish) const;
};
#endif
