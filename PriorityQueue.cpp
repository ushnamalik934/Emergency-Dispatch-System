// Implements the max-heap operations for emergency incidents.
// The heap compares incidents by their severity number.
#include "PriorityQueue.h"
#include <stdexcept>
#include <algorithm>
void PriorityQueue::up(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (heap[p].severity >= heap[i].severity) break;
        std::swap(heap[p], heap[i]); i = p;
    }
}
void PriorityQueue::down(int i) {
    int n = (int)heap.size();
    while (true) {
        int l = 2*i+1, r = 2*i+2, best = i;
        if (l<n && heap[l].severity>heap[best].severity) best=l;
        if (r<n && heap[r].severity>heap[best].severity) best=r;
        if (best==i) break;
        std::swap(heap[i],heap[best]); i=best;
    }
}
void PriorityQueue::push(const Incident& item) {
    heap.push_back(item); up((int)heap.size()-1);
}
bool PriorityQueue::empty() const { return heap.empty(); }
Incident PriorityQueue::top() const {
    if (empty()) throw std::runtime_error("Queue is empty");
    return heap[0];
}
Incident PriorityQueue::pop() {
    Incident result=top(); heap[0]=heap.back(); heap.pop_back();
    if (!empty()) down(0);
    return result;
}
void PriorityQueue::clear() { heap.clear(); }
