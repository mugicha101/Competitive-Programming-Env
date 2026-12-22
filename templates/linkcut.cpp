#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// extension of HLD that allows tree structure to dynamically change
// cut(u,v): split u and v where edge exists between u and v
// link(u,v): link u and v where u and v in separate trees

// modified 0-indexed https://codeforces.com/blog/entry/75885

struct SplayTree {
    using T = ll;

    struct Node {
        int parent = -1;
        int child[2] = {-1, -1};
        int &operator[](int side) { return child[side]; }
        T self = 0, path = 0;        // Path aggregates
        T sub = 0, vir = 0;          // Subtree aggregates
        bool flip = 0;               // Lazy tags
    };
    vector<Node> nodes;
 
    SplayTree(int n) : nodes(n) {}

    inline T path(int x) { return x == -1 ? 0 : nodes[x].path; }

    inline T sub(int x) { return x == -1 ? 0 : nodes[x].sub; }
    
    void push(int x) {
        if (x == -1 || !nodes[x].flip) return;
        int l = nodes[x][0];
        int r = nodes[x][1];
    
        if (l != -1) nodes[l].flip ^= 1;
        if (r != -1) nodes[r].flip ^= 1;

        swap(nodes[x][0], nodes[x][1]);
        nodes[x].flip = 0;
    }
  
    void pull(int x) {
        int l = nodes[x][0], r = nodes[x][1];
        push(l); push(r); 
    
        nodes[x].path = path(l) + nodes[x].self + path(r);
        nodes[x].sub = nodes[x].vir + sub(l) + sub(r) + nodes[x].self;
    }
  
    void set(int x, int side, int y) {
        nodes[x][side] = y;
        if (y != -1) nodes[y].parent = x;
        pull(x); 
    }
 
    void splay(int x) { 
        auto dir = [&](int x) {
            int p = nodes[x].parent; if (p == -1) return -1;
            return nodes[p][0] == x ? 0 : nodes[p][1] == x ? 1 : -1;
        };
        auto rotate = [&](int x) {
            int y = nodes[x].parent, z = nodes[y].parent;
            int dx = dir(x), dy = dir(y);
            set(y, dx, nodes[x][!dx]); 
            set(x, !dx, y);
            if (~dy) set(z, dy, x); 
            nodes[x].parent = z;
        };
        for (push(x); ~dir(x); ) {
            int y = nodes[x].parent, z = nodes[y].parent;
            push(z); push(y); push(x);
            int dx = dir(x), dy = dir(y);
            if (~dy) rotate(dx != dy ? x : y);
            rotate(x);
        }
    }
};
 
class LinkCut : SplayTree {
    int access(int x) {
        int u = x, v = -1;
        for (; u != -1; v = u, u = nodes[u].parent) {
            splay(u); 
            int& ov = nodes[u][1];
            nodes[u].vir += sub(ov);
            nodes[u].vir -= sub(v);
            ov = v;
            pull(u);
        }
        splay(x);
        return v;
    }

public:

    LinkCut(int n) : SplayTree(n) {}
 
    void reroot(int x) { 
        access(x);
        nodes[x].flip ^= 1;
        push(x); 
    }
    
    void link(int u, int v) { 
        reroot(u);
        access(v); 
        nodes[v].vir += nodes[u].sub;
        nodes[u].parent = v;
        pull(v);
    }
    
    void cut(int u, int v) {
        reroot(u);
        access(v);
        nodes[v][0] = nodes[u].parent = -1;
        pull(v);
    }
  
    // Rooted tree LCA. Returns -1 if u and v arent connected.
    int lca(int u, int v) { 
        if (u == v) return u;
        access(u);
        int ret = access(v); 
        return nodes[u].parent != -1 ? ret : -1;
    }
    
    // Query subtree of u where v is outside the subtree.
    long long subQuery(int u, int v) {
        reroot(v);
        access(u);
        return nodes[u].vir + nodes[u].self;
    }
    
    // Query path [u..v]
    long long pathQuery(int u, int v) {
        reroot(u);
        access(v);
        return nodes[v].path;
    }
    
    // Update vertex u with value v
    void updateQuery(int u, long long v) {
        access(u);
        nodes[u].self = v;
        pull(u);
    }
};