// Builds a recursive KD-tree and searches for the closest available unit.
// Each level splits by x or y and checks the nearer branch first.
#include "KDTree.h"
#include <algorithm>
#include <limits>
#include <cmath>
KDTree::~KDTree(){ clear(root); }
void KDTree::clear(Node* n){
    if(!n)return; clear(n->left); clear(n->right); delete n;
}
KDTree::Node* KDTree::build(std::vector<ResponseUnit>& p,int l,int r,int depth){
    if(l>=r)return nullptr;
    int axis=depth%2, mid=(l+r)/2;
    std::nth_element(p.begin()+l,p.begin()+mid,p.begin()+r,[axis](const ResponseUnit&a,const ResponseUnit&b){
        return axis==0?a.x<b.x:a.y<b.y;
    });
    Node* n=new Node(p[mid]);
    n->left=build(p,l,mid,depth+1); n->right=build(p,mid+1,r,depth+1);
    return n;
}
void KDTree::build(const std::vector<ResponseUnit>& units){
    clear(root);root=nullptr;std::vector<ResponseUnit> p;
    for(const auto&u:units)if(u.available)p.push_back(u);
    root=build(p,0,(int)p.size(),0);
}
void KDTree::nearest(Node*n,int x,int y,int depth,int&best,long long&bestD)const{
    if(!n)return;
    long long dx=n->unit.x-x,dy=n->unit.y-y,d=dx*dx+dy*dy;
    if(d<bestD){bestD=d;best=n->unit.id;}
    int diff=(depth%2==0)?x-n->unit.x:y-n->unit.y;
    Node* first=diff<0?n->left:n->right;
    Node* second=diff<0?n->right:n->left;
    nearest(first,x,y,depth+1,best,bestD);
    if((long long)diff*diff<bestD)nearest(second,x,y,depth+1,best,bestD);
}
int KDTree::nearestIndex(int x,int y)const{
    int best=-1;long long d=std::numeric_limits<long long>::max();
    nearest(root,x,y,0,best,d);return best;
}
