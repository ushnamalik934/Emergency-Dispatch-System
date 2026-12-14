// Creates a small weighted graph and runs Dijkstra's algorithm.
// Node names are fictional classroom demo zones, not real road directions.
#include "Graph.h"
#include <queue>
#include <limits>
#include <algorithm>
Graph::Graph() : adj(6) {
    auto add=[&](int a,int b,int w){ adj[a].push_back({b,w}); adj[b].push_back({a,w}); };
    add(0,1,4); add(0,2,2); add(1,3,5); add(2,3,8);
    add(2,4,10); add(3,5,2); add(4,5,3); add(1,4,7);
}
int Graph::shortestCost(int s,int t) const {
    const int INF=1000000000; std::vector<int>d(6,INF);
    using P=std::pair<int,int>; std::priority_queue<P,std::vector<P>,std::greater<P>>q;
    d[s]=0; q.push({0,s});
    while(!q.empty()){
        auto [cost,u]=q.top(); q.pop(); if(cost!=d[u]) continue;
        for(auto [v,w]:adj[u]) if(d[v]>cost+w){d[v]=cost+w;q.push({d[v],v});}
    }
    return d[t];
}
std::string Graph::route(int s,int t) const {
    const int INF=1000000000; std::vector<int>d(6,INF),p(6,-1);
    using P=std::pair<int,int>; std::priority_queue<P,std::vector<P>,std::greater<P>>q;
    d[s]=0;q.push({0,s});
    while(!q.empty()){
        auto [cost,u]=q.top();q.pop();if(cost!=d[u])continue;
        for(auto [v,w]:adj[u])if(d[v]>cost+w){d[v]=cost+w;p[v]=u;q.push({d[v],v});}
    }
    std::vector<int> path; for(int v=t;v!=-1;v=p[v])path.push_back(v);
    std::reverse(path.begin(),path.end()); std::string out;
    for(size_t i=0;i<path.size();++i){if(i)out+=" -> ";out+=std::to_string(path[i]);}
    return out;
}
