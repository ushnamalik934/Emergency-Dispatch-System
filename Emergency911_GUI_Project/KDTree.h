// Finds the nearest available response unit using a 2D KD-tree.
// The tree alternates x and y coordinates while splitting its points.
#ifndef KDTREE_H
#define KDTREE_H
#include "ResponseUnit.h"
#include <vector>
class KDTree {
    struct Node {
        ResponseUnit unit;
        Node *left=nullptr, *right=nullptr;
        explicit Node(const ResponseUnit& u):unit(u){}
    };
    Node* root=nullptr;
    Node* build(std::vector<ResponseUnit>& p,int l,int r,int depth);
    void nearest(Node* n,int x,int y,int depth,int& best,long long& bestD) const;
    void clear(Node* n);
public:
    ~KDTree();
    void build(const std::vector<ResponseUnit>& units);
    int nearestIndex(int x,int y) const;
};
#endif
