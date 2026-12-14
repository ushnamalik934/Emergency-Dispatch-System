// A simple max-heap priority queue for emergency incidents.
// Higher severity incidents are placed at the top of the heap.
#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H
#include "Incident.h"
#include <vector>
class PriorityQueue {
    std::vector<Incident> heap;
    void up(int i);
    void down(int i);
public:
    void push(const Incident& item);
    bool empty() const;
    Incident top() const;
    Incident pop();
    void clear();
};
#endif
